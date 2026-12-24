/* AVE-TCP: the Ethernet driver glue over the SDK's ETH library, and PPPoE
 * discovery. Frames to send queue as descriptors to a send thread; received
 * ones are dispatched by their ethertype (registered protocols: kind 1 is
 * IP, delivered to the IP layer, kind 2 is PPPoE discovery, queued for the
 * discovery code) and destination (our MAC, broadcast or a joined multicast
 * address); the link state is polled by a 100 ms timer task. Then the PPPoE
 * discovery stage: PADI/PADO/PADR/PADS/PADT and their tags; and the
 * sessions (one): finding one by a discovery tag or its ID, the session
 * header for outgoing PPP frames (ethertype 0x8864), opening and closing. */
#include "avetcp/avetcp.h"
#include "ethif.h"

void OSInitMessageQueue(OSMessageQueue* mq, void* msgArray, s32 msgCount);
int OSSendMessage(OSMessageQueue* mq, void* msg, s32 flags);
int OSReceiveMessage(OSMessageQueue* mq, void* msg, s32 flags);

s32 ETHGetLinkStateAsync(s32* state);
void ETHSendAsync(void* frame, s32 length, void (*callback)(u8 status));
void ETHSetProtoType(u16* types, s32 count);
void ETHSetRecvCallback(s32 (*alloc)(u16 type, s32 len), void (*done)(u8* frame, s32 len));
void ETHGetMACAddr(u8* mac);
void ETHAddMulticastAddress(u8* mac);
s32 ETHInit(s32 mode);
void ETHSetMACAddr(u8* macaddr);

#define gEthQ gSendQueue
#define gEth Dcb

s32 AT_memcmp(const void* a, const void* b, u32 size); /* compares bytes */
void AT_memset(void* dst, s32 c, u32 size);           /* fills bytes */
u32 AT_strlen(const u8* s);                           /* a string's length (strlen) */
s16 AT_CreateTask(void (*entry)(void), void** thread);    /* makes a thread */
void AT_StartTask(void* thread);                         /* starts a thread */
void AT_TerminateTask(void* arg0);
void AT_DeleteTask(void* thread);
void AT_GetCurrentMiliSec(s32* start);                           /* the time now */
s32 AT_DixReceive(s32 a, s32 b, s32 len, u8* frame);      /* hands a frame to IP */
void AT_TASK_ResetTimer(void (*task)(void));                   /* stops a timer task */
void AT_TASK_SetTimer(s32 ms, s32 a, void (*task)(void), s32 b); /* starts one */
void AT_GC_FreeBuffer(u8* frame);                            /* frees a frame */
u8* AT_GC_AllocBuffer(u32 len);                               /* allocates one */
EtherDesc* AT_GC_SeekBufstr(u8* frame);                      /* its descriptor */
s16 AT_GC_BufferInit(void);
void AT_GC_BufferTerm(void);
PppoeSession* searchSessionByHostUniqTag(u8* tags, u16 len);
PppoeSession* searchSessionBySessionId(u8* frame, u16 len);

void ether_send_callback(u8 status);
void set_proto_type(EtherIf* e);
s32 eth_receiver0(u16 type, s32 len);
void eth_receiver1(u8* frame, s32 len);

/* Dispatches a received frame by its protocol kind. */
#define ETH_DELIVER(kind, frame, len)                                   \
    switch (kind) {                                                     \
    case 1:                                                             \
        AT_DixReceive(0, 1, (len) - 4, frame);                            \
        break;                                                          \
    case 2:                                                             \
        enq_packet(&q->mRecvQ, frame, (len) - 4, 1);                   \
        break;                                                          \
    }
#define ETH_DROP(kind, frame)                                           \
    switch (kind) {                                                     \
    case 1:                                                             \
        AT_DixReceive(0, 1, 0, frame);                                    \
        break;                                                          \
    case 2:                                                             \
        AT_GC_FreeBuffer(frame);                                             \
        break;                                                          \
    }

PppoeSession PoeSession[1];
u8 PoeNiInfo[0xc]; /* the adapter's MAC (pppoendi_initEthernet) */

/* Builds the Ethernet and PPPoE headers of a frame; the frame's length
 * (at least 60 bytes). */
s16 createHeader(u8* frame, u8* dst, u8* src, u16 ethertype, u8 code, u16 session, u16 len) {
    u8* f;
    u8 ver;
    u16 t;
    u16 id;
    u16 n;
    u8* pp;
    s16 size;

    f = frame;
    AT_memcpy(f, dst, 6);
    AT_memcpy(f + 6, src, 6);
    t = ethertype;
    AT_memcpy(f + 0xC, &t, 2);
    pp = f + 0xE;
    ver = 0x11;
    AT_memcpy(pp, &ver, 1);
    AT_memcpy(pp + 1, &code, 1);
    id = session;
    AT_memcpy(pp + 2, &id, 2);
    n = len;
    AT_memcpy(pp + 4, &n, 2);
    size = len + 0x14;
    if (size < 0x3C) {
        size = 0x3C;
    }
    return size;
}

s16 createPADR(PppoeSession* s);
s16 createPADI(PppoeSession* s);
s16 pppoendi_ethSend(void* frame, u16 len); /* ethif.c */
void pppoendi_dispEthernet(int a); /* ethif.c; given 0 */

/* The tag writers: each puts one tag at *p, advances *p past it and returns
 * the tag's size (0 when the session has none, < 0 on an error). */

/* The end-of-list tag (s unused; the tag writers share a signature). */
static inline s16 PutEndTag(u8** p, PppoeSession* s) {
    u16 t;
    u16 n;
    s16 size;

    size = 0;
    t = 0;
    AT_memcpy(*p, &t, 2);
    *p += 2;
    size += 2;
    n = 0;
    AT_memcpy(*p, &n, 2);
    *p += 2;
    size += 2;
    return size;
}

/* The service name. */
static inline s16 PutServiceTag(u8** p, PppoeSession* s) {
    u16 t;
    u16 n;
    s16 len;
    s16 size;

    size = 0;
    t = 0x101;
    AT_memcpy(*p, &t, 2);
    *p += 2;
    size += 2;
    len = AT_strlen(PPPOE_SERVICE(s));
    n = len;
    AT_memcpy(*p, &n, 2);
    *p += 2;
    size += 2;
    AT_memcpy(*p, PPPOE_SERVICE(s), len);
    *p += len;
    size += len;
    return size;
}

/* The host's unique value: our cookie. */
static inline s16 PutHostUniqTag(u8** p, PppoeSession* s) {
    u16 t;
    u16 n;
    s16 size;

    size = 0;
    t = 0x103;
    AT_memcpy(*p, &t, 2);
    *p += 2;
    size += 2;
    n = 8;
    AT_memcpy(*p, &n, 2);
    *p += 2;
    size += 2;
    AT_memcpy(*p, s->mCookie, 8);
    *p += 8;
    size += 8;
    return size;
}

/* The AC cookie the offer gave. */
static inline s16 PutAcCookieTag(u8** p, PppoeSession* s) {
    s16 size;
    u16 t;
    u16 n;

    size = 0;
    if (s->m28 != 0) {
        t = 0x104;
        AT_memcpy(*p, &t, 2);
        *p += 2;
        size += 2;
        n = s->m2C;
        AT_memcpy(*p, &n, 2);
        *p += 2;
        size += 2;
        AT_memcpy(*p, s->m28, s->m2C);
        size += s->m2C;
        *p += s->m2C;
    }
    return size;
}

/* The relay's session ID the offer gave. */
static inline s16 PutRelayIdTag(u8** p, PppoeSession* s) {
    s16 size;
    u16 t;
    u16 n;

    size = 0;
    if (s->m30 != 0) {
        t = 0x110;
        AT_memcpy(*p, &t, 2);
        *p += 2;
        size += 2;
        n = s->m34;
        AT_memcpy(*p, &n, 2);
        *p += 2;
        size += 2;
        AT_memcpy(*p, s->m30, s->m34);
        size += s->m34;
        *p += s->m34;
    }
    return size;
}


/* The PADT tags: only the end of the list. */
static inline s16 PutPadtTags(PppoeSession* s) {
    u8* p;
    s16 len;

    p = s->mFrame + 0x14;
    len = PutEndTag(&p, s);
    if (len < 0) {
        return -1;
    }
    return len;
}


/* Builds the session's next discovery frame for its state. */
s16 createPacket(PppoeSession* s) {
    s16 rc;
    s16 len;
    u8* peer;
    u16 type;
    u8 code;

    switch (s->mState) {
    case 0:
    case 1:
        if ((rc = createPADI(s)) < 0) {
            goto out;
        }
        len = rc;
        peer = s->m1A;
        type = 0x8863;
        code = 9;
        break;
    case 2:
    case 3:
        if ((rc = createPADR(s)) < 0) {
            goto out;
        }
        len = rc;
        peer = s->mPeerMac;
        type = 0x8863;
        code = 0x19;
        break;
    case 5:
        if (s->mId == 0) {
            return -1;
        }
        if ((rc = PutPadtTags(s)) < 0) {
            goto out;
        }
        len = rc;
        peer = s->mPeerMac;
        type = 0x8863;
        code = 0xA7;
        break;
    default:
        return -1;
    }
    rc = createHeader(s->mFrame, peer, s->mMac, type, code, s->mId, len);
    s->mFrameLen = rc;
out:
    return rc;
}



/* The PADR tags: the service name, the cookie, and the AC cookie and relay
 * ID the offer gave. */
s16 createPADR(PppoeSession* s) {
    u8* p;
    s16 len;
    s16 total;

    p = s->mFrame + 0x14;
    if ((len = PutServiceTag(&p, s)) < 0) {
        return -1;
    }
    total = len;
    total += PutHostUniqTag(&p, s);
    if ((len = PutAcCookieTag(&p, s)) < 0) {
        return -1;
    }
    total += len;
    if ((len = PutRelayIdTag(&p, s)) < 0) {
        return -1;
    }
    total += len;
    return total + PutEndTag(&p, s);
}


s16 createAcNameTag(u8** p, PppoeSession* s);


/* The PADI tags: the service name, the AC name, the cookie. */
s16 createPADI(PppoeSession* s) {
    u8* p;
    s16 len;
    s16 total;

    p = s->mFrame + 0x14;
    if ((len = PutServiceTag(&p, s)) < 0) {
        return -1;
    }
    total = len;
    if ((len = createAcNameTag(&p, s)) < 0) {
        return -1;
    }
    total += len;
    total += PutHostUniqTag(&p, s);
    return total + PutEndTag(&p, s);
}



/* The end-of-list tag (s unused; the tag writers share a signature, and
 * timeoutproc passes it). */
s16 createEndOfListTag(u8** p, PppoeSession* s) {
    u16 t;
    u16 n;
    s16 size;

    size = 0;
    t = 0;
    AT_memcpy(*p, &t, 2);
    *p += 2;
    size += 2;
    n = 0;
    AT_memcpy(*p, &n, 2);
    *p += 2;
    size += 2;
    return size;
}



/* The AC name tag, if the session has one. */
s16 createAcNameTag(u8** p, PppoeSession* s) {
    u16 t;
    u16 n;
    s16 len;

    if (PPPOE_AC_NAME(s)[0] == 0) {
        return 0;
    }
    t = 0x102;
    AT_memcpy(*p, &t, 2);
    *p += 2;
    len = AT_strlen(PPPOE_AC_NAME(s));
    n = len;
    AT_memcpy(*p, &n, 2);
    *p += 2;
    AT_memcpy(*p, PPPOE_AC_NAME(s), len);
    *p += len;
    return len + 4;
}



s16 pppoendi_status(void); /* ethif.c: the link state (< 0: down) */

/* Restarts the session's timer: timeout ms, retries left. */
static inline void PoeRestart(PppoeSession* s, s32 timeout, s16 retries) {
    AT_GetCurrentMiliSec(&s->mStart);
    s->mTimeout = timeout;
    s->mRetries = retries;
}

/* Sends the frame the session has built. */
static inline s16 PoeSend(PppoeSession* s) {
    u16 n = s->mFrameLen;
    return pppoendi_ethSend(s->mFrame, n);
}

/* Restarts the session's timer with twice the timeout and a retry less. */
static inline void PoeBackOff(PppoeSession* s) {
    s32 t = s->mTimeout * 2;
    s16 n = s->mRetries - 1;

    PoeRestart(s, t, n);
}

/* An LCP Terminate-Request (code 5, id 1) in a session frame. */
static inline void PoeSendLcpTerm(PppoeSession* s) {
    u16 type;
    u16 n;
    u8* p;

    p = s->mFrame + 0x14;
    type = 0xC021;
    AT_memcpy(p, &type, 2);
    p[2] = 5;
    p[3] = 1;
    n = 4;
    AT_memcpy(p + 4, &n, 2);
    s->mFrameLen = createHeader(s->mFrame, s->mPeerMac, s->mMac, 0x8864, 0, s->mId, 6);
    PoeSend(s);
}

/* A PADT for the session. */
static inline void PoeSendPadt(PppoeSession* s) {
    u8* p;
    s16 len;

    p = s->mFrame + 0x14;
    len = createEndOfListTag(&p, s);
    if (len < 0) {
        len = -1;
    }
    if (len >= 0) {
        s->mFrameLen = createHeader(s->mFrame, s->mPeerMac, s->mMac, 0x8863, 0xA7, s->mId, len);
        PoeSend(s);
    }
}

/* The discovery timer: resends the session's frame or gives up. */
void timeoutproc(PppoeSession* s) {
    switch (s->mState) {
    case 0:
        if (s->mRetries > 0) {
            if (pppoendi_status() >= 0) {
                if (s->m6 != 0) {
                    PoeSendLcpTerm(s);
                    PoeSendPadt(s);
                }
                s->mId = 0;
                if (createPacket(s) >= 0) {
                    PoeSend(s);
                    s->mState = 1;
                    PoeRestart(s, 3000, 2);
                }
            } else {
                PoeRestart(s, s->mTimeout, s->mRetries - 1);
            }
            return;
        }
        s->mTimeout = 0;
        s->mState = -1;
        return;
    case 1:
    case 3:
        if (s->mRetries > 0) {
            if (createPacket(s) >= 0) {
                PoeSend(s);
            }
            PoeBackOff(s);
            return;
        }
        s->mTimeout = 0;
        if (s->mState == 1) {
            s->m4 = 1;
        } else {
            s->m4 = 2;
        }
        s->mState = 5;
        break;
    case 2:
    case 4:
    case 5:
        break;
    }
}


s16 parsePADTTag(PppoeSession* s, u8* tags, u16 len);
s16 parsePADSTag(PppoeSession* s, u8* tags, u16 len);
s16 parsePADOTag(PppoeSession* s, u8* tags, u16 len);


/* A received discovery frame: PADO (7), PADS (0x65) or PADT (0xA7). */
s16 discoveryRecv(u8* frame, u16 len) {
    s32 unused0; /* sizes the original frame */
    u8 code;
    u16 size;
    u8* pp;
    u8* tags;
    s16 result;
    PppoeSession* s;

    pp = frame + 0xE;
    tags = pp + 6;
    result = -1;
    AT_memcpy(&size, pp + 4, 2);
    AT_memcpy(&code, pp + 1, 1);
    switch (code) {
    case 7:
        s = searchSessionByHostUniqTag(tags, size);
        if (s == 0) {
            result = 0;
        } else if (s->mState != 1) {
            result = 0;
        } else {
            AT_memcpy(s->mRx, frame, len);
            s->mRxLen = len;
            if (parsePADOTag(s, s->mRx + 0x14, size) <= 0) {
                result = 0;
            } else {
                s->mTimeout = 0;
                s->mPeerMac = s->mRx + 6;
                s->mState = 2;
                result = createPacket(s);
                if (result >= 0) {
                    result = PoeSend(s);
                    if (result == 0) {
                        s->mState = 3;
                        AT_GetCurrentMiliSec(&s->mStart);
                        s->mTimeout = 3000;
                        s->mRetries = 2;
                    }
                }
            }
        }
        break;
    case 0x65:
        s = searchSessionByHostUniqTag(tags, size);
        if (s == 0) {
            result = 0;
        } else if (s->mState != 3) {
            result = 0;
        } else {
            result = parsePADSTag(s, tags, size);
            if (result != 0) {
                if (result < 0) {
                    s->mTimeout = 0;
                    if (s->mState != -1) {
                        pppoendi_dispEthernet(0);
                    }
                    s->mState = -1;
                } else {
                    u16 id;

                    s->mTimeout = 0;
                    AT_memcpy(&id, pp + 2, 2);
                    s->mId = id;
                    s->mState = 4;
                }
            }
        }
        break;
    case 0xA7:
        s = searchSessionBySessionId(frame, len);
        if (s == 0) {
            result = 0;
        } else {
            s->mTimeout = result = 0;
            parsePADTTag(s, tags, size);
            if (s->mState == 4) {
                s->mState = 5;
                if (createPacket(s) < 0) {
                    result = 0;
                } else {
                    result = PoeSend(s);
                }
            } else {
                if (s->mState != -1) {
                    pppoendi_dispEthernet(0);
                }
                s->mState = -1;
                result = 0;
            }
        }
        break;
    }
    return result;
}



/* A PADT's tags (only walked). */
s16 parsePADTTag(PppoeSession* s, u8* tags, u16 len) {
    u8* p;
    u16 type;
    u16 size;
    s32 unused0; /* frame filler */

    p = tags;
    while (len != 0) {
        AT_memcpy(&type, p, 2);
        if (type == 0) {
            break;
        }
        AT_memcpy(&size, p + 2, 2);
        p += size + 4;
        len -= size + 4;
    }
    return 0;
}



/* A PADS's tags: the relay ID, or an error (service, AC system, generic). */
s16 parsePADSTag(PppoeSession* s, u8* tags, u16 len) {
    u16 type;
    u16 size;
    s16 result;
    u8* data;
    u8* p;

    p = tags;
    result = 1;
    while (len != 0) {
        AT_memcpy(&type, p, 2);
        if (type == 0) {
            break;
        }
        AT_memcpy(&size, p + 2, 2);
        data = p + 4;
        switch (type) {
        case 0x101:
            break;
        case 0x103:
            break;
        case 0x110:
            s->m30 = data;
            s->m34 = size;
            break;
        case 0x201:
            s->m4 = 3;
            result = -1;
            goto out;
        case 0x202:
            s->m4 = 4;
            result = -1;
            goto out;
        case 0x203:
            s->m4 = 5;
            result = -1;
            goto out;
        }
        p += size + 4;
        len -= size + 4;
    }
out:
    return result;
}



/* A PADO's tags: does it offer our service (and AC name)? Takes its AC
 * cookie and relay ID. */
s16 parsePADOTag(PppoeSession* s, u8* tags, u16 len) {
    u8* p;
    u16 type;
    u16 size;
    s16 result;
    u8* data;

    result = 0;
    s->mServiceOk = 1;
    if (PPPOE_SERVICE(s)[0] != 0) {
        s->mServiceOk = 0;
    }
    s->mAcNameOk = 1;
    if (PPPOE_AC_NAME(s)[0] != 0) {
        s->mAcNameOk = 0;
    }
    p = tags;
    while (len != 0) {
        AT_memcpy(&type, p, 2);
        if (type == 0) {
            break;
        }
        AT_memcpy(&size, p + 2, 2);
        data = p + 4;
        switch (type) {
        case 0x101:
            if (PPPOE_SERVICE(s)[0] != 0 &&
                AT_memcmp(PPPOE_SERVICE(s), data, AT_strlen(PPPOE_SERVICE(s))) == 0) {
                s->mServiceOk = 1;
            }
            break;
        case 0x102:
            if (PPPOE_AC_NAME(s)[0] != 0 &&
                AT_memcmp(PPPOE_AC_NAME(s), data, AT_strlen(PPPOE_AC_NAME(s))) == 0) {
                s->mAcNameOk = 1;
            }
            break;
        case 0x104:
            s->m28 = data;
            s->m2C = size;
            break;
        case 0x110:
            s->m30 = data;
            s->m34 = size;
            break;
        case 0x201:
            result = -1;
            goto out;
        case 0x202:
            result = -1;
            goto out;
        case 0x203:
            result = -1;
            goto out;
        }
        p += size + 4;
        len -= size + 4;
    }
out:
    if (result == 0 && s->mServiceOk != 0 && s->mAcNameOk != 0) {
        result = 1;
    }
    return result;
}


#define PPPOE_MAX 1

void AT_PPP_DIAL_UnAssign(void* task);
void AT_PPP_DIAL_Assign(void* task);

#define sSessions PoeSession

/* The session whose cookie tag (0x0103) is in the given discovery tags. */
PppoeSession* searchSessionByHostUniqTag(u8* tagsIn, u16 len) {
    u16 type;
    u16 size;
    PppoeSession* s;
    PppoeSession* found;
    u8* tags = tagsIn;
    s16 i;
    u8* cookie;

    found = 0;
    while (len != 0) {
        AT_memcpy(&type, tags, 2);
        if (type == 0) {
            break;
        }
        AT_memcpy(&size, tags + 2, 2);
        switch (type) {
        case 0x103:
            if (size != 8) {
                found = 0;
                goto out;
            }
            s = sSessions;
            cookie = tags + 4;
            i = 0;
            found = 0;
            for (; i < PPPOE_MAX; s++, i++) {
                found = s;
                if (AT_memcmp(cookie, found->mCookie, 8) == 0) {
                    break;
                }
            }
            if (i >= PPPOE_MAX) {
                found = 0;
                goto out;
            }
            break;
        }
        tags += size + 4;
        len -= size + 4;
    }
out:
    return found;
}



/* The session with the PPPoE header's session ID. */
PppoeSession* searchSessionBySessionId(u8* frame, u16 len) {
    u16 id;
    PppoeSession* found;
    s16 i;

    if (len < 0x14) {
        return 0;
    }
    AT_memcpy(&id, frame + 0x10, 2);
    if (id == 0) {
        return 0;
    }
    i = 0;
    found = 0;
    for (; i < PPPOE_MAX; i++) {
        found = &sSessions[i];
        if (id == found->mId) {
            break;
        }
    }
    if (i >= PPPOE_MAX) {
        found = 0;
    }
    return found;
}



s16 pppoe_get_error(s16 n) {
    if (n < 0 || n >= PPPOE_MAX) {
        return -1;
    }
    return sSessions[n].m4;
}



s16 pppoe_state(s16 n) {
    if (n < 0 || n >= PPPOE_MAX) {
        return -1;
    }
    return sSessions[n].mState;
}


typedef struct AveTime {
    s32 mSec;
    s32 mSub;
} AveTime;
void timeoutproc(PppoeSession* s);            /* a session timed out */
u16 pppoendi_getPacket(u8** frame, u16* len);        /* takes a received frame */
void pppoendi_relPacket(u8* frame);                  /* releases it */
s16 discoveryRecv(u8* frame, u16 len);          /* a discovery frame */


/* Receives: expires timed-out sessions, then takes a frame and returns
 * the number of the session its payload (copied to buf) is for. */
s16 pppoe_proc(u8* buf, u16 size, u16* outLen) {
    u16 type;
    u8* frame;
    u16 len;
    s32 unused0; /* sizes the original frame */
    u16 plen;
    AveTime now;
    s16 i;
    PppoeSession* s;
    s16 result;
    u8* payload;
    s16 n;

    AT_GetCurrentMiliSec((s32*)&now);
    for (s = sSessions, i = 0; i < PPPOE_MAX; s++, i++) {
        if (s->mState != -1 && s->mTimeout != 0 && now.mSec - s->mStart > s->mTimeout) {
            timeoutproc(s);
        }
    }
    if (!pppoendi_getPacket(&frame, &len)) {
        if (outLen != 0) {
            *outLen = 0;
        }
        return 0;
    }
    AT_memcpy(&type, frame + 0xC, 2);
    if (type != 0x8863 && type != 0x8864) {
        result = 0;
    } else if (AT_memcmp(frame, PoeNiInfo, 6) != 0) {
        result = 0;
    } else if (frame[0xE] != 0x11) {
        result = 0;
    } else if (type == 0x8863) {
        result = discoveryRecv(frame, len);
    } else {
        result = 0;
        AT_memcpy(&plen, frame + 0x12, 2);
        payload = frame + 0x14;
        if (buf != 0 && plen <= size) {
            s = searchSessionBySessionId(frame, len);
            if (s != 0 && s->mState == 4) {
                n = s - sSessions;
                AT_memcpy(buf, payload, plen);
                if (outLen != 0) {
                    *outLen = plen;
                }
                pppoendi_relPacket(frame);
                return n;
            }
        }
    }
    pppoendi_relPacket(frame);
    if (outLen != 0) {
        *outLen = 0;
    }
    return result;
}



/* Sends a frame of the session's (its length is in the session). */
static inline s16 PppoeSendFrame(PppoeSession* s, u8* frame) {
    u16 n = s->mFrameLen;
    return pppoendi_ethSend(frame, n);
}

/* Puts the Ethernet and PPPoE session headers in front of a PPP frame of
 * len bytes and sends it. */
s16 pppoe_send(s16 n, u8* frame, s16 len) {
    PppoeSession* s;
    u8* hdr;
    u8* mac;
    u8* peer;
    u16 type;
    u8 verType;
    u8 code;
    u16 id;
    s16 size;

    if (n < 0 || n >= PPPOE_MAX) {
        return -1;
    }
    s = &sSessions[n];
    if (s->mState != 4) {
        return -1;
    }
    hdr = frame + 0xE;
    verType = 0x11;
    AT_memcpy(hdr, &verType, 1);
    code = 0;
    AT_memcpy(hdr + 1, &code, 1);
    id = s->mId;
    AT_memcpy(hdr + 2, &id, 2);
    size = len;
    AT_memcpy(hdr + 4, &size, 2);
    peer = s->mPeerMac;
    type = 0x8864;
    mac = s->mMac;
    AT_memcpy(frame, peer, 6);
    AT_memcpy(frame + 6, mac, 6);
    AT_memcpy(frame + 0xC, &type, 2);
    s->mFrameLen = len + 0x14;
    if (s->mFrameLen < 0x3C) {
        s->mFrameLen = 0x3C;
    }
    return PppoeSendFrame(s, frame);
}



/* Closes a session (sending the terminate frame when it was open). */
s32 pppoe_close(s16 n) {
    PppoeSession* s;
    s16 state;

    if (n < 0 || n >= PPPOE_MAX) {
        return -1;
    }
#define CLOSE_DOWN()            \
    if (state != -1) {          \
        pppoendi_dispEthernet(0);         \
    }                           \
    s->mState = -1;

    s = &sSessions[n];
    switch (state = s->mState) {
    case 0:
        CLOSE_DOWN();
        break;
    case 1:
        CLOSE_DOWN();
        break;
    case 2:
        CLOSE_DOWN();
        break;
    case 3:
        s->mState = 5;
        break;
    case 4:
        s->mState = 5;
        if (createPacket(s) >= 0) {
            PppoeSendFrame(s, s->mFrame);
        }
        break;
    case 5:
        if (state != -1) {
            pppoendi_dispEthernet(0);
        }
        if (s->mId != 0) {
            s->mState = 6;
        } else {
            s->mState = -1;
        }
        break;
    }
    return 0;
}


s16 pppoendi_initEthernet(u8* mac); /* the adapter's MAC */


/* Opens a session with the given settings (reusing one the peer closed);
 * returns its number, or -1. */
s16 pppoe_open(const PppoeConfig* config) {
    AveTime now;
    PppoeSession* self;
    s16 i;
    PppoeSession* s;
    PppoeSession* found;
    s16 n;
    s16 reused;

    reused = 0;
    for (i = 0; i < PPPOE_MAX; i++) {
        s = &sSessions[i];
        if (s->mState == 6) {
            s->mState = -1;
            reused = 1;
            break;
        }
    }
    i = 0;
    found = 0;
    for (; i < PPPOE_MAX; i++) {
        found = s = &sSessions[i];
        if (s->mState == -1) {
            n = i;
            break;
        }
    }
    if (found == 0) {
        return -1;
    }
    if (pppoendi_initEthernet(PoeNiInfo) < 0) {
        return -1;
    }
    found->m4 = 0;
    found->mConfig = *config;
    found->m6 = reused;
    self = found;
    AT_GetCurrentMiliSec((s32*)&now);
    AT_memcpy(found->mCookie, &self, 4);
    AT_memcpy(found->mCookie + 4, &now, 4);
    AT_memcpy(found->mMac, PoeNiInfo, 6);
    AT_memcpy(found->m1A, PoeNiInfo + 6, 6);
    found->m28 = 0;
    found->m30 = 0;
    found->mRetries = 0;
    found->mTimeout = 0;
    found->mState = 0;
    AT_GetCurrentMiliSec(&found->mStart);
    found->mTimeout = 200;
    found->mRetries = 50;
    return n;
}



s32 pppoe_disp(void) {
    return 0;
}



s32 pppoe_init(void) {
    sSessions[0].mState = -1;
    return 0;
}

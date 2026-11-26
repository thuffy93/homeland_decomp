/* AVE-TCP: the DNS resolver: its tables (servers, buffers, sockets,
 * requests, queries), start and stop, the per-tick timers, the server
 * list and name encoding. Names are placeholders except the API's own.
 * Only part of the unit is written; the rest stays asm. */
#include "avetcp/avetcp.h"

void fn_80074940(void* dst, s32 c, u32 size);
s16 fn_800736B4(s32 module);
void fn_800731BC(void* state);
void fn_800731CC(void* state);
s32 fn_8009D044(void (*task)(void));
s32 fn_8009D0AC(void (*task)(void), s32 ms);
s32 fn_80074920(const void* a, const void* b, u32 size); /* compares bytes */
void fn_8009D014(void);  /* disables the stack's interrupts */
void fn_8009CFE4(void);  /* restores them */

/* A name server (0x14 bytes: an AveAddr). */
typedef struct DnsServer {
    /* 0x00 */ u32 mFamily; /* 0: free */
    /* 0x04 */ u8 mAddr[0x10];
} DnsServer;

/* A message buffer (8 bytes). */
typedef struct DnsBuf {
    /* 0x0 */ s16 mUsed;
    /* 0x2 */ s16 mLen;
    /* 0x4 */ u8* mData;
} DnsBuf;

typedef struct DnsSock {
    /* 0x00 */ s16 mUsed;
    /* 0x02 */ u8 unk2[0x20 - 0x2];
    /* 0x20 */ s32 m20;
    /* 0x24 */ u8 unk24[4];
} DnsSock;

typedef struct DnsName {
    /* 0x000 */ s16 mUsed;
    /* 0x002 */ u8 unk2[0x104 - 0x2];
    /* 0x104 */ u8 m104;
    /* 0x105 */ u8 unk105[0x204 - 0x105];
    /* 0x204 */ s16 m204;
    /* 0x206 */ u8 unk206[2];
    /* 0x208 */ s32 m208;
} DnsName;

typedef struct DnsRequest {
    /* 0x000 */ s16 mUsed; /* 1: waiting */
    /* 0x002 */ u8 unk2[0x18 - 0x2];
    /* 0x018 */ s32 mTimer;
    /* 0x01C */ s32 m1C;
    /* 0x020 */ u8 unk20[0x11C - 0x20];
} DnsRequest;

/* A query being built (its message buffer). */
typedef struct DnsQuery {
    /* 0x00 */ s16 mUsed;
    /* 0x02 */ s16 mIndex;
    /* 0x04 */ s16 mSock;
    /* 0x06 */ u16 mId;
    /* 0x08 */ s16 m8;
    /* 0x0A */ s16 mA;
    /* 0x0C */ s32 mC;
    /* 0x10 */ s16 m10;
    /* 0x12 */ s16 m12;
    /* 0x14 */ u8 unk14[4];
    /* 0x18 */ DnsBuf* mBuf;
    /* 0x1C */ s32 m1C;
    /* 0x20 */ u8 unk20[8];
    /* 0x28 */ s16 m28;
    /* 0x2A */ u8 unk2A[0xA];
    /* 0x34 */ s32 m34;
    /* 0x38 */ u8 unk38[4];
} DnsQuery;

/* The resolver's state (0x40 bytes, lbl_804A2238). */
typedef struct DnsState {
    /* 0x00 */ s16 mActive;
    /* 0x02 */ u8 unk2[6];
    /* 0x08 */ s16 mServerCount;
    /* 0x0A */ u8 unkA[2];
    /* 0x0C */ DnsServer* mServers;
    /* 0x10 */ s16 m10;
    /* 0x12 */ s16 mTries;
    /* 0x14 */ s16 mBufSize;
    /* 0x16 */ u8 unk16[2];
    /* 0x18 */ u8* mBufBase;
    /* 0x1C */ s16 mBufCount;
    /* 0x1E */ u8 unk1E[2];
    /* 0x20 */ DnsBuf* mBufs;
    /* 0x24 */ s16 mSockCount;
    /* 0x26 */ s16 mNameCount;
    /* 0x28 */ s16 mRequestCount;
    /* 0x2A */ u8 unk2A[2];
    /* 0x2C */ DnsSock* mSocks;
    /* 0x30 */ DnsName* mNames;
    /* 0x34 */ DnsRequest* mRequests;
    /* 0x38 */ s16 mQueryCount;
    /* 0x3A */ u8 unk3A[2];
    /* 0x3C */ DnsQuery* mQueries;
} DnsState;

extern DnsState lbl_804A2238;
#define gDns lbl_804A2238

void fn_80085F98(void);
s32 fn_80087080(DnsQuery* q);

s32 dns_term(void) {
    DnsQuery* q;
    s16 i;
    s32 r;

    gDns.mActive = 0;
    q = gDns.mQueries;
    r = fn_8009D044(fn_80085F98);
    for (i = 0; i < gDns.mQueryCount; i++, q++) {
        if (q->mUsed != 0) {
            fn_80087080(q);
        }
    }
    fn_800731BC(&gDns);
    return r;
}

s32 dns_init(void) {
    DnsBuf* b;
    DnsServer* s;
    DnsSock* k;
    DnsName* n;
    DnsRequest* rq;
    DnsQuery* q;
    s16 i;

    if (fn_800736B4(8) != 0) {
        return -9;
    }
    fn_80074940(&gDns, 0, 0x40);
    fn_800731CC(&gDns);
    for (i = 0, b = gDns.mBufs; i < gDns.mBufCount; b++) {
        b->mUsed = 0;
        b->mData = gDns.mBufBase + gDns.mBufSize * i++;
    }
    for (i = 0, s = gDns.mServers; i < gDns.mServerCount; i++, s++) {
        s->mFamily = 0;
    }
    for (i = 0, k = gDns.mSocks; i < gDns.mSockCount; i++, k++) {
        k->mUsed = 0;
        k->m20 = 0;
    }
    for (i = 0, n = gDns.mNames; i < gDns.mNameCount; i++, n++) {
        n->mUsed = 0;
        n->m104 = 0;
        n->m204 = 0;
        n->m208 = 0;
    }
    for (i = 0, rq = gDns.mRequests; i < gDns.mRequestCount; i++, rq++) {
        rq->mUsed = 0;
        rq->mTimer = 0;
        rq->m1C = 0;
    }
    for (i = 0, q = gDns.mQueries; i < gDns.mQueryCount; q++) {
        q->mIndex = i++;
        q->mUsed = 0;
        q->mSock = -1;
        q->mId = 0;
        q->mC = -1;
        q->m10 = -0x41;
        q->m12 = 0;
        q->mBuf = 0;
        q->m1C = 0;
        q->m34 = 0;
        q->m28 = 0;
    }
    gDns.mActive = 1;
    return fn_8009D0AC(fn_80085F98, 1000);
}

s32 dns_close(s16 n) {
    if (n < 0 || n > gDns.mQueryCount) {
        return -2;
    }
    if (gDns.mQueries[n].mUsed == 0) {
        return -2;
    }
    return fn_80087080(&gDns.mQueries[n]);
}

void fn_8008603C(void);
void fn_80086410(void);
void fn_80087154(DnsRequest* rq, s32 a);

/* The resolver's tick: the sockets, then each waiting request's timer. */
void fn_80085F98(void) {
    DnsRequest* rq;
    s16 i;

    if (gDns.mActive == 0) {
        return;
    }
    fn_80086410();
    rq = gDns.mRequests;
    for (i = 0; i < gDns.mRequestCount; i++, rq++) {
        if (rq->mUsed == 1 && rq->mTimer > 0) {
            if (--rq->mTimer <= 0) {
                fn_80087154(rq, 1);
            }
        }
    }
    fn_8008603C();
}

/* A request's view of the server list: the next server to try. */
typedef struct DnsTry {
    /* 0x00 */ u8 unk0[0x10];
    /* 0x10 */ s16 mTried;
    /* 0x12 */ u8 unk12[2];
    /* 0x14 */ s16 mFirst;
} DnsTry;

DnsServer* fn_80086398(DnsTry* t) {
    DnsServer* s;
    s16 i;

    for (i = 0; i < gDns.mServerCount; i++) {
        s = &gDns.mServers[(t->mFirst + t->mTried) % gDns.mServerCount];
        if (s->mFamily != 0) {
            if (t->mTried < gDns.mTries) {
                return s;
            }
            return 0;
        }
        t->mTried++;
    }
    return 0;
}

DnsQuery* fn_800876D4(DnsQuery* q, s32 a);

DnsQuery* fn_800866B0(s16 sock) {
    DnsQuery* q;
    DnsQuery* r;
    s16 i;

    q = gDns.mQueries;
    for (i = 0; i < gDns.mQueryCount; i++, q++) {
        if (q->mUsed == 1 && sock == q->mSock) {
            break;
        }
    }
    if (i >= gDns.mQueryCount) {
        q = 0;
    }
    r = q;
    if (r != 0) {
        q->mA = 1;
        if (q->m10 < 0) {
            r = fn_800876D4(q, 0);
        }
    }
    return r;
}

/* Encodes a dotted name as DNS labels (a length byte before each part):
 * the encoded length, or -2 for an empty or over-long label. */
s32 fn_800868BC(u8* dst, const u8* name, s16 len) {
    u8* lenp;
    u8* out;
    s16 i;
    u8 n;
    u8 c;

    lenp = dst;
    n = 0;
    i = 0;
    out = dst + 1;
    for (; i < len; i++, out++, name++) {
        c = *name;
        if (c == '.') {
            if (n == 0) {
                return -2;
            }
            *lenp = n;
            lenp = out;
            n = 0;
        } else {
            if (++n > 0x3F) {
                return -2;
            }
            *out = c;
        }
    }
    if (n == 0) {
        return -2;
    }
    *lenp = n;
    *out = 0;
    return len + 2;
}

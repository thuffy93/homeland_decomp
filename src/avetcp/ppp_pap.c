/* AVE-TCP: ppp_pap, PAP (RFC 1334; see docs/avetcp.md).
 * NONMATCHING: pap_request and pap_check (noted there). */
#include "avetcp/avetcp.h"
#include "ppp_api.h"
#include "ppp_task.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u8 PP_fsm_no_check[];
extern u8 PP_fsm_no_action[];

s32 AT_PPP_AUTH_GetPassword();
s32 AT_PPP_PAP_UnAssign();
s32 AT_PPP_PAP_Assign();
void AT_PPP_AUTH_SetMessageLen(u16 v);
s32 PP_Com_reflush();
s32 PP_ComReadedLen();
s32 PP_ComRead();
s32 PP_ComWrite();
s32 PP_ComOpen();
s32 AT_SignalSemaphore();
s32 AT_WaitSemaphore();
s32 AT_WaitTaskWithMiliSec();
s32 AT_strcmp();
u32 AT_strlen();
s16 PP_doipv6cp_compress();
s16 PP_doipv6cp_address();
s32 ppp_is_abort();
s16 PP_chap_monitor();
s32 PP_dochap_user(u8 *arg0, u8 *arg1, u8 *arg2);
s32 PP_doppp_active();
s32 PP_fsm_close();
s32 PP_fsm_down();
s32 PP_fsm_sendreq();
s16 PP_fsm_send(void *fsm, u8 code, u8 id, void *bp);
s16 PP_ntohcnf();
s32 PP_ntohip();
s32 PP_htonip();
s16 PP_ipcp_monitor();
s16 PP_doipcp_compress();
s16 PP_doipcp_remote_dns2_address();
s16 PP_doipcp_remote_dns1_address();
s16 PP_doipcp_dns2_address();
s16 PP_doipcp_dns1_address();
s16 PP_doipcp_remote_address();
s16 PP_doipcp_address();
s16 PP_doipcp_open();
s16 PP_lcp_monitor();
s16 PP_dolcp_open();
s32 ppp_ready();
s16 PP_dqdata();
s8 ** PP_qdata();
s16 PP_pullup();
s32 PP_trim_mbuf();
s16 PP_len_p();
void * PP_alloc_mbuf_work();
s16 PP_TimerDriverInitialize();
s32 PP_timerproc();
s32 PP_set_timer();
s32 PP_stop_timer();
s32 PP_ntohtcp();
s32 PP_htontcp();
s32 pp_init();
s32 ppp_iostatus();

void AT_PPP_PAP_Term(void);
s32 AT_PPP_PAP_Init(void);
s16 PP_pap_monitor(u8 *arg0);
void PP_pap_init(u8 *arg0);
s32 PP_pap_remote(u8 *arg0);
void PP_pap_local(u8 *arg0);
void PP_pap_proc(struct PapFsm *fsm, struct PapFrame *bp);
s32 PP_dopap_user(u8 *arg0, u8 *arg1, u8 *arg2);
void PP_pap_down(u8 *arg0);
void pap_timeout(u8 *arg0);
struct PapFsm;
struct PapFrame;
s16 pap_request(struct PapFsm *fsm, u8 *hdr, struct PapFrame *bp);
s16 pap_check(struct PapFsm *fsm, u8 *hdr, struct PapFrame *bp);
u8 *pap_makereq(u8 *arg0);
s32 PP_direct_pk_stat(void);
s32 PP_direct_pk_recv(u8 *arg0, u16 arg1);
s32 PP_direct_pk_send(s32 arg0, s32 arg1);
s32 PP_pkd_ppp_close(void);
s32 PP_pkd_ipcp_open(void);
s32 PP_pkd_ipv6cp_standby(s32 arg0, s32 arg1, s32 arg2);
s32 PP_pkd_ipcp_standby(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s16 PP_pkd_chap_open(void);
s16 PP_pkd_pap_open(void);
s32 PP_pkd_lcp_open(u8 *arg0);
s16 set_com_port(s16 unused, s16 arg1, u8 *arg2);
s16 PP_slhc_remember();

/* A received frame (an mbuf: the data pointer and the bytes left). */
typedef struct PapFrame {
    u8 *mData;
    u16 mLen;
} PapFrame;

/* The PAP buffers (AT_PppPapParam); names are descriptive. */
typedef struct PapParam {
    u8 *mUser;    /* 0x00: the peer's name */
    u8 *mPass;    /* 0x04: the peer's password */
    u8 *mMsg;     /* 0x08: the text of the peer's Ack or Nak */
    u8 unkC[6];
    u8 mTries;    /* 0x12 */
    u8 mRetry;    /* 0x13 */
    u16 mTimeout; /* 0x14: in seconds */
} PapParam;

/* What the PAP machine keeps (the fsm's protocol data). */
typedef struct PapPdv {
    u8 *mName;
    u8 *mSecret;
    const u8 *mMessage; /* 0x08: why it failed */
} PapPdv;

/* PAP's FSM definition: a PppFsmDef without the option sets. */
typedef struct PapFsmDef {
    const char *mName;
    u16 mProto;
    s16 mMaxCode;
    u8 m8;
    u8 mTries;      /* 0x09 */
    u8 mRetry;      /* 0x0A */
    u8 mB;
    s32 mTimeout;   /* 0x0C, ms */
    void *mFuncs[11];
} PapFsmDef;

/* The PPP link the PAP machine belongs to: the LCP machine at 4 and the
 * name the peer logged in with at 0x10C. */
typedef struct PapPpp {
    u8 unk0[2];
    u8 mFlags;
    u8 unk3;
    u8 mLcp[0x108];
    u8 *mPeerName;
} PapPpp;

/* The timer in an FSM (PP_set_timer and so on). */
typedef struct PapTimer {
    u8 unk0[0x10];
    void *mFunc; /* 0x10 */
    void *mArg;  /* 0x14 */
    u8 unk18[4];
} PapTimer;

/* The PAP state machine (as PP_fsm_* see it). */
typedef struct PapFsm {
    u8 mState;
    u8 mId;         /* 0x01: our last request's id */
    u8 mFlags;      /* 0x02: 0x10 and 0x20 the two authentication directions */
    u8 mTries;      /* 0x03 */
    u8 mTriesStart; /* 0x04 */
    u8 unk5;
    u8 mRetry;      /* 0x06 */
    u8 mRetryStart; /* 0x07 */
    s16 mFailed;    /* 0x08 */
    u8 unkA[2];
    PapPpp *mPpp;   /* 0x0C */
    PapTimer mTimer; /* 0x10 */
    PapFsmDef *mDef; /* 0x2C */
    PapPdv *mPdv;   /* 0x30 */
} PapFsm;

/* A PAP packet's header. */
typedef struct PapHdr {
    u8 mCode;
    u8 mId;
    s16 mLen;
} PapHdr;

static PapFsmDef pap_constants;
static PapPdv pap_s_pdv;
static u8 pap_usrname_58[0x80];
static u8 pap_password_59[0x80];
static PapParam AT_PppPapParam;
static u8 PP_tpp_c;

/* The next byte of a frame, or -1 (as CHAP_GET8 in ppp_chap.c). */
#define PAP_GET8(bpp) (PP_pullup((bpp), &PP_tpp_c, 1) != 1 ? -1 : (s16)PP_tpp_c)

/* The next byte of a frame, straight from the first mbuf when it has more. */
#define PAP_PULLCHAR(bpp)                                                    \
    ((bpp) != NULL && *(bpp) != NULL && (*(bpp))->mLen > 1                   \
         ? ((*(bpp))->mLen--, *(*(bpp))->mData++)                            \
         : PAP_GET8(bpp))

void AT_PPP_PAP_Term(void) {
    AT_PPP_PAP_UnAssign(&AT_PppPapParam);
}



s32 AT_PPP_PAP_Init(void) {
    AT_PPP_PAP_Assign(&AT_PppPapParam);
    return 0;
}


/* The start of a PPP FSM (an LCP, PAP or IPCP state). */
typedef struct PppFsmHead {
    u8 mState;
    u8 unk1[7];
    s16 mFailed;   /* 0x8 */
    u8 unkA[2];
    u8 *mPeer;     /* 0xC */
} PppFsmHead;


/* Waits for an FSM to open, polling the link with the lock let go; gives
 * up when the line drops, the FSM fails or its peer closes. */
s16 PP_pap_monitor(u8 *arg0) {
    PppFsmHead *fsm = (PppFsmHead *)arg0;
    u8 *peer = fsm->mPeer;

    fsm->mFailed = 0;
    while (fsm->mState != 5) {
        if (ppp_is_abort() != 0 || fsm->mFailed != 0 || *peer == 4) {
            PP_fsm_close((u8 *)fsm);
            PP_fsm_close(fsm->mPeer + 4);
            fsm->mFailed = 0;
            if (PPP_AuthErr != 0) {
                PPP_LastError = 6;
            } else {
                PPP_LastError = 5;
            }
            PPP_ConnectionStatus = 8;
            return -0x11;
        }
        if (PP_ppp_str[4] != 5) {
            return -0x12;
        }
        AT_SignalSemaphore(AT_PppTaskParam.mLock);
        AT_WaitTaskWithMiliSec(0x64);
        PP_timerproc();
        AT_WaitSemaphore(AT_PppTaskParam.mLock);
    }
    fsm->mFailed = 0;
    return 0;
}



void PP_pap_init(u8 *arg0) {
    PapFsm *fsm = (PapFsm *)(arg0 + 0x38);
    PapTimer *timer;

    if (fsm->mPdv == NULL) {
        pap_constants.mName = "Pap";
        pap_constants.mProto = 0xC023;
        pap_constants.mMaxCode = 0xE;
        pap_constants.m8 = 1;
        pap_constants.mB = 0;
        pap_constants.mTries = AT_PppPapParam.mTries;
        timer = &fsm->mTimer;
        pap_constants.mRetry = AT_PppPapParam.mRetry;
        pap_constants.mTimeout = AT_PppPapParam.mTimeout * 1000;
        pap_constants.mFuncs[0] = (void *)PP_fsm_no_action;
        pap_constants.mFuncs[1] = (void *)PP_fsm_no_action;
        pap_constants.mFuncs[2] = (void *)PP_fsm_no_action;
        pap_constants.mFuncs[3] = (void *)PP_fsm_no_action;
        pap_constants.mFuncs[4] = (void *)PP_fsm_no_action;
        pap_constants.mFuncs[5] = (void *)PP_fsm_no_action;
        pap_constants.mFuncs[6] = (void *)pap_makereq;
        pap_constants.mFuncs[7] = (void *)PP_fsm_no_check;
        pap_constants.mFuncs[8] = (void *)PP_fsm_no_check;
        pap_constants.mFuncs[9] = (void *)PP_fsm_no_check;
        pap_constants.mFuncs[10] = (void *)PP_fsm_no_check;
        fsm->mPpp = (PapPpp *)arg0;
        fsm->mDef = &pap_constants;
        fsm->mPdv = &pap_s_pdv;
        fsm->mTriesStart = fsm->mDef->mTries;
        fsm->mRetryStart = fsm->mDef->mRetry;
        fsm->unk5 = fsm->mDef->mB;
        fsm->mState = 0;
        fsm->mTries = fsm->mTriesStart;
        fsm->mRetry = fsm->mRetryStart;
        timer->mFunc = (void *)pap_timeout;
        timer->mArg = fsm;
        PP_set_timer(timer, fsm->mDef->mTimeout);
    }
}


s32 PP_pap_remote(u8 *arg0) {
    FIELD(arg0, s8 *, 0x38) = 2;
    FIELD(arg0, u8 *, 0x3A) |= 0x20;
    FIELD(arg0, u8 *, 2) |= 0x20;
    return 0;
}



void PP_pap_local(u8 *arg0) {
    FIELD(arg0, s8 *, 0x38) = 1;
    FIELD(arg0, u8 *, 0x3A) |= 0x10;
    FIELD(arg0, u8 *, 2) |= 0x10;
    FIELD(arg0, u8 *, 0x3B) = (u8) FIELD(arg0, u8 *, 0x3C);
}



/* One side of the authentication is done: clear its flag, open PAP when
 * no side is left, and go on. */
static inline void PapDone(PapFsm *fsm, u8 flag) {
    PapPpp *ppp = fsm->mPpp;

    fsm->mFlags &= ~flag;
    if (!(fsm->mFlags & 0x30)) {
        fsm->mState = 5;
    }
    PP_stop_timer(&fsm->mTimer);
    ppp->mFlags &= ~flag;
    ppp_ready(ppp);
}

/* A PAP packet: Authenticate-Request, -Ack or -Nak. */
void PP_pap_proc(PapFsm *fsm, PapFrame *bp) {
    PapHdr hdr;
    PapPdv *pdv = fsm->mPdv;

    if (PP_ntohcnf(&hdr, &bp) != 0) {
        return;
    }
    hdr.mLen -= 4;
    PP_trim_mbuf(&bp, (u16)hdr.mLen);
    switch (hdr.mCode) {
    case 1:
        if (pap_request(fsm, (u8 *)&hdr, bp) == 0) {
            PapDone(fsm, 0x10);
        }
        break;
    case 2:
        if (pap_check(fsm, (u8 *)&hdr, bp) == 0) {
            PapDone(fsm, 0x20);
        }
        break;
    case 3:
        if (pap_check(fsm, (u8 *)&hdr, bp) == 0) {
            PP_stop_timer(&fsm->mTimer);
            pdv->mName = NULL;
            pdv->mSecret = NULL;
            fsm->mFailed = 1;
            fsm->mState = 0;
            PPP_AuthErr = 1;
        }
        break;
    }
}



s32 PP_dopap_user(u8 *arg0, u8 *arg1, u8 *arg2) {
    PapPdv *pdv = ((PapFsm *)arg2)->mPdv;
    u32 ulen;
    u32 plen;

    ulen = AT_strlen(arg0);
    if (ulen >= 0x80) {
        ulen = 0x7F;
    }
    AT_memcpy(pap_usrname_58, arg0, ulen);
    pap_usrname_58[ulen] = 0;
    plen = AT_strlen(arg1);
    if (plen >= 0x80) {
        plen = 0x7F;
    }
    AT_memcpy(pap_password_59, arg1, plen);
    pap_password_59[plen] = 0;
    pdv->mName = pap_usrname_58;
    pdv->mSecret = pap_password_59;
    return 0;
}



/* Closes an FSM that is starting or open: stops its timer when it was
 * waiting on one. */
void PP_pap_down(u8 *fsm) {
    if (FIELD(fsm, u32 *, 0x30) != 0) {
        fsm[2] = 0;
        switch (fsm[0]) {
        case 0:
            break;
        case 2:
            PP_stop_timer(fsm + 0x10);
            /* fallthrough */
        case 1:
        case 5:
        case 6:
            fsm[0] = 0;
            break;
        }
    }
}



void pap_timeout(u8 *arg0) {
    u8 *temp_r4;

    temp_r4 = FIELD(arg0, u8 **, 0x30);
    if ((u8) FIELD(arg0, u8 *, 3) != 0) {
        FIELD(temp_r4, void **, 8) = (void *)"Request timeout";
        PP_fsm_sendreq(arg0);
        return;
    }
    FIELD(temp_r4, void **, 8) = (void *)"Request retry exceeded";
    PP_fsm_close(FIELD(arg0, s32 *, 0xC) + 4);
    FIELD(arg0, s16 *, 8) = 1;
}



/* The next byte of a frame, or -1. */
static inline s16 PapGet8(PapFrame **bpp) {
    return PAP_GET8(bpp);
}

/* 0 when the name and password check out (or nothing is checked). */
static inline s16 PapVerify(u8 *user, u8 *pass) {
    u8 *expect;

    if (ppp_open_mode & 2) {
        if ((expect = (u8 *)AT_PPP_AUTH_GetPassword(user)) == NULL) {
            return -1;
        }
        if (AT_strcmp(pass, expect) != 0) {
            return -1;
        }
    }
    return 0;
}

/* An Authenticate-Request: read the peer's name and password, check them
 * and answer with an Ack (2, " Welcome") or a Nak (3); the message's
 * first byte is overwritten with its length. Returns nonzero on a Nak.
 * NONMATCHING (99.8%): two registers. The original has code in r28 and the
 * answer's length in r30, here swapped. Declaration orders, a separate
 * variable for the length, a type for it, and the answer in an inline (all
 * parameter orders) don't change it. */
s16 pap_request(PapFsm *fsm, u8 *arg1, PapFrame *bp) {
    u8 *user = NULL;
    u8 *pass = NULL;
    u8 *msg;
    s8 **mb;
    s16 len;
    s16 code;

    if ((len = PAP_GET8(&bp)) != -1) {
        s16 i;
        u8 *cp;

        cp = user = AT_PppPapParam.mUser;
        for (i = len; i-- > 0;) {
            *cp++ = PAP_PULLCHAR(&bp);
        }
        *cp = 0;
    }
    if ((len = PAP_GET8(&bp)) != -1) {
        s16 i;
        u8 *cp;

        cp = pass = AT_PppPapParam.mPass;
        for (i = len; i-- > 0;) {
            *cp++ = PAP_PULLCHAR(&bp);
        }
        *cp = 0;
    }
    if (PapVerify(user, pass) == 0) {
        fsm->mPpp->mPeerName = user;
        msg = (u8 *)" Welcome";
        code = 2;
    } else {
        msg = (u8 *)" Invalid username or password";
        code = 3;
    }
    len = AT_strlen(msg);
    mb = PP_qdata(msg, len);
    **mb = len - 1;
    PP_fsm_send(fsm, code, arg1[1], mb);
    if (code == 3) {
        if (fsm->mRetry != 0) {
            fsm->mRetry--;
        } else {
            PP_fsm_close(fsm->mPpp->mLcp);
        }
    }
    return code != 2;
}



/* An Ack or Nak: keeps its text. Returns 0 when it could be read in full.
 * NONMATCHING (99.0%): register numbering only (the original: total r31, the
 * message's address r30, pdv r29, len r28). Declaration orders, inlines for
 * the text and early returns don't give it. */
s16 pap_check(PapFsm *fsm, u8 *hdr, PapFrame *bp) {
    PapPdv *pdv;
    s16 len;
    s16 n;
    s16 total;

    pdv = fsm->mPdv;
    if (hdr[1] != fsm->mId) {
        return -1;
    }
    if ((len = PapGet8(&bp)) != -1) {
        if (len != 0) {
            total = PP_len_p(bp);
            n = PP_dqdata(bp, AT_PppPapParam.mMsg, len);
            AT_PPP_AUTH_SetMessageLen(n);
            AT_PppPapParam.mMsg[n] = 0;
            pdv->mMessage = AT_PppPapParam.mMsg;
            return n < len || len < total;
        }
        AT_PPP_AUTH_SetMessageLen(0);
        return 0;
    }
    return -1;
}



/* A PAP Authenticate-Request for fsm arg0: the peer ID and the password,
 * each with its length byte. */
u8 *pap_makereq(u8 *arg0) {
    u8 **auth;
    u8 *bp;
    u8 *p;
    s32 ulen;
    s32 plen;

    auth = FIELD(arg0, u8 ***, 0x30);
    if (auth[0] == NULL || auth[1] == NULL) {
        return NULL;
    }
    bp = PP_alloc_mbuf_work(0);
    if (bp == NULL) {
        return NULL;
    }
    p = FIELD(bp, u8 **, 0);
    ulen = AT_strlen(auth[0]);
    *p++ = ulen;
    AT_memcpy(p, auth[0], ulen);
    p += ulen;
    plen = AT_strlen(auth[1]);
    *p++ = plen;
    AT_memcpy(p, auth[1], plen);
    *(u16 *)(bp + 4) += 2 + ulen + plen;
    return bp;
}

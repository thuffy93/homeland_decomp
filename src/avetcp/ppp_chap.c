/* AVE-TCP: ppp (m2c draft; see docs/avetcp.md).
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"
#include "ppp_api.h"
#include "ppp_task.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 AT_PPP_AUTH_Term();
s32 AT_PPP_AUTH_Init();
s32 * AT_PPP_AUTH_GetPassword();
s32 AT_PPP_CHAP_UnAssign();
s32 AT_PPP_CHAP_Assign();
void AT_PPP_AUTH_SetMessageLen(u16 v);
s32 AT_PPP_AUTH_MessageInit();
s32 AT_PPP_DL_UnAssign();
s32 AT_PPP_DL_Assign();
s32 AT_GC_SetPppCfgFlag();
s16 AT_GC_CheckPppCfgFlag();
s32 AT_PPP_RTOS_Term();
s32 AT_PPP_RTOS_Init();
s16 PP_ComPppoeStatus();
s16 PP_ComDialStatus();
s16 PP_ComMdmSetup();
s32 PP_ComMdmWaitToneMode(s32 arg0);
u16 PP_ComLineSence();
s32 PP_ComClose();
s32 AT_GetCurrentMiliSec();
s32 AT_GetCounter();
s32 AT_SignalSemaphore();
s32 AT_WaitSemaphore();
s32 AT_WaitTaskWithMiliSec();
s32 AT_strcpy();
u32 AT_strlen();
s32 AT_memcmp();
s32 AT_memset();
s16 PP_ipv6cp_monitor();
s16 AT_GC_PPP_Dial();
s16 PP_lcp_monitor();
s32 ppp_ready();
s32 dolcp_acfc();
s32 AT_PPP_MBUF_Init();
s16 PP_dqdata(void *bp, void *buf, u16 len);
u8 *PP_qdata(void *buf, u16 len);
u8 ** PP_pushdown();
s16 PP_pullup();
s32 PP_trim_mbuf();
s32 PP_len_p(u8 *arg0);
void * PP_alloc_mbuf_work();
s32 MD5Final();
s32 MD5Update();
s32 MD5Init();
s16 PP_get16();
s32 PP_put16();
s32 PP_put32();
s32 AT_PPP_PAP_Term();
s32 AT_PPP_PAP_Init();
s32 PP_pkd_ppp_close();
s16 PP_pkd_ipcp_open();
s32 PP_pkd_ipv6cp_standby();
s32 PP_pkd_ipcp_standby();
s16 PP_pkd_chap_open();
s16 PP_pkd_pap_open();
s16 PP_pkd_lcp_open();
s16 set_com_port();
s32 PP_slhc_free();
s32 PP_slhc_init(s16 mine, s16 his);
s32 AT_PPP_TASK_Term();
s32 AT_PPP_TASK_Init();
s16 PP_TimerDriverInitialize();
s32 PP_timerproc();
s32 PP_set_timer();
s32 PP_stop_timer();
s32 PP_start_timer();
s32 pp_init();
s32 ppp_send();
s32 ppp_output();
s16 getrevbufflen();
s32 copyrevbufftoflat();
s32 dl_del();
s16 dl_add();
s32 dixif_get_macaddress();
s32 AT_PPP_DIAL_Term();
s32 AT_PPP_DIAL_Init();
s32 PP_GoScript();

s32 ppp_term(void);
s16 ppp_init(void);
u8 *ppp_get_modem_property(void);
u8 *AT_ReadDebugBuffer(u32 arg0);
void ppp_stat(u8 *stat);
s32 ppp_stop(u8 *arg0);
s32 ppp_start(u8 *arg0);
s32 AT_PPP_Stat(u8 *arg0);
s16 AT_PPP_Start(u8 *arg0);
s32 ppp_is_abort(void);
s32 ppp_close_sub(void);
s32 ppp_open_sub(void);
void AT_PPP_CHAP_Term(void);
s32 AT_PPP_CHAP_Init(void);
s32 PP_chap_monitor(struct PppFsmHead *fsm);
void PP_chap_init(u8 *arg0);
s32 PP_chap_remote(u8 *arg0);
s32 PP_chap_local(u8 *arg0);
void PP_chap_proc(struct ChapFsm *fsm, struct ChapFrame *bp);
s32 PP_dochap_user(u8 *arg0, u8 *arg1, u8 *arg2);
void PP_chap_down(u8 *arg0);
void chap_timeout(struct ChapFsm *fsm);
struct ChapFsm;
struct ChapFrame;
s16 chap_check(struct ChapFsm *fsm, u8 *hdr, struct ChapFrame *bp);
struct ChapFsm;
struct ChapFrame;
void chap_req_challenge(struct ChapFsm *fsm, u8 *hdr, struct ChapFrame *bp);
u8 *chap_makereq(u8 *arg0);
s32 PP_doppp_active(u8 *arg0);
void AT_PPP_DL_Term(void);
s16 AT_PPP_DL_Init(void);
s32 AT_PPP_RawSend(s16 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 AT_PPP_Send(s16 arg0, s32 arg1, s32 arg2);
typedef struct PppBufPool {
    u8 pad[0xC];
    s16 *mUsed;
    u32 mBase;
    s16 mSize;
    s16 mCount;
} PppBufPool;

s32 AT_PPP_FreeBuff(s16 arg0, u32 arg1);
s32 AT_PPP_Ctl_MultiCast(s16 arg0);
s32 AT_PPP_Ctl_UniCast(s16 arg0);
s32 AT_PPP_Get_MacAddress(s16 arg0);
s32 AT_PPP_Get_MacAddressLen(s16 arg0);
s16 AT_PPP_Get_MTU(s16 arg0);
s32 AT_PPP_Close(s16 arg0);
s16 AT_PPP_Open(s16 arg0, s16 arg1);
s32 AT_PPP_GetEUI64(s16 arg0, u8 *arg1);
void PP_fsm_init(u8 *arg0);
void PP_fsm_close(u8 *f);
void PP_fsm_down(u8 *arg0);
void PP_fsm_start(u8 *arg0);
void PP_fsm_timeout(u8 *arg0);
void PP_fsm_proc(u8 *arg0, u8 **arg1);
void PP_fsm_reset(u8 *arg0);
s32 PP_fsm_sendreq(u8 *arg0);
s32 PP_fsm_send(u8 *fsm, u8 code, u8 id, u8 *buf);
void PP_fsm_timer(s32 arg0);
s32 PP_fsm_no_check(void);
void PP_fsm_no_action(void);
s32 PP_ntohopt(u8 *arg0, s32 arg1);
s16 PP_ntohcnf(u8 *arg0, s32 arg1);
u16 PP_cksum(u8 *p, u8 *pkt, u16 len);
s32 PP_ChksumMbuf(s32 arg0, u8 *arg1, u16 arg2);
u32 PP_ntohip(u8 *arg0, u8 **arg1);
u8 **PP_htonip(u8 *arg0, s32 arg1, u16 arg2);
s32 PP_ipcp_monitor(u8 *arg0);
void PP_ipcp_init(u8 *arg0);

typedef struct PppOptTmpl {
    u32 w[9];
} PppOptTmpl;

typedef struct PppOptSet {
    s16 mCount;
    PppOptTmpl mWant;
    PppOptTmpl mAllow;
} PppOptSet;

// IPCP's FSM definition (ipcp_constants): name, protocol, timers, callbacks, option sets.
typedef struct PppFsmDef {
    void *mName;
    s16 mProto;
    s16 mMaxCode;
    s8 m8;
    s8 m9;
    s8 mA;
    s8 mB;
    s32 mTimeout;
    void *mFuncs[11];
    PppOptSet mLocal;
    PppOptSet mPeer;
} PppFsmDef;
s32 PP_doipcp_compress(s16 arg0, u8 *arg1);
s32 PP_doipcp_remote_dns2_address(u8 *arg0, s32 arg1);
s32 PP_doipcp_remote_dns1_address(u8 *arg0, s32 arg1);
s32 PP_doipcp_dns2_address(u8 *arg0, s32 arg1);
s32 PP_doipcp_dns1_address(u8 *arg0, s32 arg1);
s32 PP_doipcp_remote_address(u8 *arg0, s32 arg1);
s32 PP_doipcp_address(u8 *arg0, s32 arg1);
s32 PP_doipcp_open(u8 *arg0);
void ipcp_free(u8 *arg0);
void ipcp_starting(u8 *arg0);
/* LCP's options on a link (at the FSM's 0x30): what each side wants and
 * what was agreed (0x24 bytes each), and then the link's ACCM state. */
typedef struct PppLcpOpts {
    s16 mFlags;
    u8 unk2[2];
    u32 m4;
    u32 m8;
    u8 unkC[2];
    s16 mE;
    u8 unk10[0x14];
} PppLcpOpts;

typedef struct PppLcpSide {
    s16 mFlags;
    u8 unk2[2];
    PppLcpOpts mWant;
    PppLcpOpts mGot;
} PppLcpSide;

typedef struct PppLcpLink {
    PppLcpSide mLocal;
    PppLcpSide mPeer;
    s32 m98;
} PppLcpLink;

void ipcp_opening(u8 *arg0);
void ipcp_closing(u8 *arg0);
void ipcp_stopping(s32 arg0);
void ipcp_reset(u8 *arg0);

/* The PPP configuration block: its status callback. */
typedef struct PppCb {
    /* 0x00 */ u16 mFlags; /* 2, 4: see the callers */
    /* 0x02 */ s16 m02;
    /* 0x04 */ u8 unk04[0x8];
    /* 0x0C */ s32 m0C;
    /* 0x10 */ s32 m10;
    /* 0x14 */ u8 unk14[0x4];
    /* 0x18 */ s32 (*mReport)(s16 status, s32 arg);
    /* 0x1C */ s16 m1C;
    /* 0x1E */ s16 m1E;
    /* 0x20 */ s16 m20;
    /* 0x22 */ u8 unk22[0x46];
    /* 0x68 */ s32 m68;
    /* 0x6C */ s32 m6C;
    /* 0x70 */ s32 m70;
    /* 0x74 */ s32 m74;
    /* 0x78 */ s32 m78;
    /* 0x7C */ u8 unk7C[0xE];
    /* 0x8A */ s16 m8A;
    /* 0x8C */ s16 m8C;
    /* 0x8E */ u8 unk8E[0xA];
    /* 0x98 */ u16 m98;
    /* 0x9A */ u16 m9A;
    /* 0x9C */ s32 m9C;
    /* 0xA0 */ u16 mA0;
    /* 0xA2 */ u16 mA2;
    /* 0xA4 */ s16 mA4;
    /* 0xA6 */ u8 unkA6[0x2];
    /* 0xA8 */ s32 mA8;
    /* 0xAC */ s32 mAC;
    /* 0xB0 */ s32 mB0;
    /* 0xB4 */ s32 mB4;
    /* 0xB8 */ s32 mB8;
    /* 0xBC */ s32 mBC;
    /* 0xC0 */ u8 unkC0[0x4C];
    /* 0x10C */ u8 *m10C;
} PppCb;

static u8 PP_tpp_c;
static u16 chap_value_len;

/* A received frame (an mbuf: the data pointer and the bytes left). */
typedef struct ChapFrame {
    u8 *mData;
    u16 mLen;
} ChapFrame;

/* The CHAP buffers (AT_PppChapParam); names are descriptive. */
typedef struct ChapParam {
    u8 *mPeerName;  /* 0x00: the name in the peer's challenge */
    u8 *mRespName;  /* 0x04: the name in the peer's response */
    u8 *mOurValue;  /* 0x08: our challenge (length byte, value) */
    u8 *mValue;     /* 0x0C: the challenge value */
    u8 *mRespValue; /* 0x10: the value in the peer's response */
    u8 *mHashIn;    /* 0x14: id, secret and value, as MD5 hashes them */
    u8 *mCheckIn;   /* 0x18: id and secret, to check a response */
    u8 *mResponse;  /* 0x1C: the response being built */
    u8 *mMsg;       /* 0x20: the hash, then the Success/Failure text */
    u8 *mPeerMsg;   /* 0x24: the text of the peer's Success/Failure */
    u8 unk28[4];       /* 0x28: the buffers' sizes, in the same order */
    s16 mOurValueSize; /* 0x2C */
    u8 unk2E[8];
    s16 mResponseSize; /* 0x36 */
    u8 unk38[2];
    s16 mPeerMsgSize;  /* 0x3A */
    u8 mTries;         /* 0x3C */
    u8 mRetry;         /* 0x3D */
    u16 mTimeout;      /* 0x3E: in seconds */
} ChapParam;

/* What the CHAP machine keeps (the fsm's protocol data): our name and
 * secret, and the id and length of the response last sent. */
typedef struct ChapPdv {
    u8 *mName;
    u8 *mSecret;
    const char *mMessage; /* 0x08: why it failed */
    s16 mWaiting;  /* 0x0C: our challenge is unanswered */
    u8 mId;   /* 0x0E */
    u8 unk0F;
    u16 mLen; /* 0x10 */
} ChapPdv;

/* The timer in an FSM (PP_set_timer and so on). */
typedef struct ChapTimer {
    u8 unk0[0x10];
    void *mFunc; /* 0x10 */
    void *mArg;  /* 0x14 */
    u8 unk18[4];
} ChapTimer;

/* The CHAP state machine (as PP_fsm_* see it). */
typedef struct ChapFsm {
    u8 mState;
    u8 mId;         /* 0x01: our last challenge's id */
    u8 mFlags;      /* 0x02: 0x10 and 0x20 the two authentication directions */
    u8 mTries;      /* 0x03 */
    u8 mTriesStart; /* 0x04 */
    u8 unk5;
    u8 mRetry;      /* 0x06 */
    u8 mRetryStart; /* 0x07 */
    s16 mFailed;    /* 0x08 */
    u8 unkA[2];
    u8 *mPpp;       /* 0x0C: the LCP machine at 4, CHAP's at 0xA0 */
    ChapTimer mTimer; /* 0x10 */
    struct ChapFsmDef *mDef; /* 0x2C */
    ChapPdv *mPdv;  /* 0x30 */
} ChapFsm;

/* CHAP's FSM definition: a PppFsmDef without the option sets. */
typedef struct ChapFsmDef {
    const char *mName;
    u16 mProto;
    s16 mMaxCode;
    u8 m8;
    u8 mTries;      /* 0x09 */
    u8 mRetry;      /* 0x0A */
    u8 mB;
    s32 mTimeout;   /* 0x0C, ms */
    void *mFuncs[11];
} ChapFsmDef;

/* The name our challenges carry. The original's string pool starts with it,
 * ahead of PP_chap_init's "Chap", so it was defined before that function. */
typedef struct ChapName {
    char mText[7];
} ChapName;
static const ChapName chap_name = { "avetcp" };

static u8 chap_usrname_90[0x80];
static u8 chap_password_91[0x80];
static ChapPdv chap_s_pdv;
static ChapFsmDef chap_constants;
static ChapParam AT_PppChapParam;

/* RFC 1321's MD5_CTX. */
typedef struct ChapMd5Ctx {
    u32 mState[4];
    u32 mCount[2];
    u8 mBuffer[64];
} ChapMd5Ctx;

/* The next byte of a frame, or -1 (as LCP_GET8 in ppp_lcp_2.c). */
#define CHAP_GET8(bpp) (PP_pullup((bpp), &PP_tpp_c, 1) != 1 ? -1 : (s16)PP_tpp_c)

/* The next byte of a frame, straight from the first mbuf when it has more. */
#define CHAP_PULLCHAR(bpp)                                                  \
    ((bpp) != NULL && *(bpp) != NULL && (*(bpp))->mLen > 1                   \
         ? ((*(bpp))->mLen--, *(*(bpp))->mData++)                            \
         : CHAP_GET8(bpp))

void AT_PPP_CHAP_Term(void) {
    AT_PPP_CHAP_UnAssign(&AT_PppChapParam);
}



s32 AT_PPP_CHAP_Init(void) {
    AT_PPP_CHAP_Assign(&AT_PppChapParam);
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


/* Brings up CHAP when the flags ask for it (sending the challenge) and
 * waits for it to open, polling the link with the lock let go. */
s32 PP_chap_monitor(PppFsmHead *fsm) {
    u8 *peer = fsm->mPeer;

    if (ppp_open_mode & 2) {
        PP_fsm_timer((s32)fsm);
        PP_fsm_send((u8 *)fsm, 1, 0, chap_makereq((u8 *)fsm));
    }
    fsm->mFailed = 0;
    while (fsm->mState != 5) {
        if (ppp_is_abort() != 0 || fsm->mFailed != 0 || *peer == 4) {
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



/* Fills in CHAP's FSM definition and sets up its machine (at 0xA0 of the
 * link), once. */
void PP_chap_init(u8 *arg0) {
    ChapFsm *fsm = (ChapFsm *)(arg0 + 0xA0);
    ChapTimer *timer;

    if (fsm->mPdv == NULL) {
        chap_constants.mName = "Chap";
        chap_constants.mProto = 0xC223;
        chap_constants.mMaxCode = 0x70;
        chap_constants.m8 = 3;
        chap_constants.mB = 0;
        chap_constants.mTries = AT_PppChapParam.mTries;
        timer = &fsm->mTimer;
        chap_constants.mRetry = AT_PppChapParam.mRetry;
        chap_constants.mTimeout = AT_PppChapParam.mTimeout * 1000;
        chap_constants.mFuncs[0] = (void *)PP_fsm_no_action;
        chap_constants.mFuncs[1] = (void *)PP_fsm_no_action;
        chap_constants.mFuncs[2] = (void *)PP_fsm_no_action;
        chap_constants.mFuncs[3] = (void *)PP_fsm_no_action;
        chap_constants.mFuncs[4] = (void *)PP_fsm_no_action;
        chap_constants.mFuncs[5] = (void *)PP_fsm_no_action;
        chap_constants.mFuncs[6] = (void *)chap_makereq;
        chap_constants.mFuncs[7] = (void *)PP_fsm_no_check;
        chap_constants.mFuncs[8] = (void *)PP_fsm_no_check;
        chap_constants.mFuncs[9] = (void *)PP_fsm_no_check;
        chap_constants.mFuncs[10] = (void *)PP_fsm_no_check;
        fsm->mPpp = arg0;
        fsm->mDef = &chap_constants;
        fsm->mPdv = &chap_s_pdv;
        fsm->mTriesStart = fsm->mDef->mTries;
        fsm->mRetryStart = fsm->mDef->mRetry;
        fsm->unk5 = fsm->mDef->mB;
        fsm->mState = 0;
        fsm->mTries = fsm->mTriesStart;
        fsm->mRetry = fsm->mRetryStart;
        timer->mFunc = (void *)chap_timeout;
        timer->mArg = fsm;
        PP_set_timer(timer, fsm->mDef->mTimeout);
    }
}



s32 PP_chap_remote(u8 *arg0) {
    FIELD(arg0, s8 *, 0xA0) = 2;
    FIELD(arg0, u8 *, 0xA2) |= 0x20;
    FIELD(arg0, u8 *, 2) |= 0x20;
    return 0;
}



s32 PP_chap_local(u8 *arg0) {
    u8 *p = arg0 + 0xA0;

    p[0] = 1;
    arg0[0xA2] |= 0x10;
    arg0[2] |= 0x10;
    p[3] = p[4];
    return 0;
}



/* A CHAP packet's header. */
typedef struct ChapHdr {
    u8 mCode;
    u8 mId;
    s16 mLen;
} ChapHdr;

/* Closes CHAP and LCP. */
static inline void ChapClose(ChapFsm *fsm) {
    u8 *ppp = fsm->mPpp;

    PP_fsm_close(ppp + 0xA0);
    PP_fsm_close(ppp + 4);
}

/* CHAP failed: closes CHAP and LCP. */
static inline void ChapFail(ChapFsm *fsm) {
    ChapClose(fsm);
    fsm->mFailed = 1;
}

/* One side of the authentication is done: clear its flag and open CHAP
 * (unless the other side, 0x10, is still pending). */
static inline void ChapDone(ChapFsm *fsm, u8 *ppp, u8 flag) {
    PP_stop_timer(&fsm->mTimer);
    if (!((fsm->mFlags &= ~flag) & 0x10)) {
        fsm->mState = 5;
    }
    ppp[2] &= ~flag;
}

/* The peer accepted us: CHAP is done in both directions. */
static inline void ChapAccepted(ChapFsm *fsm, u8 *ppp) {
    ChapDone(fsm, ppp, 0x10);
    ppp[2] &= ~0x20;
    ppp_ready(ppp);
}

/* We accepted the peer. */
static inline void ChapVerified(ChapFsm *fsm, u8 *ppp) {
    ChapDone(fsm, ppp, 0x20);
    ppp_ready(ppp);
}

/* Reads the text of a Success or Failure. */
static inline void ChapReadMessage(ChapFrame *bp, s16 len) {
    AT_PPP_AUTH_SetMessageLen(PP_dqdata(bp, AT_PppChapParam.mPeerMsg, AT_PppChapParam.mPeerMsgSize < len ? AT_PppChapParam.mPeerMsgSize : len));
}


/* A CHAP packet: Challenge, Response, Success or Failure. */
void PP_chap_proc(ChapFsm *fsm, ChapFrame *bp) {
    ChapHdr hdr;

    if (PP_ntohcnf((u8 *)&hdr, (s32)&bp) == -1) {
        return;
    }
    hdr.mLen -= 4;
    PP_trim_mbuf(&bp, (u16)hdr.mLen);
    switch (hdr.mCode) {
    case 1:
        chap_req_challenge(fsm, (u8 *)&hdr, bp);
        break;
    case 2:
        if (chap_check(fsm, (u8 *)&hdr, bp) == 0) {
            if (ppp_open_mode & 2) {
                ChapAccepted(fsm, fsm->mPpp);
            } else {
                ChapVerified(fsm, fsm->mPpp);
            }
        }
        break;
    case 3:
        ChapReadMessage(bp, hdr.mLen);
        PP_stop_timer(&fsm->mTimer);
        ChapAccepted(fsm, fsm->mPpp);
        break;
    case 4:
        ChapReadMessage(bp, hdr.mLen);
        PP_stop_timer(&fsm->mTimer);
        ChapFail(fsm);
        PPP_AuthErr = 1;
        break;
    }
}



s32 PP_dochap_user(u8 *arg0, u8 *arg1, u8 *arg2) {
    ChapPdv *pdv = ((ChapFsm *)arg2)->mPdv;

    if (AT_strlen(arg0) >= 0x80U) {
        arg0[0x7F] = 0;
    }
    if (AT_strlen(arg1) >= 0x80U) {
        arg1[0x7F] = 0;
    }
    AT_strcpy(chap_usrname_90, arg0);
    AT_strcpy(chap_password_91, arg1);
    pdv->mName = chap_usrname_90;
    pdv->mSecret = chap_password_91;
    return 0;
}



void PP_chap_down(u8 *arg0) {
    if ((u32) FIELD(arg0, u32 *, 0x30) != 0U) {
        FIELD(arg0, s8 *, 2) = 0;
        PP_stop_timer(arg0 + 0x10);
        FIELD(arg0, s8 *, 0) = 0;
    }
}



/* Sends the response in buf (again) and starts the timer. */
static inline void ChapSendResponse(ChapFsm *fsm, ChapPdv *pdv, u8 *buf) {
    u8 *bp = PP_qdata(buf, pdv->mLen);
    u8 id = pdv->mId;

    PP_fsm_send((u8 *)fsm, 2, id, bp);
    PP_start_timer(&fsm->mTimer);
    fsm->mTries--;
}

void chap_timeout(ChapFsm *fsm) {
    ChapPdv *pdv = fsm->mPdv;

    if (pdv->mWaiting != 0) {
        if (fsm->mTries != 0) {
            pdv->mMessage = "Request timeout";
            PP_fsm_sendreq((u8 *)fsm);
        } else {
            pdv->mMessage = "Request retry exceeded";
            ChapFail(fsm);
        }
    } else if (fsm->mTries != 0) {
        ChapSendResponse(fsm, pdv, AT_PppChapParam.mResponse);
    } else {
        ChapFail(fsm);
    }
}



/* A Response from the peer to our challenge: read its value and name,
 * compute MD5(id, secret, our value) with the secret for that name (or
 * our own), and answer Success ("Wellcome!!") or Failure ("Fail!!").
 * The strict check (failing on a mismatch) is only done when
 * ppp_open_mode bit 1 is set. */
s16 chap_check(ChapFsm *fsm, u8 *hdr, ChapFrame *bp) {
    ChapMd5Ctx ctx;
    s16 total;
    ChapPdv *pdv;
    u8 *name = NULL;
    u8 *value = NULL;
    s16 vlen;
    u8 *secret = NULL;
    s32 i;
    u8 *cp;
    u8 *out;
    s16 nlen;
    s16 len;
    s32 code;
    s16 r;

    pdv = fsm->mPdv;
    if (hdr[1] != fsm->mId) {
        return -1;
    }
    total = ((s16 *)hdr)[1];
    if ((vlen = CHAP_GET8(&bp)) != -1) {
        cp = value = AT_PppChapParam.mRespValue;
        for (i = 0; i < vlen; i++) {
            *cp++ = CHAP_PULLCHAR(&bp);
        }
    }
    nlen = total - vlen - 1;
    if (nlen < 0) {
        nlen = 0;
    }
    if (nlen >= 0x80) {
        nlen = 0x7F;
    }
    if (nlen != 0) {
        s32 k;
        u8 *q;

        q = name = AT_PppChapParam.mRespName;
        for (k = 0; k < nlen; k++) {
            *q++ = CHAP_PULLCHAR(&bp);
        }
        *q = 0;
    }
    if (ppp_open_mode & 2) {
        secret = (u8 *)AT_PPP_AUTH_GetPassword(name);
        if (secret == NULL) {
            AT_strcpy(AT_PppChapParam.mMsg, "Fail!!");
            out = PP_qdata(AT_PppChapParam.mMsg, AT_strlen(AT_PppChapParam.mMsg));
            PP_fsm_send((u8 *)fsm, 4, hdr[1], out);
            return -1;
        }
    }
    AT_PppChapParam.mCheckIn[0] = hdr[1];
    if (ppp_open_mode & 2) {
        AT_strcpy(AT_PppChapParam.mCheckIn + 1, secret);
    } else {
        AT_strcpy(AT_PppChapParam.mCheckIn + 1, pdv->mSecret);
    }
    if (ppp_open_mode & 2) {
        len = AT_strlen(secret);
    } else {
        len = AT_strlen(pdv->mSecret);
    }
    MD5Init(&ctx);
    MD5Update(&ctx, AT_PppChapParam.mCheckIn, len + 1);
    MD5Update(&ctx, AT_PppChapParam.mOurValue + 1, chap_value_len);
    MD5Final(AT_PppChapParam.mMsg, &ctx);
    if (AT_memcmp(AT_PppChapParam.mMsg, value, 0x10) == 0) {
        AT_strcpy(AT_PppChapParam.mMsg, "Wellcome!!");
        code = 3;
        r = 0;
    } else if (ppp_open_mode & 2) {
        AT_strcpy(AT_PppChapParam.mMsg, "Fail!!");
        code = 4;
        r = -1;
    } else {
        AT_strcpy(AT_PppChapParam.mMsg, "Wellcome!!");
        code = 3;
        r = 0;
    }
    out = PP_qdata(AT_PppChapParam.mMsg, AT_strlen(AT_PppChapParam.mMsg));
    PP_fsm_send((u8 *)fsm, code, hdr[1], out);
    return r;
}


/* A Challenge from the peer: read the value and the peer's name, answer
 * with MD5(id, secret, value) and our name, and start the timer; when the
 * retries run out, close CHAP and LCP. */
void chap_req_challenge(ChapFsm *fsm, u8 *hdr, ChapFrame *bp) {
    ChapMd5Ctx ctx;
    s16 total;
    ChapPdv *pdv;
    u8 *value = NULL;
    s16 vlen;
    s32 i;
    u8 *cp;
    u16 nlen;
    s32 off;
    u16 len;
    u16 slen;

    total = ((s16 *)hdr)[1];
    pdv = fsm->mPdv;
    if ((vlen = CHAP_GET8(&bp)) != -1) {
        cp = value = AT_PppChapParam.mValue;
        for (i = 0; i < vlen; i++) {
            *cp++ = CHAP_PULLCHAR(&bp);
        }
    }
    nlen = total - vlen - 1;
    if (nlen >= 0x80) {
        nlen = 0x7F;
    }
    if (nlen != 0) {
        s32 k;
        u8 *q;

        q = AT_PppChapParam.mPeerName;
        for (k = 0; k < nlen; k++) {
            *q++ = CHAP_PULLCHAR(&bp);
        }
        *q = 0;
    }
    AT_PppChapParam.mHashIn[0] = hdr[1];
    AT_strcpy(AT_PppChapParam.mHashIn + 1, pdv->mSecret);
    slen = AT_strlen(pdv->mSecret);
    len = AT_strlen(pdv->mName);
    off = slen + 1;
    AT_memcpy(AT_PppChapParam.mHashIn + off, value, vlen);
    AT_memset(AT_PppChapParam.mResponse, 0, AT_PppChapParam.mResponseSize);
    AT_PppChapParam.mResponse[0] = 0x10;
    MD5Init(&ctx);
    MD5Update(&ctx, AT_PppChapParam.mHashIn, off + vlen);
    MD5Final(AT_PppChapParam.mResponse + 1, &ctx);
    AT_memcpy(AT_PppChapParam.mResponse + 0x11, pdv->mName, len);
    pdv->mId = hdr[1];
    pdv->mLen = len + 0x11;
    ChapSendResponse(fsm, pdv, AT_PppChapParam.mResponse);
    if (fsm->mRetry != 0) {
        fsm->mRetry--;
    } else {
        ChapClose(fsm);
    }
}


u8 *chap_makereq(u8 *arg0) {
    s32 sp14;
    u8 *cfg = FIELD(arg0, u8 **, 0x30);
    ChapName name = chap_name;
    s16 i;
    u8 *p;
    struct {
        u8 *mData;
        u16 mLen;
    } *pkt;
    s16 n;

    if (FIELD(cfg, u32 *, 0) == 0 || FIELD(cfg, u32 *, 4) == 0) {
        return NULL;
    }
    pkt = PP_alloc_mbuf_work(0);
    if (pkt == NULL) {
        return NULL;
    }
    p = pkt->mData;
    AT_GetCounter(&sp14);
    chap_value_len = (sp14 & 0x1F) + 0x10;
    *p++ = chap_value_len;
    AT_GetCounter(&sp14);
    for (i = 0; i < chap_value_len; i++) {
        *p++ = sp14;
    }
    AT_strcpy(p, name.mText);
    pkt->mLen += chap_value_len + (u16)AT_strlen(name.mText) + 1;
    n = pkt->mLen;
    if (n > AT_PppChapParam.mOurValueSize) {
        n = AT_PppChapParam.mOurValueSize;
    }
    AT_memcpy(AT_PppChapParam.mOurValue, (const void*)pkt->mData, (u32)n);
    return (u8*)pkt;
}

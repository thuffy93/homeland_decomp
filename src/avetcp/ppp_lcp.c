/* AVE-TCP: ppp_lcp, LCP's state machine and its options (RFC 1661; see
 * docs/libraries/avetcp.md). */
#include "avetcp/avetcp.h"
#include "ppp_api.h"
#include "ppp_lcp.h"
#include "ppp_task.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u8 lcp_reject[];
extern u8 lcp_nak[];
extern u8 lcp_ack[];
extern u8 lcp_request[];
extern u8 lcp_makereq[];

s32 AT_GetCurrentMiliSec();
s32 AT_SignalSemaphore();
s32 AT_WaitSemaphore();
s32 AT_WaitTaskWithMiliSec();
s32 ppp_is_abort();
s32 PP_chap_remote();
s32 PP_chap_local();
s32 PP_chap_down();
s32 PP_doppp_active();
s32 PP_fsm_init();
s32 PP_fsm_close();
s32 PP_fsm_down();
s32 PP_fsm_start();
void PP_fsm_reset(u8 *fsm);
s32 PP_fsm_send();
s16 PP_ntohopt();
s32 dolcp_auth(u8 *arg0, s16 arg1);
s16 PP_pullup();
u16 PP_len_p();
u32 PP_alloc_mbuf_work();
u16 PP_get16();
s32 PP_get32();
void * PP_put16();
u8 * PP_put32();
s32 PP_pap_remote();
s32 PP_pap_local();
s32 PP_pap_down();
s32 PP_timerproc();
s32 ppp_iostatus();

s32 ipcp_reject(u8 *arg0, u8 *arg1, s32 arg2);
s32 ipcp_nak(u8 *arg0, u8 *arg1, s32 arg2);
s32 ipcp_ack(u8 *arg0, u8 *arg1, u32 arg2);
/* The option-negotiation state ipcp_request works on (only the fields used). */
typedef struct PppOptCtx {
    u8 unk0[0x4C];
    u8 m4C[0x74 - 0x4C];
    s16 mMask; /* 0x74: the option kinds seen */
} PppOptCtx;

/* IPCP option parsing (ipcp_check): the negotiated addresses ... */
typedef struct IpcpCtx {
    u8 unk0[0x8];
    s32 m8;   /* 0x08 */
    s32 mC;   /* 0x0C */
    u8 unk10[0x8];
    s32 m18;  /* 0x18 */
    s32 m1C;  /* 0x1C */
    s32 m20;  /* 0x20 */
    s32 m24;  /* 0x24 */
    u8 unk28[0x4];
    s32 m2C;  /* 0x2C */
    s32 m30;  /* 0x30 */
    u8 unk34[0x20];
    s32 m54;  /* 0x54 */
    s32 m58;  /* 0x58 */
    u8 unk5C[0x8];
    s32 m64;  /* 0x64 */
    s32 m68;  /* 0x68 */
    s32 m6C;  /* 0x6C */
    s32 m70;  /* 0x70 */
    u8 unk74[0x4];
    s32 m78;  /* 0x78 */
    s32 m7C;  /* 0x7C */
    u8 unk80[0x8];
    s32 m88;  /* 0x88 */
    s32 m8C;  /* 0x8C */
} IpcpCtx;

typedef struct IpcpOpts {
    s16 mMask;     /* 0x00: the options allowed */
    u8 unk2[2];
    s16 m4;        /* 0x04 */
    u8 unk6[0xA];
    s16 m10;       /* 0x10: the default compression */
    s16 m12;
    u8 m14;
    u8 unk15[0x13];
    s16 m28;       /* 0x28 */
    u8 unk2A[2];
    s32 mAddr;     /* 0x2C */
    s32 mAddr2;    /* 0x30 */
    s16 mProto;    /* 0x34: the compression protocol (0x2D: VJ) */
    s16 mSlots;    /* 0x36 */
    u8 mCompSlot;  /* 0x38 */
    u8 unk39[3];
    s32 mDns1;     /* 0x3C */
    s32 mDns2;     /* 0x40 */
} IpcpOpts;

#define READ32(rd) ((s16) PP_pullup((rd), PP_tpp_buf, 4) != 4 ? 0 : PP_get32(PP_tpp_buf))
#define READ16(rd) ((s16) PP_pullup((rd), PP_tpp_buf, 2) != 2 ? -1 : (u16) PP_get16(PP_tpp_buf))
#define READ8(rd) ((s16) PP_pullup((rd), &PP_tpp_c, 1) != 1 ? -1 : (s16) PP_tpp_c)

s16 ipcp_request(u8 *arg0, u8 *arg1, s32 arg2);
s32 ipcp_check(s32 arg0, IpcpCtx *ctx, IpcpOpts *o, u8 *arg3, s16 arg4);
u32 ipcp_makereq(u8 *arg0);
void ipcp_makeoptions(u8 *arg0, s32 arg1, s16 arg2);
void ipcp_option(u8 **arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);
s32 PP_lcp_monitor(struct PppFsmHead *fsm);
void PP_lcp_init(u8 *arg0);
struct LcpOpenCfg;
s32 PP_dolcp_open(u8 *fsm, struct LcpOpenCfg *cfg);
void lcp_free(void);
void lcp_opening(u8 *arg0);
void ppp_ready(u8 *arg0);
void lcp_closing(u8 *arg0);
void lcp_stopping(void);
void lcp_starting(u8 *arg0);
void lcp_reset(u8 *arg0);

static const u32 lcp_default[6] = {0x5DC, 0xFFFFFFFF, 0, 0, 0, 0};

static inline u32 OptKind(u32 k) {
    s32 ok;
    if (k < 8U) {
        return k;
    }
    ok = 0;
    if (k >= 0x80U && k < 0x90U) {
        ok = 1;
    }
    if (ok != 0) {
        return k - 0x78;
    }
    return 0;
}

static inline s32 OptCode(s32 k) {
    if (k < 8) {
        return k;
    }
    if (k < 0x20) {
        return k + 0x78;
    }
    return 0;
}

static inline void OptAddAll(u32 *buf, s32 maskp, s16 mask) {
    s16 i;
    s32 m;
    u8 *len;

    if (*buf == 0) {
        *buf = PP_alloc_mbuf_work(0);
        if (*buf == 0) {
            return;
        }
    }
    len = lcp_option_length + 1;
    m = mask;
    for (i = 1; i < 0x20; i++, len++) {
        if (m & (1 << i)) {
            ipcp_option((u8 **)buf, (u8 *)maskp, OptCode(i), *len, 0);
        }
    }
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
s32 PP_lcp_monitor(PppFsmHead *fsm) {
    u8 *peer = fsm->mPeer;

    fsm->mFailed = 0;
    while (fsm->mState != 5) {
        if (ppp_is_abort() != 0 || fsm->mFailed != 0 || *peer == 4) {
            PP_fsm_close((u8 *)fsm);
            fsm->mFailed = 0;
            return -1;
        }
        AT_SignalSemaphore(AT_PppTaskParam.mLock);
        AT_WaitTaskWithMiliSec(0x64);
        PP_timerproc();
        AT_WaitSemaphore(AT_PppTaskParam.mLock);
    }
    fsm->mFailed = 0;
    return 0;
}


// LCP's FSM definition (lcp_constants): name, protocol, timers, callbacks.
typedef struct LcpTmpl {
    u32 w[6];
} LcpTmpl;

typedef struct LcpOptSet {
    s16 mCount;
    LcpTmpl mWant;
    LcpTmpl mAllow;
} LcpOptSet;

typedef struct LcpFsmDef {
    void *mName;
    u16 mProto;
    s16 mMaxCode;
    s8 m8;
    s8 m9;
    s8 mA;
    s8 mB;
    s32 mTimeout;
    void *mFuncs[11];
} LcpFsmDef;

/* LCP's option sets: ours, the peer's. */
typedef struct LcpInitData {
    LcpOptSet mOpts[2];
    s32 unk68;
} LcpInitData;

static LcpFsmDef lcp_constants;
static LcpInitData lcp_init_data;


void PP_lcp_init(u8 *arg0) {
    u8 *gb = (u8 *)lcp_default;
    LcpFsmDef *d = &lcp_constants;
    u8 *fsm = arg0 + 4;
    LcpInitData *init = &lcp_init_data;
    LcpOptSet *o;

    d->mName = (void *)"Lcp";
    d->mProto = 0xC021;
    d->mMaxCode = 0xFFE;
    d->m8 = 0;
    d->m9 = 0x14;
    d->mA = 0xA;
    d->mB = 3;
    d->mTimeout = 0x3E8;
    d->mFuncs[0] = (void *)lcp_free;
    d->mFuncs[1] = (void *)lcp_reset;
    d->mFuncs[2] = (void *)lcp_starting;
    d->mFuncs[3] = (void *)lcp_opening;
    d->mFuncs[4] = (void *)lcp_closing;
    d->mFuncs[5] = (void *)lcp_stopping;
    d->mFuncs[6] = (void *)lcp_makereq;
    d->mFuncs[7] = (void *)lcp_request;
    d->mFuncs[8] = (void *)lcp_ack;
    d->mFuncs[9] = (void *)lcp_nak;
    d->mFuncs[10] = (void *)lcp_reject;
    FIELD(arg0, u8 **, 0x10) = arg0;
    FIELD(fsm, void **, 0x2C) = d;
    o = (LcpOptSet *)init;
    FIELD(fsm, void **, 0x30) = o;
    o->mWant = *(LcpTmpl *)gb;
    o->mCount = 0x1AE;
    o[1].mWant = *(LcpTmpl *)gb;
    o[1].mAllow = *(LcpTmpl *)gb;
    o[1].mCount = 0x1AE;
    PP_fsm_init(fsm);
}



/* One side's LCP option values (KA9Q's lcp_value_s shape). */
typedef struct LcpValue {
    /* 0x00 */ s16 mNeg;   /* options to negotiate: 2 MRU, 4 ACCM, 8 auth, 0x20 magic */
    /* 0x02 */ u16 mMru;
    /* 0x04 */ u32 mAccm;
    /* 0x08 */ u16 mAuth;  /* the protocol */
    /* 0x0A */ u8 unkA[2];
    /* 0x0C */ u32 mMagic;
    /* 0x10 */ u8 unk10[8];
} LcpValue;

/* One side of LCP's options (0x34 bytes): what it will negotiate, what
 * it wants and what was agreed. */
typedef struct LcpSide {
    /* 0x00 */ s16 mWill;  /* also 0x80 PFC, 0x100 ACFC */
    /* 0x02 */ u8 unk2[2];
    /* 0x04 */ LcpValue mWant;
    /* 0x1C */ LcpValue mWork;
} LcpSide;

/* The options PP_dolcp_open takes. */
typedef struct LcpOpenCfg {
    /* 0x0 */ u32 mAccm;
    /* 0x4 */ s16 mAcfc;  /* 0: compress the address/control fields */
    /* 0x6 */ u16 mAuth;  /* 0x80 set (or 4): only we authenticate */
    /* 0x8 */ u32 mMagic;
    /* 0xC */ u16 mMru;
    /* 0xE */ s16 mPfc;   /* 0: compress the protocol field */
} LcpOpenCfg;

/* A PPP link, as far as LCP touches it. */
typedef struct LcpPpp {
    /* 0x000 */ u8 mPhase;
    /* 0x001 */ u8 unk1;
    /* 0x002 */ u8 mFlags;     /* 0x10, 0x20: authentication still to do */
    /* 0x003 */ u8 unk3[0x69];
    /* 0x06C */ u8 mIpcp[0x9C]; /* IPCP's FSM */
    /* 0x108 */ s32 mSince;    /* when it came up, in seconds */
    /* 0x10C */ u8 *mPeerName;
} LcpPpp;

/* LCP's FSM (as PP_fsm_* see it). */
typedef struct LcpFsm {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ LcpPpp *mPpp;
    /* 0x10 */ u8 unk10[0x20];
    /* 0x30 */ LcpSide *mOpts; /* ours, then the peer's */
} LcpFsm;

/* Per-option setters for one side (KA9Q's dolcp_* commands). They take a byte
 * pointer, as dolcp_auth does: with an LcpSide * or void * the peer's side is
 * reached by folded offsets, which the original doesn't do. */
static inline void LcpSetMru(u8 *p, s16 mru) {
    LcpSide *s = (LcpSide *)p;

    if (mru >= 0x80 && mru <= 0x1000) {
        s->mWant.mNeg |= 2;
        s->mWant.mMru = mru;
    }
}

static inline void LcpSetAccm(u8 *p, u32 accm) {
    LcpSide *s = (LcpSide *)p;

    s->mWant.mAccm = accm;
    if (s->mWant.mAccm != 0xFFFFFFFF) {
        s->mWant.mNeg |= 4;
        s->mWill |= 4;
    } else {
        s->mWant.mNeg &= ~4;
        s->mWill &= ~4;
    }
}

static inline void LcpSetMagic(u8 *p, u32 magic) {
    LcpSide *s = (LcpSide *)p;

    if (magic != 0) {
        s->mWant.mNeg |= 0x20;
    } else {
        s->mWant.mNeg &= ~0x20;
    }
    s->mWant.mMagic = magic;
}

static inline void LcpSetPfc(u8 *p, s16 off) {
    LcpSide *s = (LcpSide *)p;

    if (off == 0) {
        s->mWill |= 0x80;
    } else {
        s->mWill &= ~0x80;
    }
}

static inline void LcpSetAcfc(u8 *p, s16 off) {
    LcpSide *s = (LcpSide *)p;

    if (off == 0) {
        s->mWill |= 0x100;
    } else {
        s->mWill &= ~0x100;
    }
}

/* Opens LCP on arg0's FSM with the options in cfg. */
s32 PP_dolcp_open(u8 *arg0, LcpOpenCfg *cfg) {
    LcpFsm *fsm = (LcpFsm *)arg0;
    LcpSide *local;

    PP_fsm_reset((u8 *)fsm);
    PP_doppp_active((u8 *)fsm);
    fsm->mPpp->mPhase = 1;
    if (fsm->mPpp->mPhase >= 1) {
        local = fsm->mOpts;
        LcpSetMru((u8 *)local, cfg->mMru);
        LcpSetAccm((u8 *)local, cfg->mAccm);
        if ((cfg->mAuth & 0x80) || cfg->mAuth == 4) {
            dolcp_auth((u8 *)(local + 1), cfg->mAuth & 0x7F);
            if (ppp_open_mode & 2) {
                dolcp_auth((u8 *)local, cfg->mAuth & 0x7F);
            }
        } else {
            dolcp_auth((u8 *)(local + 1), cfg->mAuth);
            dolcp_auth((u8 *)local, cfg->mAuth);
        }
        LcpSetMagic((u8 *)local, cfg->mMagic);
        LcpSetPfc((u8 *)local, cfg->mPfc);
        LcpSetAcfc((u8 *)local, cfg->mAcfc);
        LcpSetMagic((u8 *)(local + 1), cfg->mMagic);
        LcpSetPfc((u8 *)(local + 1), cfg->mPfc);
        LcpSetAcfc((u8 *)(local + 1), cfg->mAcfc);
        PP_fsm_start((u8 *)fsm);
    }
    return 0;
}



void lcp_free(void) {

}



/* No authentication is left to do: note the time and start IPCP. */
static inline void LcpUp(LcpPpp *ppp) {
    u32 now;

    if (!(ppp->mFlags & 0x30)) {
        ppp->mPhase = 3;
        AT_GetCurrentMiliSec(&now);
        ppp->mSince = (s16)(now / 1000);
        PP_fsm_start(ppp->mIpcp);
    }
}

/* LCP is open: start the authentication agreed on, each way (0xC023 PAP,
 * 0xC223 CHAP), or go straight on. */
void lcp_opening(u8 *arg0) {
    LcpFsm *fsm = (LcpFsm *)arg0;
    LcpSide *opts = fsm->mOpts;

    fsm->mPpp->mPhase = 2;
    fsm->mPpp->mFlags &= ~0x30;
    fsm->mPpp->mPeerName = NULL;
    if (opts[0].mWork.mNeg & 8) {
        switch (opts[0].mWork.mAuth) {
        case 0xC023:
            PP_pap_local(fsm->mPpp);
            break;
        case 0xC223:
            PP_chap_local(fsm->mPpp);
            PP_chap_remote(fsm->mPpp);
            break;
        }
    }
    if (opts[1].mWork.mNeg & 8) {
        switch (opts[1].mWork.mAuth) {
        case 0xC023:
            PP_pap_remote(fsm->mPpp);
            break;
        case 0xC223:
            PP_chap_remote(fsm->mPpp);
            PP_chap_local(fsm->mPpp);
            break;
        }
    }
    LcpUp(fsm->mPpp);
}



void ppp_ready(u8 *arg0) {
    LcpUp((LcpPpp *)arg0);
}



void lcp_closing(u8 *arg0) {
    s8 *temp_r31;

    temp_r31 = FIELD(arg0, s8 **, 0xC);
    *temp_r31 = 4;
    PP_fsm_down(temp_r31 + 0x6C);
    PP_fsm_down(temp_r31 + 0xD4);
    PP_pap_down(temp_r31 + 0x38);
    PP_chap_down(temp_r31 + 0xA0);
}



void lcp_stopping(void) {
    ppp_iostatus(0x81);
}



void lcp_starting(u8 *arg0) {
    *FIELD(arg0, s8 **, 0xC) = 1;
}


/* the negotiated options, copied whole into the acknowledged set */
typedef struct LcpOptBlock {
    s32 m[6];
} LcpOptBlock;


void lcp_reset(u8 *arg0) {
    s32 spC;
    u8 *temp_r31;

    temp_r31 = FIELD(arg0, u8 **, 0x30);
    if (FIELD(temp_r31, s16 *, 4) & 0x20) {
        AT_GetCurrentMiliSec(&spC);
        FIELD(temp_r31, s32 *, 0x10) += spC;
    }
    *(LcpOptBlock *) (temp_r31 + 0x1C) = *(LcpOptBlock *) (temp_r31 + 4);
    FIELD(temp_r31, s16 *, 0) |= FIELD(temp_r31, s16 *, 4);
    FIELD(temp_r31, s16 *, 0x50) = 0;
    FIELD(temp_r31, s16 *, 0x34) |= FIELD(temp_r31, s16 *, 0x38);
}

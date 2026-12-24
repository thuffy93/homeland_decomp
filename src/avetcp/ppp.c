/* AVE-TCP: ppp, the PPP frame layer: receiving, protocol dispatch and
 * sending (see docs/avetcp.md). */
#include "avetcp/avetcp.h"
#include "ppp_api.h"
#include "ppp_crc.h"
#include "ppp_dl.h"
#include "ppp_mbuf.h"
#include "ppp_task.h"

/* some fields are still reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

/* A PPP frame (head_bp while receiving) and the buffer pool. */
typedef struct PppRxFrame {
    u8 *mData;
    u16 mLen;
} PppRxFrame;
typedef struct PppRxPool {
    s32 mHdrSize;
    u8 pad4[0xC];
    PppRxFrame *mTx; /* 0x10: the frame being sent */
    u8 pad14[4];
    u32 mMem; /* 0x18 */
} PppRxPool;

u16 PP_ComLineSence();
s32 PP_ComRead();
s32 PP_ComWrite();
s32 AT_GetCurrentMiliSec();
s32 AT_SignalSemaphore();
s32 AT_WaitSemaphore();
s32 AT_memset();
s32 PP_ipv6cp_init();
s32 PP_chap_init();
s32 PP_chap_proc();
s32 PP_fsm_down();
s32 PP_fsm_start();
s32 PP_fsm_proc();
s32 PP_fsm_send();
s32 PP_ipcp_init();
s32 PP_lcp_init();
s32 lcp_opening();
PppRxFrame *PP_pushdown(PppRxFrame *bp, s16 len);
s16 PP_pullup(PppRxFrame **bpp, u8 *buf, u16 len);
s32 PP_trim_mbuf();
s32 PP_len_p();
s32 PP_get16(u8 *p);
u8 *PP_put16(u8 *p, u16 v);
s32 PP_pap_init();
s32 PP_pap_proc();
s16 PP_slhc_remember();
s16 PP_slhc_uncompress();
s16 PP_slhc_compress();
void dl_receiver(void *pkt, s16 len, s16 id, s16 k, u16 proto);
s16 WaitStringConnect();

s32 AT_PPP_Recv(void);
void AT_PPP_Proc(PppRxFrame *bp);
s32 AT_PPP_DlRecv(u8 *data, u16 len, s16 proto);
s32 pp_init(void);
s32 ppp_iostatus(s16 arg0);
s16 ppp_send(PppRxFrame *bp, s16 type);
s16 ppp_output(s32 iface, s32 dest, u16 proto, PppRxFrame *bp);
s16 ppp_raw(PppRxFrame *frame);

static u8 recvBuf[0x200];
static u8 PP_tpp_buf[4];
static u8 PP_tpp_c;
static u8 * head_bp;
static u8 * recvRp;
static u8 * recvWp;
static s32 mode_165;
static u16 calc_fcs_166;

/* Polls for received PPP data: over PPPoE whole frames, else HDLC-framed
 * bytes (0x7E flags, 0x7D escapes, CRC-16 FCS) from the serial port.
 * Returns 1 when it has passed a frame up. */
s32 AT_PPP_Recv(void) {
    u16 n;
    PppRxPool *pool;
    u16 proto;
    u8 c;
    u32 m;
    u16 *lp;

    if ((s16)PPP_ConnectionStatus == 0xA) {
        if (WaitStringConnect(0x7FFF) == 0) {
            PPP_ConnectionStatus = 1;
        }
        return 0;
    }
    if ((s16)PPP_pppoeFlag != 0) {
        pool = (PppRxPool *)AT_PppMbufParam;
        do {
            m = pool->mMem;
            head_bp = (u8 *)m;
            ((PppRxFrame *)head_bp)->mData = (u8 *)(m + ((pool->mHdrSize + 0x83) & ~3));
            ((PppRxFrame *)head_bp)->mLen = 0;
            if (PP_ComRead(0x5D6, ((PppRxFrame *)head_bp)->mData, &((PppRxFrame *)head_bp)->mLen, m) != 0 ||
                ((PppRxFrame *)head_bp)->mLen < 1) {
                break;
            }
            AT_GetCurrentMiliSec(&ppp_interval_time);
            proto = ((PppRxFrame *)head_bp)->mData[0];
            if (!(proto & 1)) {
                proto = proto << 8 | ((PppRxFrame *)head_bp)->mData[1];
            }
            AT_PPP_Proc((PppRxFrame *)head_bp);
        } while (proto == 0x21 || proto == 0x2D || proto == 0x2F);
        if ((s16)PPP_ConnectionStatus == 4 && PP_ComLineSence() == 0) {
            PPP_ConnectionStatus = 5;
        }
        return 0;
    }
    if (recvRp == NULL) {
        recvRp = recvBuf;
        head_bp = NULL;
        calc_fcs_166 = 0xFFFF;
        mode_165 = 0;
        recvWp = recvBuf;
    }
    pool = (PppRxPool *)AT_PppMbufParam;
    for (;;) {
        if (recvRp == recvWp) {
            if (PP_ComRead(0x200, recvBuf, &n) != 0 || n < 1) {
                break;
            }
            recvRp = recvBuf;
            recvWp = recvBuf + n;
        }
        c = *recvRp++;
        if (c == 0x7E) {
            if (head_bp != NULL && ((PppRxFrame *)head_bp)->mLen < 0x800 && calc_fcs_166 == 0xF0B8) {
                PP_trim_mbuf(&head_bp, PP_len_p(head_bp) - 2);
                AT_GetCurrentMiliSec(&ppp_interval_time);
                AT_PPP_Proc((PppRxFrame *)head_bp);
                head_bp = NULL;
                return 1;
            }
            head_bp = NULL;
        } else if (c == 0x7D) {
            mode_165 |= 1;
        } else {
            if (head_bp == NULL) {
                m = pool->mMem;
                head_bp = (u8 *)m;
                ((PppRxFrame *)head_bp)->mData = (u8 *)(m + ((pool->mHdrSize + 0x83) & ~3));
                ((PppRxFrame *)head_bp)->mLen = 0;
                mode_165 = 0;
                calc_fcs_166 = 0xFFFF;
            }
            if (mode_165 & 1) {
                mode_165 &= ~1;
                c ^= 0x20;
            }
            lp = &((PppRxFrame *)head_bp)->mLen;
            if (*lp < 0x800) {
                ((PppRxFrame *)head_bp)->mData[(*lp)++] = c;
                calc_fcs_166 = (calc_fcs_166 >> 8) ^ PP_fcstab[(calc_fcs_166 ^ c) & 0xFF];
            }
        }
    }
    if ((u16)(PPP_ConnectionStatus - 3) <= 1 && PP_ComLineSence() == 0) {
        if (PPPConnectNotifyCall != NULL && (s16)PPP_ConnectionStatus == 4) {
            AT_SignalSemaphore(AT_PppTaskParam.mLock);
            PPPConnectNotifyCall(-1, 0);
            AT_WaitSemaphore(AT_PppTaskParam.mLock);
        }
        PPP_ConnectionStatus = 5;
    }
    return 0;
}



/* The PPP link state (PP_ppp_str): the phase, then the control protocols'
 * state machines and the receive counters. */
typedef struct PppIpcpPdv {
    u8 pad0[0x28];
    s16 mFlags; /* 0x28: bit 2 = VJ compression agreed */
    u8 pad2A[0x74 - 0x2A];
    s16 mFlags74; /* 0x74: bit 2 likewise, read when ppp_open_mode bit 1 is clear */
    u8 pad76[0x84 - 0x76];
    u8 mSlot;   /* 0x84: VJ slot-id compression */
    u8 pad85[0x98 - 0x85];
    s32 mSlhc; /* 0x98 */
} PppIpcpPdv;
typedef struct PppStr {
    u8 mPhase;
    u8 pad1[3];
    u8 mLcp[0x34];   /* 0x04 */
    u8 mPap[0x34];   /* 0x38 */
    u8 mIpcp[0x30];  /* 0x6C: the state byte first */
    PppIpcpPdv *mIpcpPdv; /* 0x9C */
    u8 mChap[0x34];  /* 0xA0 */
    u8 mIpv6cp[0x34]; /* 0xD4 */
    u8 pad108[0x122 - 0x108];
    s16 mOutErr;     /* 0x122: frames not sent */
    s16 mOutNoMem;   /* 0x124: no buffer for the header */
    u8 pad126[0x130 - 0x126];
    s16 mLcpIn;      /* 0x130 */
    s16 mPapIn;      /* 0x132 */
    s16 mIpcpIn;     /* 0x134 */
    s16 mChapIn;     /* 0x136 */
    s16 mIpv6cpIn;   /* 0x138 */
    s16 mUnknown;    /* 0x13A */
    u8 pad13C[4];
    s16 mDiscarded;  /* 0x140 */
    s16 mNoMem;      /* 0x142 */
} PppStr;
#define PPP ((PppStr *)PP_ppp_str)

/* Strips a 16-bit field off the front of the frame. */
static inline s32 PppPull16(PppRxFrame **bpp) {
    s32 v;

    if (PP_pullup(bpp, PP_tpp_buf, 2) != 2) {
        return -1;
    }
    v = PP_get16(PP_tpp_buf);
    return v;
}

/* The next byte of a frame, or -1 (as LCP_GET8 in ppp_lcp_2.c). */
#define PPP_GET8(bpp) (PP_pullup((bpp), &PP_tpp_c, 1) != 1 ? -1 : (s16)PP_tpp_c)

/* The same, straight from the first mbuf when it has more. */
#define PPP_PULLCHAR(bpp)                                                    \
    ((bpp) != NULL && *(bpp) != NULL && (*(bpp))->mLen > 1                   \
         ? ((*(bpp))->mLen--, *(*(bpp))->mData++)                            \
         : PPP_GET8(bpp))

/* The header of a PPP frame, in host order (names are descriptive). */
typedef struct PppHdr {
    u8 mAddr;
    u8 mCtl;
    u16 mProto;
} PppHdr;

/* Puts the header in front of the frame. */
static inline PppRxFrame *PppPutHdr(PppHdr *h, PppRxFrame *bp) {
    u8 *cp;

    bp = PP_pushdown(bp, 4);
    cp = bp->mData;
    *cp++ = h->mAddr;
    *cp++ = h->mCtl;
    PP_put16(cp, h->mProto);
    return bp;
}

/* Reads a received frame's protocol, past the address and control bytes if
 * they are there (never over PPPoE); an odd first byte is all of it. */
static inline u16 PppGetProto(PppRxFrame **bpp) {
    u16 proto;

    if (PPP_pppoeFlag == 0 && (*bpp)->mData[0] == 0xFF && (*bpp)->mData[1] == 3) {
        PppPull16(bpp);
    }
    proto = PPP_PULLCHAR(bpp);
    if (!(proto & 1)) {
        proto = (proto << 8) | PPP_PULLCHAR(bpp);
    }
    return proto;
}

/* Hands a received frame to its protocol: IP goes up, the control protocols
 * to their state machines, and the rest back in an LCP Protocol-Reject. */
void AT_PPP_Proc(PppRxFrame *bp) {
    PppStr *ppp;
    PppHdr h;
    PppRxFrame *rbp;

    if (bp == NULL) {
        return;
    }
    ppp = PPP;
    h.mProto = PppGetProto(&bp);
    h.mAddr = 0xFF;
    h.mCtl = 3;
    switch (h.mProto) {
    case 0x21:
        if (ppp->mIpcp[0] != 5) {
            ppp->mDiscarded++;
            break;
        }
        AT_PPP_DlRecv(bp->mData, bp->mLen, 0x800);
        break;
    case 0x57:
        if (ppp->mIpv6cp[0] != 5) {
            ppp->mDiscarded++;
            break;
        }
        AT_PPP_DlRecv(bp->mData, bp->mLen, 0x86DD);
        break;
    case 0x2D:
        if (ppp->mIpcp[0] != 5) {
            ppp->mDiscarded++;
            break;
        }
        if (!(ppp->mIpcpPdv->mFlags & 4)) {
            ppp->mDiscarded++;
            break;
        }
        if (PP_slhc_uncompress(ppp->mIpcpPdv->mSlhc, &bp) <= 0) {
            ppp->mDiscarded++;
            break;
        }
        AT_PPP_DlRecv(bp->mData, bp->mLen, 0x800);
        break;
    case 0x2F:
        if (ppp->mIpcp[0] != 5) {
            ppp->mDiscarded++;
            break;
        }
        if (!(ppp->mIpcpPdv->mFlags & 4)) {
            ppp->mDiscarded++;
            break;
        }
        if (PP_slhc_remember(ppp->mIpcpPdv->mSlhc, &bp) <= 0) {
            ppp->mDiscarded++;
            break;
        }
        AT_PPP_DlRecv(bp->mData, bp->mLen, 0x800);
        break;
    case 0xC021:
        ppp->mLcpIn++;
        PP_fsm_proc(ppp->mLcp, bp);
        break;
    case 0xC023:
        if (ppp->mPhase != 2 && ppp->mPhase != 3) {
            ppp->mDiscarded++;
            if (ppp->mPhase == 0) {
                lcp_opening(ppp->mLcp);
            }
            break;
        }
        ppp->mPapIn++;
        PP_pap_proc(ppp->mPap, bp);
        break;
    case 0xC223:
        if (ppp->mPhase != 2 && ppp->mPhase != 3) {
            ppp->mDiscarded++;
            if (ppp->mPhase == 0) {
                lcp_opening(ppp->mLcp);
            }
            break;
        }
        ppp->mChapIn++;
        PP_chap_proc(ppp->mChap, bp);
        break;
    case 0x8021:
        if (ppp->mPhase != 3) {
            ppp->mDiscarded++;
            break;
        }
        ppp->mIpcpIn++;
        PP_fsm_proc(ppp->mIpcp, bp);
        break;
    case 0x8057:
        if (ppp->mPhase != 3) {
            ppp->mDiscarded++;
            break;
        }
        if (PPP_iptype != 6 && PPP_iptype != 0) {
            ppp->mUnknown++;
            rbp = PppPutHdr(&h, bp);
            if (rbp == NULL) {
                ppp->mNoMem++;
                break;
            }
            PppPull16(&rbp);
            PP_fsm_send(ppp->mLcp, 8, 0, rbp);
            break;
        }
        ppp->mIpv6cpIn++;
        PP_fsm_proc(ppp->mIpv6cp, bp);
        break;
    default:
        ppp->mUnknown++;
        rbp = PppPutHdr(&h, bp);
        if (rbp == NULL) {
            ppp->mNoMem++;
            break;
        }
        PppPull16(&rbp);
        PP_fsm_send(ppp->mLcp, 8, 0, rbp);
        break;
    }
}


/* The PPP session's receive side (AT_PppDlParam): the session id, the two
 * protocols bound to it, and its receive buffers with their busy flags. */
typedef struct PppRxBind {
    s16 mUsed;
    u16 mProto;
} PppRxBind;

typedef struct PppRxSide {
    s16 mId;
    PppRxBind mBinds[2];   /* 0x02 */
    u8 unkA[2];
    s16 *mBusy;            /* 0x0C */
    u8 *mBufs;             /* 0x10 */
    s16 mBufSize;          /* 0x14 */
    s16 mBufCount;         /* 0x16 */
} PppRxSide;

#define PPP_RX (*(PppRxSide *)AT_PppDlParam)


/* Passes a received frame up to the protocol bound for it: copies it
 * into a free receive buffer (cut to the buffer's size).
 * NONMATCHING: only the clamp's registers differ. The original sign-extends
 * len into r0, does the else arm as mr r0,r3 and then mr r29,r0; ours writes
 * r29 in each arm. Tried without success: ternaries and min inlines with
 * every mix of s16, u16, s32 and u32, a named s16 or s32 length, clamping
 * len itself, and the inline doing the copy. An s32 n with an s32 length for
 * dl_receiver leaves one difference, addi for extsh on AT_memcpy's size;
 * casting that to s16 moves the registers of the whole function. */
s32 AT_PPP_DlRecv(u8 *data, u16 len, s16 proto) {
    u8 *buf;
    s16 i;
    s16 k;
    s16 n;
    s16 *size;
    s16 step;
    s16 *busy;

    for (i = 0; i < 2; i++) {
        if (PPP_RX.mBinds[i].mUsed != 0 && PPP_RX.mBinds[i].mProto == (u16)proto) {
            k = i;
            break;
        }
    }
    if (i >= 2) {
        return 0;
    }
    busy = PPP_RX.mBusy;
    buf = PPP_RX.mBufs;
    size = &PPP_RX.mBufSize;
    step = PPP_RX.mBufSize;
    for (i = 0; i < PPP_RX.mBufCount; buf += step, i++, busy++) {
        if (*busy == 0) {
            *busy = 1;
            if ((s16)len < *size) {
                n = len;
            } else {
                n = *size;
            }
            AT_memcpy(buf, data, n);
            dl_receiver(buf, n, PPP_RX.mId, k, PPP_RX.mBinds[k].mProto);
            return 0;
        }
    }
    return 0;
}



/* The line is up: starts LCP. */
static inline void PppUp(void) {
    PppStr *ppp = PPP;

    if (ppp->mPhase == 0) {
        ppp->mPhase = 1;
    }
    PP_fsm_start(ppp->mLcp);
}

/* Clears the link state and sets up the control protocols. */
s32 pp_init(void) {
    PppStr *ppp;
    s32 unused0; /* sizes the original frame */

    recvRp = 0;
    ppp = PPP;
    AT_memset(PPP, 0, 0x144);
    PPP->mPhase = 0;
    PP_lcp_init(ppp);
    PP_pap_init(ppp);
    PP_chap_init(ppp);
    PP_ipcp_init(ppp);
    PP_ipv6cp_init(ppp);
    PppUp();
    return 0;
}



/* The PPP line's up (0x82) and down (0x81) events. */
s32 ppp_iostatus(s16 ev) {
    u8 *g = PP_ppp_str;

    switch (ev) {
    case 0x82:
        if (g[0] == 0) {
            g[0] = 1;
        }
        PP_fsm_start(g + 4);
        return 0;
    case 0x81:
        PP_fsm_down(g + 4);
        g[0] = 0;
        return 0;
    default:
        return -1;
    }
}



/* Sends bp with the PPP header for proto, if the link is up. */
static inline s16 PppSendProto(PppRxFrame *bp, u16 proto) {
    PppHdr h;

    if (PPP->mPhase == 0) {
        PPP->mOutErr++;
        return -1;
    }
    h.mAddr = 0xFF;
    h.mCtl = 3;
    h.mProto = proto;
    bp = PppPutHdr(&h, bp);
    if (bp == NULL) {
        PPP->mOutNoMem++;
        return -1;
    }
    return ppp_raw(bp);
}

/* Sends the datagram bp of ethernet type type (0x800 IPv4, 0x86DD IPv6)
 * over PPP, VJ-compressing TCP/IP when IPCP agreed to it. The second IPv6
 * test is never true: type is sign-extended there and 0x86DD is not. */
s16 ppp_send(PppRxFrame *bp, s16 type) {
    u16 proto = 0x21;
    PppRxFrame *m = bp;
    PppIpcpPdv *pdv;
    PppStr *ppp;
    s32 unused0[2]; /* sizes the original frame */

    if (type == (s16)0x86DD) {
        if (PPP->mIpv6cp[0] != 5) {
            PPP->mOutErr++;
            return -1;
        }
        return PppSendProto(bp, 0x57);
    }
    ppp = PPP;
    if (ppp->mIpcp[0] != 5) {
        ppp->mOutErr++;
        return -1;
    }
    if (type == 0x86DD) {
        return PppSendProto(bp, 0x57);
    }
    pdv = ppp->mIpcpPdv;
    if (ppp_open_mode & 2) {
        if (pdv->mFlags & 4) {
            switch (PP_slhc_compress(pdv->mSlhc, &m, pdv->mSlot)) {
            case 0x40:
                proto = 0x21;
                break;
            case 0x80:
                proto = 0x2D;
                break;
            case 0x70:
                proto = 0x2F;
                break;
            default:
                ppp->mOutErr++;
                return -1;
            }
        }
    } else if (pdv->mFlags74 & 4) {
        switch (PP_slhc_compress(pdv->mSlhc, &m, pdv->mSlot)) {
        case 0x40:
            proto = 0x21;
            break;
        case 0x80:
            proto = 0x2D;
            break;
        case 0x70:
            proto = 0x2F;
            break;
        default:
            ppp->mOutErr++;
            return -1;
        }
    }
    return PppSendProto(m, proto);
}



/* Sends bp with the PPP header for proto. iface and dest are unused. */
s16 ppp_output(s32 iface, s32 dest, u16 proto, PppRxFrame *bp) {
    PppHdr h;
    PppRxFrame *out;

    if (PPP->mPhase == 0) {
        PPP->mOutErr++;
        return -1;
    }
    h.mAddr = 0xFF;
    h.mCtl = 3;
    h.mProto = proto;
    out = PppPutHdr(&h, bp);
    if (out == NULL) {
        PPP->mOutNoMem++;
        return -1;
    }
    return ppp_raw(out);
}


/* Puts byte b at p, escaped if the async map (or HDLC) asks for it. */
#define PPP_PUT(p, b, accm)                                                \
    if (((b) < 0x20 && ((accm) & (1 << (b)))) || (b) == 0x7D || (b) == 0x7E) { \
        (p)[0] = 0x7D;                                                     \
        (p)[1] = (b) ^ 0x20;                                               \
        (p) += 2;                                                          \
    } else {                                                               \
        *(p)++ = (b);                                                      \
    }


/* Whether the frame keeps a field: LCP's always do, the others unless the
 * peer agreed to its compression. */
static inline s32 PppKeeps(u8 *lcp, s32 isLcp, s32 bit) {
    s32 keep = 1;

    if (!isLcp && (FIELD(lcp, s16 *, 0x50) & bit)) {
        keep = 0;
    }
    return keep;
}

/* Whether the frame keeps both bytes of its protocol. */
static inline s32 PppKeepsProto(u8 *lcp, s32 isLcp, u16 proto) {
    s32 full = 1;

    if (!PppKeeps(lcp, isLcp, 0x80) && proto < 0xFF) {
        full = 0;
    }
    return full;
}


/* Sends a PPP frame: over PPPoE as it is, else HDLC-framed (with the
 * negotiated address/control and protocol field compression, the async
 * control character map and the FCS) to the serial port. */
s16 ppp_raw(PppRxFrame *frame) {
    PppRxFrame *out;
    u8 *cfg;
    u8 a1;
    u8 a0;
    u8 *lcp;
    u16 fcs;
    s32 accm;
    u32 proto;
    s32 isLcp;
    s32 full;
    s32 acfc;
    s32 n;
    u8 *d;
    PppRxPool *pool;
    u8 *p;
    s32 hdr;
    s32 c;

    fcs = 0xFFFF;
    accm = -1;
    hdr = 4;
    cfg = PP_ppp_str;
    lcp = FIELD(cfg, u8 **, 0x34);
    FIELD(cfg, s32 *, 0x110) += (u16)PP_len_p(frame) + 2;
    if (frame == NULL || frame->mLen < 4) {
        FIELD(cfg, s16 *, 0x122) += 1;
        return -1;
    }
    d = frame->mData;
    a0 = d[0];
    a1 = d[1];
    proto = PP_get16(d + 2);
    isLcp = (u16)proto == 0xC021;
    if ((u16)proto != 0xC021 && (FIELD(lcp, s16 *, 0x50) & 4)) {
        accm = FIELD(lcp, s32 *, 0x54);
    }
    full = PppKeepsProto(lcp, isLcp, proto);
    if (!full) {
        hdr = 3;
    }
    if (PPP_pppoeFlag != 0) {
        acfc = 0;
    } else {
        acfc = PppKeeps(lcp, isLcp, 0x100);
    }
    if (!acfc) {
        hdr -= 2;
    }
    n = 4 - hdr;
    frame->mLen -= n;
    frame->mData += n;
    d = frame->mData;
    if (acfc) {
        *d++ = a0;
        *d++ = a1;
    }
    if (full) {
        *d++ = (u16)proto >> 8;
    }
    *d++ = proto;
    pool = (PppRxPool *)AT_PppMbufParam;
    out = pool->mTx;
    out->mData = (u8 *)out + ((pool->mHdrSize + 3) & ~3);
    p = out->mData;
    if ((s16)PPP_pppoeFlag != 0) {
        AT_memcpy(p + 0x14, frame->mData, frame->mLen);
        out->mLen = frame->mLen;
    } else {
        *p++ = 0x7E;
        FIELD(cfg, s32 *, 0x114) += 1;
        while ((c = PPP_PULLCHAR(&frame)) != -1) {
            fcs = (fcs >> 8) ^ PP_fcstab[(fcs ^ c) & 0xFF];
            PPP_PUT(p, c, accm)
        }
        fcs ^= 0xFFFF;
        PPP_PUT(p, fcs & 0xFF, accm)
        PPP_PUT(p, fcs >> 8, accm)
        *p++ = 0x7E;
        out->mLen = p - out->mData;
    }
    if ((s16)PPP_ConnectionStatus == 7 || (s16)PPP_ConnectionStatus == 0) {
        return 0;
    }
    AT_GetCurrentMiliSec(&ppp_interval_time);
    return PP_ComWrite(out->mLen, out->mData);
}

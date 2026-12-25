/* AVE-TCP: IPv4 input, forwarding, output and raw sockets (see docs/avetcp.md).
 * NONMATCHING: AT_IP4_Forward; see its comment. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 AT_IP4_Unassign();
s32 AT_IP4_Assign();
s32 AT_memset();
u16 AT_VP_ChksumBuffs(IoList *list, s16 reverse);
s32 AT_VP_SetVptrLocal();
s32 AT_VP_FreeBuffs();
void * AT_VP_AllocBuffs();
s16 AT_ICMP4_Recv();
s32 AT_ICMP4_SendError(void *icmp, void *pkt, s16 len, s16 ifn);
s16 AT_IP4_PktSend(IoList *list, u32 hop, s16 n);
s16 AT_IP4_GetPathMTU(s16 arg0);
s16 AT_IP4_SrcAddrSel(u32 *out, u32 dst, s16 idx);
void * AT_IP4_RouteSearch();
s16 AT_IP4_IsMyAddr();
s16 AT_IP4_IsBroadcast(u32 addr, s16 n);
s16 AT_IP4_IsAnyAddress();
s16 AT_IP4_IsMyIPDefined(s16 n);
u32 AT_IP4_GetIpEntry(s16 n);
s32 AT_REASM_FreeFragbuff();
void * AT_REASM_Reassemble(void *pkt, u16 hlen, u16 len, s8 ttl, u32 id, AveAddr *from, u16 off, u8 more, s16 n);
u16 AT_sum(void *w, s16 n);
s32 AT_TASK_ResetReceiver();
s32 AT_TASK_SetReceiver();
s16 AT_TCP_Recv();
s16 AT_UDP_Recv(IoList *list, AveAddr *from, AveAddr *to, s16 n);
s32 AT_API_Ip4Recv(IoList *list, u32 from, u32 to, void *cb, s16 n);
void AT_API_ASRCall(s16 n, s32 cb, s16 kind, s16 event);

s32 AT_IP4_Term(void);
s32 AT_IP4_Init(void);
s32 AT_IP4_Recv(void *pkt, s16 len, s16 ifno);
s16 AT_IP4_Forward(u32 dst, u32 src, struct IpHdr *pkt, s16 len, s16 ifin);
s16 AT_IP4_ApiSend(IoList *list, s16 arg1, u32 arg2, u32 arg3, u8 arg4, u8 arg5, u8 arg6);

/* IP output (AT_IP4_Send): the stack's IP state, the header it builds, a route. */
typedef struct IpHdr {
    u8 mVhl;     /* 0x00 */
    u8 mTos;     /* 0x01 */
    u16 mLen;    /* 0x02 */
    u16 mId;     /* 0x04 */
    u16 mFrag;   /* 0x06 */
    u8 mTtl;     /* 0x08 */
    u8 mProto;   /* 0x09 */
    u16 mSum;    /* 0x0A */
    u32 mSrc;    /* 0x0C */
    u32 mDst;    /* 0x10 */
} IpHdr;

/* A raw-IP socket (0x1C bytes). */
typedef struct RawSock {
    u8 mTag[4];     /* 0x00: "IP4" and the slot */
    u16 mUsed;      /* 0x04 */
    u8 unk6[2];
    u32 mAddr;      /* 0x08: the peer it's bound to (0: any) */
    u32 mC;         /* 0x0C */
    void *mCallback;  /* 0x10 */
    u32 m14;        /* 0x14 */
    u8 mProto;      /* 0x18 */
    u8 unk19[3];
} RawSock;

typedef struct IpState {
    s16 mRawCount;  /* 0x00 */
    u8 unk2[2];
    RawSock *mRaw;  /* 0x04 */
    u16 mId;     /* 0x08: the next datagram id */
    u8 mTos;     /* 0x0A: the default TOS */
    u8 mTtl;     /* 0x0B: the default TTL */
    IpHdr mHdr;  /* 0x0C: the header being built */
} IpState;
#define gIp ((IpState *) AT_Ip4Param)

typedef struct IpRoute {
    u8 unk0[2];
    s16 mIf;        /* 0x02 */
    u8 unk4[8];
    u32 mGateway;   /* 0x0C */
    u8 unk10[2];
    s16 mDirect;    /* 0x12: 1 = the destination is on the link */
} IpRoute;

/* What AT_ICMP4_SendError sends back as an ICMP error (unreachable: 3, code). */
typedef struct IcmpErr {
    u8 mType;
    u8 mCode;
    u8 unk2[2];
    u32 m4;
} IcmpErr;

#define FREE_LIST(list, reasm)                                                                                 \
    do {                                                                                                       \
        if ((reasm) == 1) {                                                                                    \
            AT_REASM_FreeFragbuff(list);                                                                                 \
        }                                                                                                      \
        AT_VP_FreeBuffs(list);                                                                                     \
    } while (0)

/* The TCP/UDP pseudo-header the checksum covers. */
typedef struct PseudoHdr {
    s32 mSrc;
    s32 mDst;
    u8 mZero;
    s8 mProto;
    u16 mLen;
} PseudoHdr;

/* A fragment's piece list (an IoList with room for 12 pieces). */
typedef struct FragList {
    u32 unk0;
    s32 mCount;
    s32 mTotal;
    IoVec mVecs[12];
} FragList;
s16 AT_IP4_Send(IoList *list, u32 arg1, u32 arg2, u8 arg3, u8 arg4, u8 arg5, s8 arg6);
u16 AT_IP4_Chksum(s32 arg0, s32 arg1, s8 arg2, u8 *arg3, s16 arg4);
u16 AT_IP4_DataChksum(IoList *list, s16 reverse);
s32 AT_IP4_Close(s16 arg0);
s32 AT_IP4_Open(s16 s, u32 addr, u32 arg, void *cb);
s32 AT_IP4_Bind(s16 s, u32 addr, u8 proto);
s16 AT_IP4_Create(void);

static u8 AT_Ip4Param[0x28];

s32 AT_IP4_Term(void) {
    AT_TASK_ResetReceiver(0x800);
    AT_IP4_Unassign(AT_Ip4Param);
    FIELD(AT_Ip4Param, s16 *, 0) = 0;
    return 0;
}



s32 AT_IP4_Init(void) {
    IpState *ip;
    s16 i;
    RawSock *e;

    ip = (IpState *) AT_Ip4Param;
    AT_IP4_Assign(AT_Ip4Param);
    e = ip->mRaw;
    for (i = 0; i < ip->mRawCount; i++) {
        e->mTag[0] = 'I';
        e->mTag[1] = 'P';
        e->mTag[2] = '4';
        e->mTag[3] = i;
        e->mUsed = 0;
        e++;
    }
    ip->mId = 1;
    AT_TASK_SetReceiver(0x800, AT_IP4_Recv);
    return 0;
}



s32 AT_IP4_Recv(void *arg0, s16 len, s16 ifno) {
    AveAddr from;
    AveAddr to;
    IcmpErr err;
    s32 unused0[2]; /* sizes the original frame */
    u16 frag;
    u32 total;
    IpHdr *pkt;
    u8 hlen;
    IoList *list;
    s16 dlen;
    s16 reasm;
    s16 rc;
    RawSock *e;
    s16 i;
    s16 handled;
    s32 rc2;
    u8 more;
    u16 off;
    u32 sum;
    IpState *ip;

    pkt = arg0;
    if (len < 5) {
        return -1;
    }
    if (AT_IP4_GetIpEntry(ifno) == 0) {
        return -1;
    }
    from.mFamily = 4;
    AT_memcpy(from.mAddr, &pkt->mSrc, 4);
    to.mFamily = 4;
    AT_memcpy(to.mAddr, &pkt->mDst, 4);
    total = pkt->mLen;
    hlen = (pkt->mVhl & 0xF) << 2;
    dlen = total - hlen;
    if (hlen < 0x14) {
        return -1;
    }
    if ((pkt->mVhl >> 4) != 4) {
        return -1;
    }
    sum = AT_sum(pkt, (s16) ((s32) hlen >> 1));
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += sum >> 16;
    if ((u16) ~sum != 0) {
        return -1;
    }
    if (total < hlen) {
        return -1;
    }
    if (ifno != 0 && AT_IP4_IsMyAddr(*(u32 *) to.mAddr) < 0 && AT_IP4_IsBroadcast(*(u32 *) to.mAddr, ifno) == 0 &&
        AT_IP4_IsMyIPDefined(ifno) != 0) {
        if (AT_IP4_Forward(*(u32 *) to.mAddr, *(u32 *) from.mAddr, pkt, len, ifno) < 0) {
            return -1;
        }
        return -1;
    }
    if (pkt->mFrag & ~0x4000) {
        frag = pkt->mFrag;
        if (frag & 0x2000) {
            more = 1;
        } else {
            more = 0;
        }
        off = frag & 0x1FFF;
        list = (IoList *) AT_REASM_Reassemble(pkt, hlen, dlen, pkt->mTtl, pkt->mId, &from, off, more, ifno);
        if (list == 0) {
            return 0;
        }
        reasm = 1;
    } else {
        list = (IoList *) AT_VP_AllocBuffs();
        if (list == 0) {
            return -0x101;
        }
        list->mCount = 0;
        list->unk8 = total;
        list->mVecs[list->mCount].mLen = hlen;
        AT_VP_SetVptrLocal(&list->mVecs[list->mCount].mCur, pkt);
        list->mCount++;
        list->mVecs[list->mCount].mLen = dlen;
        AT_VP_SetVptrLocal(&list->mVecs[list->mCount].mCur, (u8 *) pkt + hlen);
        list->mCount++;
        reasm = 0;
    }
    switch (pkt->mProto) {
    case 1:
        handled = 1;
        if (AT_ICMP4_Recv(list, *(u32 *) from.mAddr, *(u32 *) to.mAddr) < 0) {
            FREE_LIST(list, reasm);
            return -1;
        }
        FREE_LIST(list, reasm);
        break;
    case 6:
        if (AT_TCP_Recv(list, &from, &to) < 0) {
            FREE_LIST(list, reasm);
            return -1;
        }
        FREE_LIST(list, reasm);
        return 0;
    case 0x11:
        rc = AT_UDP_Recv(list, &from, &to, ifno);
        if (rc < 0) {
            switch (rc) {
            case -2:
                err.mType = 3;
                err.mCode = 3;
                err.m4 = 0;
                rc2 = AT_ICMP4_SendError(&err, pkt, len, ifno);
                FREE_LIST(list, reasm);
                return rc2;
            }
            FREE_LIST(list, reasm);
            return -1;
        }
        FREE_LIST(list, reasm);
        return 0;
    default:
        handled = 0;
        break;
    }
    ip = (IpState *) AT_Ip4Param;
    e = ip->mRaw;
    for (i = 0; i < ip->mRawCount; e++, i++) {
        if (e->mUsed == 1 && (e->mAddr == 0 || e->mAddr == *(u32 *) from.mAddr) && e->mProto == pkt->mProto &&
            e->mCallback != 0) {
            AT_API_Ip4Recv(list, *(u32 *) from.mAddr, *(u32 *) to.mAddr, e->mCallback, i);
            handled = 1;
        }
    }
    if (handled == 1) {
        FREE_LIST(list, reasm);
        return 0;
    }
    err.mType = 3;
    err.mCode = 2;
    err.m4 = 0;
    AT_ICMP4_SendError(&err, pkt, len, ifno);
    FREE_LIST(list, reasm);
    return -1;
}



/* Forwards a datagram that isn't ours, fragmenting it when it doesn't fit
 * the outgoing link. Three quirks of the original are kept: the
 * don't-fragment bit goes into a u8 (so it always reads 0), the fragment
 * offset starts from the field's low 8 bits only, and a failed send frees
 * the buffer list twice.
 * NONMATCHING: the instructions, frame and stack slots are the original's;
 * the saved registers are numbered differently. The original colours pkt and
 * len after every local (dst, src, pkt, len: r20..r17), here pkt comes first
 * (r30). Annealing over the declaration order and the block each local sits
 * in stops here. A parameter copied to an IpHdr *pkt local gives r18 to the
 * parameter and gets 230 of the instructions, but keeps the copy as an extra
 * instruction (tried as void * and IpHdr *); a u8 * parameter forms the field
 * addresses separately. Also tried: other widths for size, df, off, ttl,
 * units and tail, n * 8 in a local, a second result local, and a checksum
 * inline. */
s16 AT_IP4_Forward(u32 dst, u32 src, IpHdr *pkt, s16 len, s16 ifin) {
    u16 frag;
    u16 csum;
    /* unused0..4 size the original frame: two gaps, below csum and below tot */
    s32 unused0;
    s16 unused1;
    s16 w;
    u16 tot;
    s16 unused2;
    s32 unused3;
    s32 unused4;
    s16 mtu;
    s16 ifno;
    u32 hop;
    s16 rc;
    IoList *list;
    s16 off;
    u32 sum;
    u8 *data;
    s16 n;
    IpRoute *route;
    s16 rem;
    u8 hlen;
    u16 flags;
    s32 size;
    u8 df;
    u8 ttl;

    hlen = (pkt->mVhl & 0xF) << 2;
    if (hlen == 0x14) {
        len -= 0x14;
    } else {
        len -= hlen;
    }
    if (len <= 0) {
        return -1;
    }
    AT_memcpy(&frag, &pkt->mFrag, 2);
    flags = frag; /* the whole field, then only its flags */
    frag = flags & ~0x1FFF;
    df = flags & 0x4000;
    off = flags & 0xFF;
    flags &= ~0x1FFF;
    if ((ttl = pkt->mTtl - 1) < 1) {
        return -1;
    }
    pkt->mTtl = ttl;
    route = (IpRoute *)AT_IP4_RouteSearch(dst, src);
    if (route == NULL) {
        return -6;
    }
    ifno = route->mIf;
    if (route->mDirect == 1) {
        hop = dst;
    } else {
        hop = route->mGateway;
    }
    mtu = AT_IP4_GetPathMTU(ifno);
    if (mtu < 0) {
        return mtu;
    }
    if (mtu < hlen + len) {
        s16 units;

        if (df) {
            return -1;
        }
        list = (IoList *)AT_VP_AllocBuffs();
        if (list == NULL) {
            return -0x101;
        }
        rem = len;
        data = (u8 *)pkt + hlen;
        units = (mtu - hlen) / 8;
        do {
            s16 tail;

            if (mtu > rem + hlen) {
                frag = flags;
                mtu = rem;
                tail = rem % 8;
                n = rem / 8;
            } else {
                n = units;
                tail = 0;
                frag |= 0x2000;
            }
            w = off;
            w |= frag;
            AT_memcpy(&pkt->mFrag, &w, 2);
            size = tail + n * 8;
            tot = hlen + size;
            AT_memcpy(&pkt->mLen, &tot, 2);
            AT_memset(&pkt->mSum, 0, 2);
            sum = AT_sum(pkt, (s16)(hlen / 2));
            sum = (sum >> 16) + (sum & 0xFFFF);
            sum += sum >> 16;
            csum = ~sum;
            AT_memcpy(&pkt->mSum, &csum, 2);
            list->mCount = 0;
            list->unk8 = (u16)size;
            list->mVecs[list->mCount].mLen = size;
            AT_VP_SetVptrLocal(&list->mVecs[list->mCount].mCur, data);
            list->mCount++;
            list->unk8 += hlen;
            list->mVecs[list->mCount].mLen = hlen;
            AT_VP_SetVptrLocal(&list->mVecs[list->mCount].mCur, pkt);
            list->mCount++;
            rc = AT_IP4_PktSend(list, hop, ifno);
            if (rc < 0) {
                AT_VP_FreeBuffs(list);
                break;
            }
            off += n;
            data += n * 8;
            hlen = 0x14;
            if (mtu == rem) {
                rem = 0;
            } else {
                rem -= size;
            }
        } while (rem > 0);
        AT_VP_FreeBuffs(list);
    } else {
        AT_memset(&pkt->mSum, 0, 2);
        sum = AT_sum(pkt, (s16)(hlen / 2));
        sum = (sum >> 16) + (sum & 0xFFFF);
        sum += sum >> 16;
        csum = ~sum;
        AT_memcpy(&pkt->mSum, &csum, 2);
        list = (IoList *)AT_VP_AllocBuffs();
        if (list == NULL) {
            return -0x101;
        }
        list->mCount = 0;
        list->unk8 = len;
        list->mVecs[list->mCount].mLen = len;
        AT_VP_SetVptrLocal(&list->mVecs[list->mCount].mCur, (u8 *)pkt + hlen);
        list->mCount++;
        list->unk8 += hlen;
        list->mVecs[list->mCount].mLen = hlen;
        AT_VP_SetVptrLocal(&list->mVecs[list->mCount].mCur, pkt);
        list->mCount++;
        rc = AT_IP4_PktSend(list, hop, ifno);
        AT_VP_FreeBuffs(list);
    }
    return rc;
}



s16 AT_IP4_ApiSend(IoList *list, s16 arg1, u32 arg2, u32 arg3, u8 arg4, u8 arg5, u8 arg6) {
    RawSock *e;

    if (arg1 >= gIp->mRawCount || arg1 < 0) {
        return -4;
    }
    e = gIp->mRaw;
    e += arg1;
    if (e->mUsed == 0) {
        return -4;
    }
    if (AT_IP4_IsAnyAddress(e->mC) == 0) {
        arg2 = e->mC;
    }
    if (AT_IP4_IsAnyAddress(e->mAddr) == 0) {
        arg3 = e->mAddr;
    }
    return AT_IP4_Send(list, arg3, arg2, arg6, arg4, arg5, e->mProto);
}



s16 AT_IP4_Send(IoList *list, u32 arg1, u32 arg2, u8 arg3, u8 arg4, u8 arg5, s8 arg6) {
    s32 j;
    s16 rem;
    s16 ifno;
    IpHdr *hdr;
    s16 rc;
    s16 mtu;
    u32 hop;
    s16 len;
    s16 chunk;
    IpRoute *route;
    s16 off;
    FragList *fl;
    u32 sum;
    s16 n;
    IpState *ip;
    s16 last;
    s32 k;
    s32 i;
    FragList frag;
    s32 unused0[2]; /* sizes the original frame */

    ip = (IpState *) AT_Ip4Param;
    route = (IpRoute *) AT_IP4_RouteSearch(arg1, arg2);
    if (route == 0) {
        return -6;
    }
    if (arg2 == 0) {
        rc = AT_IP4_SrcAddrSel(&arg2, route->mGateway, route->mIf);
        if (rc < 0) {
            return rc;
        }
    }
    if (AT_IP4_IsBroadcast(arg2, route->mIf) != 0) {
        rc = AT_IP4_SrcAddrSel(&arg2, route->mGateway, route->mIf);
        if (rc < 0) {
            return rc;
        }
    }
    ifno = route->mIf;
    if (route->mDirect == 1) {
        hop = arg1;
    } else {
        hop = route->mGateway;
    }
    hdr = &ip->mHdr;
    hdr->mVhl = 0x40;
    hdr->mVhl |= 5;
    if (arg4 != 0) {
        hdr->mTos = arg4;
    } else {
        hdr->mTos = ip->mTos;
    }
    if (arg3 != 0) {
        hdr->mTtl = arg3;
    } else {
        hdr->mTtl = ip->mTtl;
    }
    len = (s16) list->unk8;
    if (len == 0) {
        return 0;
    }
    len += 0x14;
    hdr->mLen = len;
    ip->mId++;
    hdr->mProto = arg6;
    hdr->mId = ip->mId;
    AT_memcpy(&hdr->mSrc, &arg2, 4);
    AT_memcpy(&hdr->mDst, &arg1, 4);
    mtu = AT_IP4_GetPathMTU(ifno);
    if (mtu < 0) {
        return mtu;
    }
    if (len <= mtu) {
        hdr->mFrag = 0;
        if (arg5 != 0) {
            hdr->mFrag = 0x4000;
        }
        hdr->mSum = 0;
        sum = AT_sum(hdr, 10);
        sum = (sum >> 16) + (sum & 0xFFFF);
        sum += sum >> 16;
        hdr->mSum = ~sum;
        list->unk8 += 0x14;
        list->mVecs[list->mCount].mLen = 0x14;
        AT_VP_SetVptrLocal(&list->mVecs[list->mCount].mCur, hdr);
        list->mCount++;
        return AT_IP4_PktSend(list, hop, ifno);
    }
    off = 0;
    if (arg5 != 0) {
        return -2;
    }
    chunk = (mtu - 0x14) / 8;
    chunk *= 8;
    hdr->mFrag = 0;
    do {
        fl = &frag;
        frag.mCount = 0;
        frag.mTotal = 0;
        rem = chunk;
        n = 0;
        for (k = list->mCount - 1; rem > 0 && k >= 0; k--, n++) {
            rem -= list->mVecs[k].mLen;
        }
        i = list->mCount - 1;
        j = n - 1;
        rem = chunk;
        last = 0;
        while (rem > 0 && j >= 0) {
            AT_memcpy(&fl->mVecs[j].mCur, &list->mVecs[i].mCur, 8);
            if (list->mVecs[i].mLen > rem) {
                fl->mVecs[j].mLen = rem;
                frag.mTotal += rem;
                list->mVecs[i].mLen -= rem;
                list->unk8 = list->unk8 - rem;
                AT_VP_IncVptr(&list->mVecs[i].mCur, rem);
                rem = 0;
            } else {
                fl->mVecs[j].mLen = list->mVecs[i].mLen;
                frag.mTotal += list->mVecs[i].mLen;
                list->unk8 -= list->mVecs[i].mLen;
                rem -= list->mVecs[i].mLen;
                if (i == 0) {
                    rem = list->mVecs[i].mLen;
                    last = 1;
                    j--;
                    i--;
                } else {
                    list->mCount--;
                    j--;
                    i--;
                }
            }
            frag.mCount++;
        }
        if (last == 1) {
            hdr->mFrag = 0;
        } else {
            hdr->mFrag = 0x2000;
        }
        hdr->mFrag |= off;
        hdr->mLen = frag.mTotal + 0x14;
        hdr->mSum = 0;
        sum = AT_sum(hdr, 10);
        sum = (sum >> 16) + (sum & 0xFFFF);
        sum += sum >> 16;
        hdr->mSum = ~sum;
        frag.mTotal += 0x14;
        fl->mVecs[frag.mCount].mLen = 0x14;
        AT_VP_SetVptrLocal(&fl->mVecs[frag.mCount].mCur, hdr);
        frag.mCount++;
        rc = AT_IP4_PktSend((IoList *) fl, hop, ifno);
        if (rc < 0) {
            return rc;
        }
        off += chunk / 8;
    } while (last != 1);
    return 0;
}



u16 AT_IP4_Chksum(s32 arg0, s32 arg1, s8 arg2, u8 *arg3, s16 arg4) {
    PseudoHdr ph;
    u32 sum;

    ph.mSrc = arg0;
    ph.mDst = arg1;
    ph.mZero = 0;
    ph.mProto = arg2;
    if (arg4 == 0) {
        ph.mLen = ((IoList *) arg3)->unk8 - ((IoList *) arg3)->mVecs[0].mLen;
    } else {
        ph.mLen = ((IoList *) arg3)->unk8;
    }
    sum = AT_sum(&ph, 6);
    sum += AT_VP_ChksumBuffs((IoList *) arg3, arg4);
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += sum >> 16;
    return ~sum;
}



u16 AT_IP4_DataChksum(IoList *list, s16 reverse) {
    u32 sum;

    sum = AT_VP_ChksumBuffs(list, reverse);
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += sum >> 16;
    return ~sum;
}



s32 AT_IP4_Close(s16 s) {
    RawSock *e;

    if (s >= gIp->mRawCount || s < 0) {
        return -4;
    }
    e = gIp->mRaw;
    e += s;
    if (e->mUsed == 0) {
        return -4;
    }
    AT_API_ASRCall(s, e->m14, 1, 0xFF);
    e->mUsed = 0;
    return 0;
}



s32 AT_IP4_Open(s16 s, u32 addr, u32 arg, void *cb) {
    RawSock *e;

    if (s >= gIp->mRawCount || s < 0) {
        return -4;
    }
    e = gIp->mRaw;
    e += s;
    if (e->mUsed == 0) {
        return -4;
    }
    if (e->mCallback != NULL) {
        return -4;
    }
    e->mAddr = addr;
    e->m14 = arg;
    e->mCallback = cb;
    return 0;
}



s32 AT_IP4_Bind(s16 arg0, u32 arg1, u8 arg2) {
    IpState *ip;
    s16 n;
    s16 i;
    RawSock *sock;
    RawSock *e;

    ip = gIp;
    if (arg0 >= ip->mRawCount || arg0 < 0) {
        return -4;
    }
    if (arg2 == 6 || arg2 == 0x11) {
        return -3;
    }
    if (arg1 != 0 && AT_IP4_IsMyAddr(arg1) < 0) {
        return -4;
    }
    sock = ip->mRaw;
    sock += arg0;
    if (sock->mUsed == 0) {
        return -4;
    }
    n = ip->mRawCount;
    e = ip->mRaw;
    for (i = 0; i < n; i++, e++) {
        if (e->mUsed != 0 && e->mProto == arg2) {
            return -3;
        }
    }
    sock->mC = arg1;
    sock->mProto = arg2;
    return 0;
}



s16 AT_IP4_Create(void) {
    RawSock *e;
    s16 n;
    s16 i;

    e = gIp->mRaw;
    n = gIp->mRawCount;
    for (i = 0; i < n; i++) {
        if (e->mUsed == 0) {
            e->mTag[0] = 'I';
            e->mTag[1] = 'P';
            e->mTag[2] = '4';
            e->mTag[3] = i;
            e->mUsed = 1;
            e->mAddr = 0;
            e->mC = 0;
            e->mProto = 0;
            e->mCallback = 0;
            e->m14 = 0;
            return i;
        }
        e++;
    }
    return -0x105;
}

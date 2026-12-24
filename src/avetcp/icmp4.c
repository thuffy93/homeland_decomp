/* AVE-TCP: ICMP: received messages, and sending errors and replies. */
#include "avetcp/avetcp.h"

void AT_VP_SetVptrLocal(BufCursor *c, void *p);
void AT_VP_FreeBuffs(IoList *list);
IoList *AT_VP_AllocBuffs(void);
s16 AT_IP4_Send(IoList *list, u32 dst, u32 src, u8 tos, u8 ttl, u8 flags, s8 proto);
u16 AT_IP4_DataChksum(IoList *list, s16 mode);
s32 AT_IP4_RecvRD(u32 dst, u32 gw, s32 mask, u16 flags, u32 from);
s16 AT_IP4_IsLoopbackAddr(u32 addr);
s16 AT_IP4_IsBroadcast(u32 addr, s16 ifn);
s16 AT_IP4_IsAnyAddress(u32 addr);
s32 AT_UDP_ComeIcmpUnreach(u16 port, u8 code);

s16 AT_ICMP4_SendInfo(u8 type, s8 code, u32 src, u32 dst, IoList *list);

/* An IPv4 header (as in ip4.c). */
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

/* An ICMP header's first word. */
typedef struct IcmpHdr {
    u8 mType;
    u8 mCode;
    u16 mSum;
} IcmpHdr;

/* The first 8 bytes of a UDP or TCP header. */
typedef struct PortHdr {
    u16 mSrc;
    u16 mDst;
    u32 mNext;
} PortHdr;

/* The classful network of addr (0 past class C), and its mask. */
static inline s32 Ip4ClassNet(s32 addr) {
    s32 net;

    if ((addr & 0x80000000) == 0) {
        net = addr & 0xFF000000;
    } else if ((addr & 0xC0000000) == 0x80000000) {
        net = addr & 0xFFFF0000;
    } else if ((addr & 0xE0000000) == 0xC0000000) {
        net = addr & 0xFFFFFF00;
    } else {
        net = 0;
    }
    return net;
}

static inline u32 Ip4ClassMask(u32 addr) {
    u32 mask;

    if ((addr & 0x80000000) == 0) {
        mask = 0xFF000000;
    } else if ((addr & 0xC0000000) == 0x80000000) {
        mask = 0xFFFF0000;
    } else if ((addr & 0xE0000000) == 0xC0000000) {
        mask = 0xFFFFFF00;
    } else {
        mask = 0;
    }
    return mask;
}

/* A received ICMP message (its IP header is the list's first piece):
 * answers an echo, passes an unreachable port on to UDP and a redirect
 * on to the routes. */
s16 AT_ICMP4_Recv(IoList *in, u32 src, u32 dst) {
    s16 r;
    IoVec *from;
    u32 i;
    IoVec *v;
    IoList *out;
    BufCursor cur;
    struct {
        IcmpHdr h;
        u32 mGateway;
    } hdr;
    s32 unused0; /* sizes the original frame */
    IpHdr ip;
    PortHdr udp;
    u32 gw;
    u32 net;
    s32 mask;

    v = &in->mVecs[1];
    AT_VP_SetVptrLocal(&cur, &hdr);
    AT_VP_Vmemcpy(&cur, &v->mCur, 8);
    if (AT_IP4_DataChksum(in, 0) != 0) {
        return -1;
    }
    switch (hdr.h.mType) {
    case 8:
        out = AT_VP_AllocBuffs();
        if (out == NULL) {
            return -0x101;
        }
        out->mCount = in->mCount - 1;
        out->unk8 = in->unk8 - in->mVecs[0].mLen;
        from = (IoVec *)((u8 *)in + in->mCount * sizeof(IoVec));
        for (i = 0; i < out->mCount; i++) {
            out->mVecs[i].mLen = from->mLen;
            from--;
            AT_memcpy(&out->mVecs[i].mCur, &from[1].mCur, 8);
        }
        r = AT_ICMP4_SendInfo(0, 0, dst, src, out);
        if (r < 0) {
            AT_VP_FreeBuffs(out);
            return r;
        }
        AT_VP_FreeBuffs(out);
        return 0;
    case 3:
        AT_VP_IncVptr(&v->mCur, 8);
        AT_VP_SetVptrLocal(&cur, &ip);
        AT_VP_Vmemcpy(&cur, &v->mCur, 0x14);
        AT_VP_IncVptr(&v->mCur, (ip.mVhl & 0xF) << 2);
        switch (ip.mProto) {
        case 6:
            break;
        case 17:
            AT_VP_SetVptrLocal(&cur, &udp);
            AT_VP_Vmemcpy(&cur, &v->mCur, 8);
            AT_UDP_ComeIcmpUnreach(udp.mSrc, hdr.h.mCode);
            break;
        }
        return 0;
    case 5:
        AT_VP_IncVptr(&v->mCur, 8);
        AT_VP_SetVptrLocal(&cur, &ip);
        AT_VP_Vmemcpy(&cur, &v->mCur, 0x14);
        switch (hdr.h.mCode) {
        case 0:
        case 2:
            AT_memcpy(&gw, &hdr.mGateway, 4);
            net = Ip4ClassNet(ip.mDst);
            mask = Ip4ClassMask(ip.mDst);
            AT_IP4_RecvRD(net, gw, mask, 2, src);
            break;
        case 1:
        case 3:
            AT_memcpy(&gw, &hdr.mGateway, 4);
            AT_IP4_RecvRD(ip.mDst, gw, 0xFFFFFFFF, 6, src);
            break;
        }
        return 0;
    default:
        return -1;
    case 0:
    case 4:
    case 11:
    case 12:
    case 13:
    case 14:
    case 17:
    case 18:
        return 0;
    }
}

/* Sends the 8-byte ICMP error header icmp about the IP packet ip (len
 * bytes) back to its source: the IP header and the first 8 bytes of
 * its data follow. Never about packets from "any", loopback or a
 * broadcast address, nor to a broadcast (RFC 1122 3.2.2). */
s16 AT_ICMP4_SendError(u8 *icmp, u8 *pkt, s16 len, s16 ifn) {
    IpHdr *ip = (IpHdr *)pkt;
    IcmpHdr *h = (IcmpHdr *)icmp;
    IoList *io;
    s16 n; /* the IP header length */
    s16 r;

    if (AT_IP4_IsAnyAddress(ip->mSrc) != 0 || AT_IP4_IsLoopbackAddr(ip->mSrc) != 0 ||
        AT_IP4_IsBroadcast(ip->mSrc, ifn) != 0) {
        return -1;
    }
    if (AT_IP4_IsBroadcast(ip->mDst, ifn) != 0) {
        return -1;
    }
    io = AT_VP_AllocBuffs();
    if (io == NULL) {
        return -1;
    }
    n = (ip->mVhl & 0xF) << 2;
    len = len < n + 8 ? len : n + 8;
    io->mCount = 0;
    io->unk8 = len;
    io->mVecs[io->mCount].mLen = len;
    AT_VP_SetVptrLocal(&io->mVecs[io->mCount].mCur, pkt);
    io->mCount++;
    io->unk8 += 8;
    io->mVecs[io->mCount].mLen = 8;
    AT_VP_SetVptrLocal(&io->mVecs[io->mCount].mCur, icmp);
    io->mCount++;
    h->mSum = 0;
    h->mSum = AT_IP4_DataChksum(io, 1);
    r = AT_IP4_Send(io, ip->mSrc, ip->mDst, 0, 0, 0, 1);
    AT_VP_FreeBuffs(io);
    return r;
}



s16 AT_ICMP4_SendInfo(u8 arg0, s8 arg1, u32 arg2, u32 arg3, IoList *list) {
    BufCursor cur;
    struct {
        u8 mA;
        s8 mB;
        s16 mSum;
        u32 mNext; /* (the original keeps 8 bytes here) */
    } hdr;

    switch (arg0) {
    case 0:
        AT_VP_SetVptrLocal(&cur, &hdr);
        AT_VP_Vmemcpy(&cur, &list->mVecs[list->mCount - 1].mCur, 8);
        AT_VP_IncVptr(&list->mVecs[list->mCount - 1].mCur, 8);
        list->mVecs[list->mCount - 1].mLen -= 8;
        list->mVecs[list->mCount].mLen = 8;
        AT_VP_SetVptrLocal(&list->mVecs[list->mCount].mCur, &hdr);
        list->mCount++;
        break;
    default:
        return -1;
    }
    hdr.mA = arg0;
    hdr.mB = arg1;
    hdr.mSum = 0;
    hdr.mSum = AT_IP4_DataChksum(list, 1);
    if (AT_IP4_Send(list, arg3, arg2, 0, 0, 0, 1) != 0) {
        return -1;
    }
    return 0;
}

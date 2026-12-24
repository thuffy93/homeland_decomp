/* AVE-TCP: ICMPv6: received messages, and sending errors and replies. */
#include "avetcp/avetcp.h"

void AT_VP_SetVptrLocal(BufCursor *c, void *p);
void AT_VP_FreeBuffs(IoList *list);
IoList *AT_VP_AllocBuffs(void);
s16 AT_IP6_Send(IoList *list, u8 *dst, u8 *src, u8 *opts, s8 next);
u16 AT_IP6_Chksum(u8 *src, u8 *dst, s8 proto, IoList *list, s16 mode);
s32 AT_IP6_SetPathMTU(u8 *addr, s16 mtu);
s16 AT_IP6_SrcAddrSel(u8 *out, u8 *dst, s16 ifn);
s16 AT_IP6_IsAnycast(u8 *addr, s16 ifn);
s16 AT_IP6_IsMulticast(u8 *addr);
s16 AT_IP6_IsUnspecified(u8 *addr);
s16 AT_NDP_RecvRD(IoList *list, u8 *src, u8 *dst, s16 ifn);
s16 AT_NDP_RecvNA(IoList *list, u8 *src, u8 *dst, s16 ifn);
s16 AT_NDP_RecvNS(IoList *list, u8 *src, u8 *dst, s16 ifn);
s16 AT_NDP_RecvRA(IoList *list, u8 *src, u8 *dst, s16 ifn);
s16 AT_NDP_RecvRS(IoList *list, u8 *src, u8 *dst, s16 ifn);
s32 AT_UDP_ComeIcmpUnreach(u16 port, u8 code);

s16 AT_ICMP6_SendInfo(u8 type, s8 code, u8 *src, u8 *dst, IoList *list, s16 ifn);

/* An ICMPv6 message: the 8-byte header. */
typedef struct Icmp6Hdr {
    u8 mType;
    u8 mCode;
    u16 mSum;
    s32 mVal;
} Icmp6Hdr;

/* A received ICMPv6 message (its IPv6 header is the list's first piece):
 * answers an echo, passes errors on to UDP and the path MTU, and hands
 * the neighbour discovery messages (hop limit 255 only) to ndp.c. */
s16 AT_ICMP6_Recv(IoList *in, u8 *src, u8 *dst, u8 hlim, s16 ifn) {
    s16 r;
    IoVec *from;
    u32 i;
    IoVec *v;
    IoList *out;
    s32 mtu;
    BufCursor cur;
    u8 inner[0x28];
    Icmp6Hdr hdr;
    u8 udp[8];

    if (AT_IP6_Chksum(src, dst, 0x3A, in, 0) != 0) {
        return -1;
    }
    v = &in->mVecs[1];
    AT_VP_SetVptrLocal(&cur, &hdr);
    AT_VP_Vmemcpy(&cur, &v->mCur, 8);
    switch (hdr.mType) {
    case 0x80:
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
        r = AT_ICMP6_SendInfo(0x81, 0, dst, src, out, ifn);
        AT_VP_FreeBuffs(out);
        return r;
    case 1:
        AT_VP_IncVptr(&v->mCur, 8);
        AT_VP_SetVptrLocal(&cur, inner);
        AT_VP_Vmemcpy(&cur, &v->mCur, 0x28);
        AT_VP_IncVptr(&v->mCur, 0x28);
        switch (inner[6]) {
        case 17:
            AT_VP_SetVptrLocal(&cur, &udp);
            AT_VP_Vmemcpy(&cur, &v->mCur, 8);
            AT_UDP_ComeIcmpUnreach(*(u16 *)udp, hdr.mCode);
            break;
        case 6:
            break;
        }
        return 0;
    case 2:
        mtu = hdr.mVal;
        if (mtu > 0 && mtu < 0x8000) {
            AT_VP_IncVptr(&v->mCur, 8);
            AT_VP_SetVptrLocal(&cur, inner);
            AT_VP_Vmemcpy(&cur, &v->mCur, 0x28);
            AT_IP6_SetPathMTU(inner + 0x18, mtu);
        }
        return 0;
    case 0x85:
        if (hlim != 0xFF) {
            return -1;
        }
        switch (hdr.mCode) {
        case 0:
            r = AT_NDP_RecvRS(in, src, dst, ifn);
            if (r < 0) {
                return r;
            }
        }
        return 0;
    case 0x86:
        if (hlim != 0xFF) {
            return -1;
        }
        switch (hdr.mCode) {
        case 0:
            r = AT_NDP_RecvRA(in, src, dst, ifn);
            if (r < 0) {
                return r;
            }
        }
        return 0;
    case 0x87:
        if (hlim != 0xFF) {
            return -1;
        }
        switch (hdr.mCode) {
        case 0:
            r = AT_NDP_RecvNS(in, src, dst, ifn);
            if (r < 0) {
                return r;
            }
        }
        return 0;
    case 0x88:
        if (hlim != 0xFF) {
            return -1;
        }
        switch (hdr.mCode) {
        case 0:
            r = AT_NDP_RecvNA(in, src, dst, ifn);
            if (r < 0) {
                return r;
            }
        }
        return 0;
    case 0x89:
        if (hlim != 0xFF) {
            return -1;
        }
        switch (hdr.mCode) {
        case 0:
            r = AT_NDP_RecvRD(in, src, dst, ifn);
            if (r < 0) {
                return r;
            }
        }
        return 0;
    default:
        return 0;
    case 3:
    case 4:
    case 0x81:
        break;
    }
    return 0;
}



s16 AT_ICMP6_SendError(u8 *arg0, u8 *arg1, s16 arg2, s16 arg3) {
    u8 *dst;
    IoList *list;
    s16 r;
    s16 cut;
    u8 addr[16];

    if (AT_IP6_IsUnspecified(arg1 + 8) != 0 || AT_IP6_IsMulticast(arg1 + 8) != 0 || AT_IP6_IsAnycast(arg1 + 8, arg3) != 0) {
        return -1;
    }
    if (AT_IP6_IsMulticast(arg1 + 0x18) != 0) {
        switch (*arg0) {
        case 3:
        default:
            return -1;
        case 2:
        case 4:
            r = AT_IP6_SrcAddrSel(addr, arg1 + 8, arg3);
            if (r < 0) {
                return r;
            }
            break;
        }
    } else {
        AT_memcpy(addr, arg1 + 0x18, 0x10);
    }
    dst = arg1 + 8;
    list = AT_VP_AllocBuffs();
    if (list == NULL) {
        return -1;
    }
    list->mCount = 0;
    list->unk8 = arg2;
    list->mVecs[list->mCount].mLen = arg2;
    AT_VP_SetVptrLocal(&list->mVecs[list->mCount].mCur, arg1);
    list->mCount++;
    list->unk8 += 8;
    list->mVecs[list->mCount].mLen = 8;
    AT_VP_SetVptrLocal(&list->mVecs[list->mCount].mCur, arg0);
    list->mCount++;
    if (list->unk8 + 0x28 > 0x500) {
        cut = list->unk8 - 0x4D8;
        if (cut > list->mVecs[0].mLen) {
            return -1;
        }
        list->unk8 -= cut;
        list->mVecs[0].mLen -= cut;
    }
    *(s16 *)(arg0 + 2) = 0;
    *(s16 *)(arg0 + 2) = AT_IP6_Chksum(addr, dst, 0x3A, list, 1);
    r = AT_IP6_Send(list, dst, addr, 0, 0x3A);
    AT_VP_FreeBuffs(list);
    return r;
}



s16 AT_ICMP6_SendInfo(u8 arg0, s8 arg1, u8 *arg2, u8 *arg3, IoList *list, s16 arg5) {
    s16 r;
    struct {
        u8 mA;
        s8 mB;
        s16 mSum;
    } hdr;

    if (AT_IP6_IsMulticast(arg2) != 0 || AT_IP6_IsUnspecified(arg2) != 0) {
        r = AT_IP6_SrcAddrSel(arg2, arg3, arg5);
        if (r < 0) {
            return r;
        }
    }
    switch (arg0) {
    case 0x81:
        AT_VP_IncVptr(&list->mVecs[list->mCount - 1].mCur, 4);
        list->mVecs[list->mCount - 1].mLen -= 4;
        list->mVecs[list->mCount].mLen = 4;
        AT_VP_SetVptrLocal(&list->mVecs[list->mCount].mCur, &hdr);
        list->mCount++;
        break;
    default:
        return -1;
    }
    hdr.mA = arg0;
    hdr.mB = arg1;
    hdr.mSum = 0;
    hdr.mSum = AT_IP6_Chksum(arg2, arg3, 0x3A, list, 1);
    if (AT_IP6_Send(list, arg3, arg2, 0, 0x3A) != 0) {
        return -1;
    }
    return 0;
}

/* AVE-TCP: the socket API: routes, raw IP and UDP sockets, TCP
 * connections (receive, send, accept, listen, connect, bind, create and
 * their completion callbacks) and the interfaces' up/down/config. Each call
 * takes the stack's lock; a socket handle is its index with the kind in
 * bits 10-11 (0: TCP, 0x400: UDP, 0x800: raw IP). Names are placeholders
 * except the API's own. */
#include "avetcp/avetcp.h"

extern void* lbl_804A2378[]; /* the stack's lock */

void fn_800741A8(void* lock);
void fn_80074188(void* lock);
void fn_8007439C(s32* queue);  /* prepares a thread queue */
void fn_80074548(void);        /* sleeps */
void fn_80074528(s32 queue);   /* wakes a queue */
void fn_80074940(void* dst, s32 c, u32 size);
void fn_800818EC(BufCursor* c, u32 addr);
IoList* fn_80081C44(void);
void fn_80081BF8(IoList* list);
int OSDisableInterrupts(void);
int OSRestoreInterrupts(int level);

#define LOCK() fn_800741A8(lbl_804A2378[0])
#define UNLOCK() fn_80074188(lbl_804A2378[0])
#define TCB(n) (&gTcbTable[n])

/* A piece of the caller's data. */
typedef struct UserPiece {
    /* 0x0 */ s16 mLen;
    /* 0x4 */ u32 mAddr;
} UserPiece;

s32 fn_8008AEF8(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

s32 route4_add(s32 a, s32 b, s32 c) {
    s32 r;

    LOCK();
    r = fn_8008AEF8(a, b, c, 1, 0, 0);
    UNLOCK();
    return r;
}

s32 fn_80089F7C(IoList* list, s32 a);

s32 fn_8009D258(s8 count, UserPiece* pieces) {
    IoList* list;
    IoVec* v;
    s16 i;
    s32 r;

    LOCK();
    list = fn_80081C44();
    if (list == 0) {
        UNLOCK();
        return 0;
    }
    list->mCount = count;
    list->unk8 = 0;
    i = count - 1;
    for (v = &list->mVecs[i]; i >= 0; i--, v--, pieces++) {
        list->unk8 += pieces->mLen;
        v->mLen = pieces->mLen;
        fn_800818EC(&v->mCur, pieces->mAddr);
    }
    r = fn_80089F7C(list, 1);
    fn_80081BF8(list);
    UNLOCK();
    return r;
}

s32 fn_80089FB8(); /* (no prototype in the original: no extension of its argument) */

s32 fn_8009D350(s32 h) {
    s32 r;
    s32 n;

    if ((h & 0xC00) != 0x800) {
        return -4;
    }
    n = h & ~0xC00;
    LOCK();
    r = fn_80089FB8(n);
    UNLOCK();
    return r;
}

/* The header options of a raw send. */
typedef struct IpOpts {
    /* 0x0 */ u8 mTos;
    /* 0x1 */ u8 mTtl;
    /* 0x2 */ u8 mFlags;
} IpOpts;

s32 fn_80089944(IoList* list, s32 h, s32 a, s32 b, u8 ttl, u8 flags, u8 tos);

s32 fn_8009D3C0(s32 h, s32 a, s32 b, IpOpts* opts, s8 count, UserPiece* pieces) {
    IoList* list;
    UserPiece* p;
    s8 i;
    s32 r;
    u8 ttl;
    u8 flags;
    u8 tos;

    if ((h & 0xC00) != 0x800) {
        return -4;
    }
    if (count > 3) {
        return -2;
    }
    LOCK();
    list = fn_80081C44();
    if (list == 0) {
        UNLOCK();
        return -0x101;
    }
    list->mCount = 0;
    list->unk8 = 0;
    for (i = count, p = pieces + count; (u16)i != 0; i--) {
        p--;
        if (p->mLen < 0) {
            fn_80081BF8(list);
            UNLOCK();
            return -2;
        }
        list->unk8 += p->mLen;
        list->mVecs[list->mCount].mLen = p->mLen;
        fn_800818EC(&list->mVecs[list->mCount].mCur, p->mAddr);
        list->mCount++;
    }
    if (list->unk8 > 0x7FEB) {
        fn_80081BF8(list);
        UNLOCK();
        return -2;
    }
    if (list->unk8 == 0) {
        fn_80081BF8(list);
        UNLOCK();
        return 0;
    }
    if (opts != 0) {
        ttl = opts->mTtl;
        flags = opts->mFlags;
        tos = opts->mTos;
    } else {
        ttl = 0;
        flags = 0;
        tos = 0;
    }
    r = fn_80089944(list, h & ~0xC00, a, b, ttl, flags, tos);
    fn_80081BF8(list);
    UNLOCK();
    return r;
}

s16 fn_8008A040(s16 n, s32 a, s32 b, s32 c);
s16 fn_8008A0B0(s16 n, s32 a, s32 b);
s32 fn_8008A1D4(void);

s32 fn_8009D594(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 n;
    s16 r;

    LOCK();
    n = fn_8008A1D4();
    if ((s16)n < 0) {
        UNLOCK();
        return n;
    }
    r = fn_8008A0B0(n, a, c);
    if (r < 0) {
        fn_80089FB8(n);
        UNLOCK();
        return r;
    }
    r = fn_8008A040(n, b, d, e);
    if (r < 0) {
        fn_80089FB8(n);
        UNLOCK();
        return r;
    }
    n |= 0x800;
    UNLOCK();
    return n;
}

/* What a receive callback is given: the socket, the data's length and the
 * sender. */
typedef struct RecvInfo {
    /* 0x00 */ s16 mHandle;
    /* 0x02 */ s16 mLen;
    /* 0x04 */ u32 m4; /* the buffer the callback gives */
    /* 0x08 */ s32 m8;
    /* 0x0C */ s32 mC;
} RecvInfo;

typedef s16 (*RecvCallback)(s32 query, RecvInfo* info);

void fn_8009DB58(RecvCallback cb, RecvInfo* info, IoList* list);

s32 fn_8009D678(IoList* list, s32 a, s32 b, RecvCallback cb, s32 n) {
    RecvInfo info;

    info.mHandle = n | 0x800;
    info.mLen = list->unk8 - list->mVecs[0].mLen;
    info.m4 = 0;
    info.m8 = a;
    info.mC = b;
    if (cb != 0) {
        fn_8009DB58(cb, &info, list);
    }
    return 0;
}

s32 fn_8009C8BC(s32 h);

s32 fn_8009D6DC(s32 h) {
    s32 r;
    s32 n;

    if ((h & 0xC00) != 0x400) {
        return -4;
    }
    n = h & ~0xC00;
    LOCK();
    r = fn_8009C8BC(n);
    UNLOCK();
    return r;
}

/* An address (0x14 bytes: its family, 4 or 6, then the address). */
typedef struct AveAddr {
    /* 0x00 */ u32 mFamily;
    /* 0x04 */ u8 mAddr[0x10];
} AveAddr;

s32 fn_8009C70C(s32 h, IoList* list, AveAddr* from, AveAddr* to, s32 port, AveAddr* via);

s32 udp_send(s32 h, AveAddr* from, AveAddr* to, s32 port, AveAddr* via, s8 count, UserPiece* pieces) {
    AveAddr none;
    u8 noVia[0x10];
    IoList* list;
    UserPiece* p;
    s8 i;
    s32 r;

    if ((h & 0xC00) != 0x400) {
        return -4;
    }
    fn_80074940(&none, 0, 0x14);
    if (to != 0) {
        if (to->mFamily == 0) {
            return -2;
        }
    } else {
        to = &none;
    }
    if (from == 0) {
        from = &none;
    }
    if (via != 0 && via->mFamily != 0) {
        if (via->mFamily != to->mFamily) {
            return -2;
        }
    } else {
        fn_80074940(noVia, 0, 0x10);
        via = (AveAddr*)noVia;
    }
    LOCK();
    if (count > 3) {
        UNLOCK();
        return -2;
    }
    list = fn_80081C44();
    if (list == 0) {
        UNLOCK();
        return -0x101;
    }
    list->mCount = 0;
    list->unk8 = 0;
    for (i = count, p = pieces + count; (u16)i != 0; i--) {
        p--;
        if (p->mLen < 0) {
            fn_80081BF8(list);
            UNLOCK();
            return -2;
        }
        list->unk8 += p->mLen;
        list->mVecs[list->mCount].mLen = p->mLen;
        fn_800818EC(&list->mVecs[list->mCount].mCur, p->mAddr);
        list->mCount++;
    }
    if (list->unk8 > 0x7FE3) {
        fn_80081BF8(list);
        UNLOCK();
        return -2;
    }
    if (list->unk8 == 0) {
        fn_80081BF8(list);
        UNLOCK();
        return 0;
    }
    r = fn_8009C70C(h & ~0xC00, list, from, to, port, via);
    fn_80081BF8(list);
    UNLOCK();
    return r;
}

s16 fn_8009C944(s16 n, AveAddr* addr, s32 a, s32 b, RecvCallback cb);
s16 fn_8009CA28(s16 n, AveAddr* addr, s32 a);
s32 fn_8009CB7C(void);

s32 udp_open(AveAddr* local, s32 a, AveAddr* remote, s32 b, s32 c, RecvCallback cb) {
    AveAddr none;
    s32 n;
    s16 r;

    fn_80074940(&none, 0, 0x14);
    if (cb == 0) {
        return -2;
    }
    if (local == 0) {
        local = &none;
    }
    if (remote == 0) {
        remote = &none;
    }
    LOCK();
    n = fn_8009CB7C();
    if ((s16)n < 0) {
        UNLOCK();
        return n;
    }
    r = fn_8009CA28(n, local, a);
    if (r < 0) {
        fn_8009C8BC(n);
        UNLOCK();
        return r;
    }
    r = fn_8009C944(n, remote, b, c, cb);
    if (r < 0) {
        fn_8009C8BC(n);
        UNLOCK();
        return r;
    }
    n |= 0x400;
    UNLOCK();
    return n;
}

/* What a UDP receive callback is given. */
typedef struct UdpRecvInfo {
    /* 0x00 */ s16 mHandle;
    /* 0x02 */ s16 mLen;
    /* 0x04 */ s32 m4;
    /* 0x08 */ AveAddr mFrom;
    /* 0x1C */ AveAddr mTo;
    /* 0x30 */ s16 mPort;
} UdpRecvInfo;

s32 fn_8009DAB0(IoList* list, AveAddr* from, AveAddr* to, s16 port, RecvCallback cb, s32 n) {
    UdpRecvInfo info;

    info.mHandle = n | 0x400;
    info.mLen = list->unk8 - list->mVecs[0].mLen;
    info.m4 = 0;
    fn_80074960(&info.mFrom, from, 0x14);
    fn_80074960(&info.mTo, to, 0x14);
    info.mPort = port;
    if (cb != 0) {
        fn_8009DB58(cb, (RecvInfo*)&info, list);
    }
    return 0;
}

/* Asks the callback for a buffer (query 0), copies the data in and hands
 * it over (query 1). */
void fn_8009DB58(RecvCallback cb, RecvInfo* info, IoList* list) {
    BufCursor c;
    IoVec* v;
    s16 len;
    s16 n;

    len = info->mLen;
    if (cb(0, info) != 0) {
        return;
    }
    if (info->mLen >= len) {
        info->mLen = len;
    }
    len = info->mLen;
    if (len == 0) {
        return;
    }
    if (info->m4 != 0) {
        fn_800818EC(&c, info->m4);
        for (v = &list->mVecs[0]; len > 0; v++) {
            if (len > v[1].mLen) {
                n = v[1].mLen;
            } else {
                n = len;
            }
            fn_8008190C(&c, &v[1].mCur, n);
            fn_800817EC(&c, n);
            len -= n;
        }
        cb(1, info);
    }
}

s32 fn_80098B70(s32 n, s32 a);
s16 fn_8009A268(s32 n);

s32 tcp_cancel(s32 h, s32 a) {
    s32 r;

    if (h & 0xC00) {
        return -4;
    }
    h &= ~0xC00;
    LOCK();
    if (fn_8009A268(h) < 0) {
        UNLOCK();
        return -4;
    }
    r = fn_80098B70(h, a);
    UNLOCK();
    return r;
}

typedef void (*TcbCallback)(s32 a, s32 b, s32 c, s32 d);

s32 fn_8009DCDC(s16 n, TcbCallback cb, s16 result, s32* arg) {
    Tcb* t = TCB(n);

    if (cb != 0 && !(t->mCloseWait.mFlags & 8)) {
        cb(result, n, *arg, 0);
    } else if (!(t->mSendWait.mFlags & 4)) {
        t->mCloseWait.mResult = result;
        t->mSendWait.mFlags |= 4;
        t->m1FC = 0;
    }
    t->mCloseWait.mCount--;
    return 0;
}

s16 fn_80098AF4(s32 n);
s16 fn_80098CC4(s16 n, BufCursor* c, s16 len, u32 cb);

s16 tcp_receive(s32 h, u32 cb, s16 len, s32 buf) {
    BufCursor c;
    s16 n;
    s16 r;
    Tcb* t;

    if (h & 0xC00) {
        return -4;
    }
    n = h & ~0xC00;
    LOCK();
    if (fn_8009A268(n) < 0) {
        UNLOCK();
        return -4;
    }
    if (fn_80098AF4(n) == 1) {
        UNLOCK();
        return -9;
    }
    t = TCB(n);
    if (t->mRecvWait.mFlags & 3) {
        UNLOCK();
        return -9;
    }
    fn_800818EC(&c, buf);
    fn_80074940(&t->mRecvWait, 0, 8);
    t->mRecvWait.mFlags |= 1;
    if (t->mRecvTimeout != 0) {
        t->mRecvTicks = t->mRecvTimeout / 100;
        if (t->mRecvTicks == 0) {
            t->mRecvTicks = 1;
        }
    }
    if (t->mFlags & 0x40) {
        t->mRecvWait.mFlags |= 8;
        r = fn_80098CC4(n, &c, len, cb);
        t->mRecvWait.mFlags &= ~8;
    } else {
        r = fn_80098CC4(n, &c, len, cb);
    }
    if (r < 0) {
        t->mRecvWait.mFlags &= ~1;
        UNLOCK();
        return r;
    }
    if (cb != 0 && (!(t->mFlags & 0x40) || !(t->mRecvWait.mFlags & 4))) {
        UNLOCK();
        return -1;
    }
    if (t->mRecvWait.mFlags & 4) {
        r = t->mRecvWait.mResult;
        UNLOCK();
        return r;
    }
    fn_8007439C(&t->mRecvWait.mQueue);
    t->mRecvWait.mFlags |= 2;
    UNLOCK();
    fn_80074548();
    LOCK();
    t->mRecvWait.mFlags &= ~2;
    r = t->mRecvWait.mResult;
    t->mRecvWait.mFlags &= ~1;
    UNLOCK();
    return r;
}

typedef void (*TcbDone)(s32 result, s32 n);

s32 fn_8009DFD8(s16 n, TcbDone cb, s16 result) {
    Tcb* t = TCB(n);
    u8 f;

    if (cb != 0 && !(t->mRecvWait.mFlags & 8)) {
        cb(result, n);
        t->mRecvWait.mResult = result;
        t->mRecvWait.mFlags &= ~1;
        t->mRecvWait.mFlags |= 4;
        t->mUserArg = 0;
    } else {
        f = t->mRecvWait.mFlags;
        if ((f & 1) && !(f & 4)) {
            if (f & 2) {
                fn_80074528(t->mRecvWait.mQueue);
            }
            t->mRecvWait.mResult = result;
            t->mRecvWait.mFlags &= ~1;
            t->mRecvWait.mFlags |= 4;
            t->mUserArg = 0;
        }
    }
    return 0;
}

s16 fn_80098DE0(s16 n, IoList* list, u32 cb, s32 a);

s16 tcp_send(s32 h, u32 cb, s8 count, UserPiece* pieces) {
    s16 n;
    s16 r;
    Tcb* t;
    IoList* list;
    UserPiece* p;
    IoVec* v;

    if (count > 3) {
        return -2;
    }
    if (h & 0xC00) {
        return -4;
    }
    n = h & ~0xC00;
    LOCK();
    if (fn_8009A268(n) < 0) {
        UNLOCK();
        return -4;
    }
    r = fn_80098AF4(n);
    if (r == -1 || r == 1) {
        UNLOCK();
        return -9;
    }
    t = TCB(n);
    if ((t->mSendWait.mFlags & 3) || t->mCloseWait.mCount != 0) {
        UNLOCK();
        return -9;
    }
    list = fn_80081C44();
    if (list == 0) {
        UNLOCK();
        return -0x101;
    }
    list->mCount = (u16)count;
    list->unk8 = 0;
    p = pieces + count;
    v = &list->mVecs[0];
    while ((u16)count != 0) {
        p--;
        count--;
        if (p->mLen < 0) {
            fn_80081BF8(list);
            UNLOCK();
            return -2;
        }
        fn_800818EC(&v->mCur, p->mAddr);
        v->mLen = p->mLen;
        list->unk8 += v->mLen;
        v++;
    }
    if (list->unk8 == 0) {
        fn_80081BF8(list);
        UNLOCK();
        return -2;
    }
    fn_80074940(&t->mSendWait, 0, 8);
    t->mSendWait.mFlags |= 1;
    if (t->mSendTimeout != 0) {
        t->mSendTicks = t->mSendTimeout / 100;
        if (t->mSendTicks == 0) {
            t->mSendTicks = 1;
        }
    }
    if (t->mFlags & 0x40) {
        t->mSendWait.mFlags |= 8;
        r = fn_80098DE0(n, list, cb, 0);
        t->mSendWait.mFlags &= ~8;
    } else {
        r = fn_80098DE0(n, list, cb, 0);
    }
    fn_80081BF8(list);
    if (r < 0) {
        t->mSendWait.mFlags &= ~1;
        UNLOCK();
        return r;
    }
    if (cb != 0 && (!(t->mFlags & 0x40) || !(t->mSendWait.mFlags & 4))) {
        UNLOCK();
        return -1;
    }
    if (t->mSendWait.mFlags & 4) {
        r = t->mSendWait.mResult;
        UNLOCK();
        return r;
    }
    fn_8007439C(&t->mSendWait.mQueue);
    t->mSendWait.mFlags |= 2;
    UNLOCK();
    fn_80074548();
    LOCK();
    t->mSendWait.mFlags &= ~2;
    r = t->mSendWait.mResult;
    t->mSendWait.mFlags &= ~1;
    UNLOCK();
    return r;
}

s32 fn_8009E410(s16 n, TcbDone cb, s16 result) {
    Tcb* t = TCB(n);
    u8 f;

    if (cb != 0 && !(t->mSendWait.mFlags & 8)) {
        cb(result, n);
        t->mSendWait.mResult = result;
        t->mSendWait.mFlags &= ~1;
        t->mSendWait.mFlags |= 4;
        t->m1FC = 0;
    } else {
        f = t->mSendWait.mFlags;
        if ((f & 1) && !(f & 4)) {
            if (f & 2) {
                fn_80074528(t->mSendWait.mQueue);
            }
            t->mSendWait.mResult = result;
            t->mSendWait.mFlags &= ~1;
            t->mSendWait.mFlags |= 4;
            t->m1FC = 0;
        }
    }
    return 0;
}

s32 fn_80098F0C(s32 n, s32 a, u32 b);

s32 fn_8009E4F0(s32 h, s32 a, u32 b) {

    if (h & 0xC00) {
        return -2;
    }
    h &= ~0xC00;
    if (b == 0) {
        return -2;
    }
    LOCK();
    h = fn_80098F0C(h, a, b);
    UNLOCK();
    return h;
}

s32 fn_8009919C(s32 n, s32 a, u32 b);

s32 fn_8009E58C(s32 h, s32 a, u32 b) {

    if (h & 0xC00) {
        return -2;
    }
    h &= ~0xC00;
    if (b == 0) {
        return -2;
    }
    LOCK();
    h = fn_8009919C(h, a, b);
    UNLOCK();
    return h;
}

s32 fn_800993A4(s32 n, s32 a, s32 b, s32 c, s32 d);

s32 fn_8009E628(s32 h, s32 a, s32 b, s32 c, s32 d) {
    s32 r;

    if (h & 0xC00) {
        return -4;
    }
    h &= ~0xC00;
    LOCK();
    if (fn_8009A268(h) < 0) {
        UNLOCK();
        return -4;
    }
    r = fn_800993A4(h, a, b, c, d);
    UNLOCK();
    return r;
}

s32 fn_800994B4(s32 n, s32 a, s32 b, s32 c, s32 d);

s32 fn_8009E6CC(s32 h, s32 a, s32 b, s32 c, s32 d) {
    s32 r;

    if (h & 0xC00) {
        return -4;
    }
    h &= ~0xC00;
    LOCK();
    if (fn_8009A268(h) < 0) {
        UNLOCK();
        return -4;
    }
    r = fn_800994B4(h, a, c, b, d);
    UNLOCK();
    return r;
}

s32 fn_800995A0(s32 n);

s32 tcp_delete(s32 h) {
    s32 r;
    s32 n;

    if (h & 0xC00) {
        return -4;
    }
    n = h & ~0xC00;
    LOCK();
    r = fn_800995A0(n);
    UNLOCK();
    return r;
}

s16 fn_8009976C(s16 n);

s16 tcp_abort(s32 h) {
    s16 n;
    s16 state;
    s16 r;
    Tcb* t;

    if (h & 0xC00) {
        return -4;
    }
    n = h & ~0xC00;
    LOCK();
    if (fn_8009A268(n) < 0) {
        UNLOCK();
        return -4;
    }
    if (fn_80098AF4(n) == -1) {
        UNLOCK();
        return -9;
    }
    t = TCB(n);
    if ((t->mRecvWait.mFlags & 3) || (t->mSendWait.mFlags & 3) || (t->mAcceptWait.mFlags & 3) ||
        t->mCloseWait.mCount != 0) {
        UNLOCK();
        return -9;
    }
    state = fn_80098AF4(n);
    r = fn_8009976C(n);
    if (r == 0) {
        r = state;
    }
    UNLOCK();
    return r;
}

void fn_80099BAC(s16 n);
s16 fn_80099C00(s16 n, u32 cb, s32 a);

s16 tcp_accept(s32 h, u32 cb, s32 a) {
    s16 n;
    s16 r;
    Tcb* t;

    if (h & 0xC00) {
        return -4;
    }
    n = h & ~0xC00;
    LOCK();
    if (fn_8009A268(n) < 0) {
        UNLOCK();
        return -4;
    }
    if (fn_80098AF4(n) != 1) {
        UNLOCK();
        return -9;
    }
    t = TCB(n);
    if (t->mAcceptWait.mFlags & 3) {
        UNLOCK();
        return -9;
    }
    fn_80074940(&t->mAcceptWait, 0, 8);
    t->mAcceptWait.mFlags |= 1;
    if (t->mAcceptTimeout != 0) {
        t->mAcceptTicks = t->mAcceptTimeout / 100;
        if (t->mAcceptTicks == 0) {
            t->mAcceptTicks = 1;
        }
    }
    if (t->mFlags & 0x40) {
        t->mAcceptWait.mFlags |= 8;
        r = fn_80099C00(n, cb, a);
        t->mAcceptWait.mFlags &= ~8;
    } else {
        r = fn_80099C00(n, cb, a);
    }
    if (r < 0) {
        UNLOCK();
        return r;
    }
    if (cb != 0 && (!(t->mFlags & 0x40) || !(t->mAcceptWait.mFlags & 4))) {
        UNLOCK();
        return -1;
    }
    if (t->mAcceptWait.mFlags & 4) {
        r = t->mAcceptWait.mResult;
        if (r >= 0) {
            fn_80099BAC(r);
        }
        t->m2C8 = 0;
        UNLOCK();
        return r;
    }
    fn_8007439C(&t->mAcceptWait.mQueue);
    t->mAcceptWait.mFlags |= 2;
    UNLOCK();
    fn_80074548();
    LOCK();
    t->mAcceptWait.mFlags &= ~2;
    r = t->mAcceptWait.mResult;
    if (r >= 0) {
        fn_80099BAC(r);
        t->m2C8 = 0;
    }
    UNLOCK();
    return r;
}

s32 fn_8009EB78(s16 n, TcbCallback cb, s16 result, s32 a, s32 unused, s32 b) {
    Tcb* t = TCB(n);
    s16 r;

    if (cb != 0 && !(t->mAcceptWait.mFlags & 8)) {
        if (result >= 0) {
            r = result;
            fn_80099BAC(result);
        } else {
            r = result;
        }
        cb(r, n, a, b);
        t->m2C8 = 0;
    } else {
        t->mAcceptWait.mResult = result;
        if (t->mAcceptWait.mFlags & 2) {
            fn_80074528(t->mAcceptWait.mQueue);
        }
    }
    t->mAcceptWait.mFlags &= ~1;
    t->mAcceptWait.mFlags |= 4;
    return 0;
}

/* A connection's TCP options (3 bytes) and timeouts (0xC bytes). */
typedef struct TcpOpts {
    u8 b[3];
} TcpOpts;

typedef struct TcpTimeouts {
    u32 mRecv;
    u32 mSend;
    u32 mAccept;
} TcpTimeouts;

void fn_80099818(s32 n, void* opts, void* timeouts);
s32 fn_80099878(s32 n, AveAddr* addr, s32 a, s32 b);

s32 tcp_listen(s32 h, AveAddr* addr, s32 a, s32 b, TcpOpts* opts, TcpTimeouts* timeouts) {
    AveAddr none;
    TcpOpts noOpts;
    TcpTimeouts noTimeouts;

    if (h & 0xC00) {
        return -4;
    }
    h &= ~0xC00;
    if (addr == 0) {
        fn_80074940(&none, 0, 0x14);
        addr = &none;
    }
    if (opts == 0) {
        fn_80074940(&noOpts, 0, 3);
        opts = &noOpts;
    }
    if (timeouts == 0) {
        fn_80074940(&noTimeouts, 0, 0xC);
        timeouts = &noTimeouts;
    }
    LOCK();
    if (fn_8009A268(h) < 0) {
        UNLOCK();
        return -4;
    }
    if (fn_80098AF4(h) != 0) {
        UNLOCK();
        return -9;
    }
    fn_80099818(h, opts, timeouts);
    h = fn_80099878(h, addr, a, b);
    UNLOCK();
    return h;
}

s32 fn_80099968(s32 n, AveAddr* addr, s32 a);

s32 tcp_connect(s32 h, AveAddr* addr, s32 a, AveAddr* opts) {
    u32 none[4];
    u32 noTimeouts[4];
    s32 r;
    void* o;
    void* tm;

    if (h & 0xC00) {
        return -4;
    }
    h &= ~0xC00;
    if (addr == 0) {
        return -2;
    }
    if (addr->mFamily == 0) {
        return -2;
    }
    fn_80074940(none, 0, 0x10);
    if (opts != 0 && opts->mFamily != 0) {
        if (opts->mFamily != addr->mFamily) {
            return -2;
        }
    } else {
        opts = (AveAddr*)none;
    }
    switch (addr->mFamily) {
    case 4:
        o = opts->mAddr;
        tm = noTimeouts;
        break;
    case 6:
        o = noTimeouts;
        tm = opts->mAddr;
        break;
    case 5:
    default:
        return -2;
    }
    LOCK();
    if (fn_8009A268(h) < 0) {
        UNLOCK();
        return -4;
    }
    if (fn_80098AF4(h) != 0) {
        UNLOCK();
        return -9;
    }
    fn_80099818(h, o, tm);
    r = fn_80099968(h, addr, a);
    UNLOCK();
    return r;
}

s32 fn_80099D1C(s32 n, AveAddr* addr, s32 a);

s32 tcp_bind(s32 h, AveAddr* addr, s32 a) {
    AveAddr none;

    if (h & 0xC00) {
        return -4;
    }
    h &= ~0xC00;
    if (addr == 0) {
        fn_80074940(&none, 0, 0x14);
        addr = &none;
    }
    LOCK();
    if (fn_8009A268(h) < 0) {
        UNLOCK();
        return -4;
    }
    if (fn_80098AF4(h) != 0) {
        UNLOCK();
        return -9;
    }
    h = fn_80099D1C(h, addr, a);
    UNLOCK();
    return h;
}

s32 fn_80099EB8(void);

s32 tcp_create(void) {
    s32 r;

    LOCK();
    r = fn_80099EB8();
    UNLOCK();
    return r;
}

typedef void (*SockEvent)(s32 h, s32 event);

/* A socket event: hands it to the callback with the handle's kind; a TCP
 * connection being reset (4, 10, 11) first fails its waiting send and
 * receive with -5. */
void fn_8009F018(s16 n, SockEvent cb, s16 kind, s16 event) {
    Tcb* t;

    switch (kind) {
    case 1:
        n |= 0x800;
        break;
    case 6:
        n |= 0xC00;
        break;
    case 2:
        n |= 0x400;
        break;
    case 3:
        if (fn_8009A268(n) < 0) {
            return;
        }
        t = TCB(n);
        if ((u16)(event - 10) <= 1 || event == 4) {
            if (t->mSendWait.mFlags & 2) {
                t->mSendWait.mResult = -5;
                t->mSendWait.mFlags &= ~1;
                fn_80074528(t->mSendWait.mQueue);
            }
            if (t->mRecvWait.mFlags & 2) {
                t->mRecvWait.mResult = -5;
                t->mRecvWait.mFlags &= ~1;
                fn_80074528(t->mRecvWait.mQueue);
            }
        }
        break;
    default:
        return;
    }
    if (cb != 0) {
        cb(n, event);
    }
}

s16 fn_8008A538(s16 n, BufCursor* c, s32 a, s32 b);
s16 fn_8008D508(s16 n, BufCursor* c, s32 a, s32 b);

s16 if_up(s16 n, s32 buf, s32 size, s32 b) {
    BufCursor c;
    s16 r4;
    s16 r6;
    s16 count;

    if (n < 0) {
        return -2;
    }
    count = 0;
    LOCK();
    fn_800818EC(&c, buf);
    r4 = fn_8008A538(n, &c, size, b);
    if (r4 > 0) {
        count = r4;
        size -= r4 * 0x1C;
    }
    r6 = fn_8008D508(n, &c, size, b);
    if (r6 > 0) {
        count += r6;
    }
    UNLOCK();
    if (count == 0) {
        if (r4 < r6) {
            return r4;
        }
        return r6;
    }
    return count;
}

s16 fn_8008A6CC(s16 n);
s16 fn_8008D6C0(s16 n);

s16 if_down(s16 n, s32 family) {
    s16 r;
    s16 e;
    int level;

    if (n < 0) {
        return -2;
    }
    LOCK();
    level = OSDisableInterrupts();
    switch (family) {
    case 0:
        r = 0;
        e = fn_8008A6CC(n);
        if (e < 0) {
            r = e;
        }
        e = fn_8008D6C0(n);
        if (e < 0) {
            r = e;
        }
        break;
    case 4:
        r = fn_8008A6CC(n);
        break;
    case 6:
        r = fn_8008D6C0(n);
        break;
    default:
        r = -2;
        break;
    }
    OSRestoreInterrupts(level);
    UNLOCK();
    return r;
}

/* An interface's configuration. */
typedef struct IfConfig {
    /* 0x00 */ s32 mFamily;
    /* 0x04 */ s32 m4;
    /* 0x08 */ s32 m8;
    /* 0x0C */ s32 mC;
    /* 0x10 */ u8 unk10[4];
    /* 0x14 */ s16 mPrefix;
    /* 0x16 */ s16 m16;
    /* 0x18 */ s32 m18;
} IfConfig;

s32 fn_8008A980(s32 a, s32 b, s32 c, s16 n);
s32 fn_8008E154(void* addr, s16 a, s16 n, s32 b);

s32 if_config(s16 n, IfConfig* cfg) {
    s32 r;
    int level;

    if (n < 0) {
        return -2;
    }
    LOCK();
    level = OSDisableInterrupts();
    switch (cfg->mFamily) {
    case 4:
        r = fn_8008A980(cfg->m4, cfg->m8, cfg->mC, n);
        break;
    case 6:
        if (cfg->mPrefix < 0 || cfg->mPrefix > 0x80) {
            r = -2;
        } else {
            r = fn_8008E154(&cfg->m4, cfg->m16, n, cfg->m18);
        }
        break;
    case 5:
    default:
        r = -2;
        break;
    }
    OSRestoreInterrupts(level);
    UNLOCK();
    return r;
}

s32 fn_8009F444(s32 a, s32 b, s32 c, s32 (*cb)(void)) {
    s32 r;

    r = 0;
    if (cb != 0) {
        r = cb();
    }
    return r;
}

/* AVE-TCP: unk_8009A948 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))


s32 fn_800818FC();
s32 fn_8009DCDC();
s32 fn_8009DFD8();
s32 fn_8009E410();

s32 fn_8009A948(IoList *list, u16 off, Tcb *t);
void fn_8009ADB0(Tcb *t);
s32 fn_8009B058(IoList *list, u16 off, Tcb *t, struct TcpSeqHdr *seg);
void fn_8009B4E4(u8 *arg0, s16 arg1, s32 arg2, s32 arg3);
void fn_8009B588(u8 *arg0);
void fn_8009B618(u8 *arg0);
s32 fn_8009B73C(u32 arg0, u8 *arg1);
s32 fn_8009BB54(u32 off, u32 len, IoList* out, Tcb* t);
s32 fn_8009C314(s32 arg0, u8 *arg1, s32 arg2);

/* After the user's buffer was filled: a connection that is closing gets
 * a second callback saying so (-7). */
static inline void TcpUserClosing(Tcb *t, s16 id) {
    switch (t->mState) {
    case 0:
    case 5:
    case 7:
    case 8:
    case 10:
        t->mBusy = 0;
        fn_8009DFD8(id, t->mUserArg, -7);
        break;
    }
}

/* Takes in a segment's data (list, from byte off of its second piece on):
 * straight into the user's waiting buffer while there is one, the rest
 * into the receive ring. */
s32 fn_8009A948(IoList *list, u16 off, Tcb *t) {
    BufCursor dst;
    BufCursor src;
    s16 id = TCB_INDEX(t);
    u32 skip;
    s16 i;
    u32 n;
    u32 len;
    u32 room;

    if (!((t->mFlags2 >> 6) & 1)) {
        n = list->mCount;
        skip = 0;
        for (i = 1; i < n; i++) {
            if ((u16)list->mVecs[i].mLen > off) {
                skip = off;
                break;
            }
            off -= list->mVecs[i].mLen;
        }
        if (i == n) {
            return 0;
        }
        if (t->mBusy != 0) {
            fn_80074960(&dst, &t->mUserPos, 8);
            while (i < list->mCount) {
                fn_80074960(&src, &list->mVecs[i].mCur, 8);
                if (skip != 0) {
                    fn_800817EC(&src, skip);
                }
                len = list->mVecs[i].mLen - skip;
                if ((room = t->mUserLen - t->mUserGot) >= len) {
                    room = len;
                    fn_8008190C(&dst, &src, room);
                    t->mUserGot += room;
                    t->mRecvRead += room;
                    if (t->mRecvRead >= t->mRecvSize) {
                        t->mRecvRead -= t->mRecvSize;
                    }
                    t->mRecvWrite += room;
                    if (t->mRecvWrite >= t->mRecvSize) {
                        t->mRecvWrite -= t->mRecvSize;
                    }
                    fn_800817EC(&dst, room);
                    skip = 0;
                    i++;
                } else {
                    fn_8008190C(&dst, &src, room);
                    t->mUserGot += room;
                    t->mRecvRead += room;
                    if (t->mRecvRead >= t->mRecvSize) {
                        t->mRecvRead -= t->mRecvSize;
                    }
                    t->mRecvWrite += room;
                    if (t->mRecvWrite >= t->mRecvSize) {
                        t->mRecvWrite -= t->mRecvSize;
                    }
                    skip += room;
                }
                if (t->mUserLen == t->mUserGot) {
                    t->mBusy = 0;
                    fn_8009DFD8(id, t->mUserArg, (s16)t->mUserGot);
                    if (t->mBusy == 0) {
                        goto ring;
                    }
                    fn_80074960(&dst, &t->mUserPos, 8);
                    if (i >= list->mCount) {
                        TcpUserClosing(t, id);
                        goto done;
                    }
                }
            }
            t->mBusy = 0;
            fn_8009DFD8(id, t->mUserArg, (s16)t->mUserGot);
            if (t->mBusy != 0) {
                TcpUserClosing(t, id);
            }
        } else {
        ring:
            fn_80074960(&dst, &t->mRecvBuf, 8);
            fn_800817EC(&dst, t->mRecvWrite);
            for (; i < list->mCount; i++) {
                fn_80074960(&src, &list->mVecs[i].mCur, 8);
                if (skip != 0) {
                    fn_800817EC(&src, skip);
                }
                len = list->mVecs[i].mLen - skip;
                room = t->mRecvSize - t->mRecvCount;
                if (len > room) {
                    len = room;
                }
                t->mRecvCount += len;
                if (t->mRecvWrite + len >= t->mRecvSize) {
                    fn_8008190C(&dst, &src, t->mRecvSize - t->mRecvWrite);
                    fn_80074960(&dst, &t->mRecvBuf, 8);
                    fn_800817EC(&src, t->mRecvSize - t->mRecvWrite);
                    room = t->mRecvSize - t->mRecvWrite;
                    t->mRecvWrite = 0;
                    len -= room;
                }
                if (len != 0) {
                    fn_8008190C(&dst, &src, len);
                    t->mRecvWrite += len;
                    fn_800817EC(&dst, len);
                }
                skip = 0;
            }
        }
    done:
        fn_8009ADB0(t);
        return 0;
    }
    return -1;
}

/* Takes the out-of-order ranges the expected sequence number has reached
 * into the ring, and drops them from the list. */
void fn_8009ADB0(Tcb *t) {
    s16 last = t->mOooCount;
    s16 i;
    s16 n;
    s16 k;
    s32 d;
    s32 unused; /* the original left one: it sizes the frame */

    if (last != -1) {
        for (i = 0; i <= last; i++) {
            if ((s32)(t->mRcvNext - t->mOoo[i].mEnd) < 0) {
                break;
            }
        }
        if (i <= last && (s32)(t->mRcvNext - t->mOoo[i].mStart) >= 0) {
            d = t->mOoo[i].mEnd - t->mRcvNext;
            t->mRecvWrite += d;
            if (t->mRecvWrite >= t->mRecvSize) {
                t->mRecvWrite -= t->mRecvSize;
            }
            n = i + 1;
            t->mRecvCount += d;
            t->mRcvNext = t->mOoo[i].mEnd;
        } else {
            n = i;
        }
        fn_8009B588((u8 *)t);
        if (n > 0) {
            t->mOooCount -= n;
            for (k = 0; k < n; k++) {
                t->mOooBytes -= t->mOoo[k].mEnd - t->mOoo[k].mStart;
            }
            for (k = 0; k <= t->mOooCount; k++) {
                t->mOoo[k] = t->mOoo[k + n];
            }
            if (t->mOooCount == -1) {
                t->mOooLast = -1;
                return;
            }
            t->mOooLast = 0;
        }
    }
}

/* The start of a TCP header, as the receive path passes it. */
typedef struct TcpSeqHdr {
    u16 mSrcPort;
    u16 mDstPort;
    s32 mSeq;
} TcpSeqHdr;

/* Drops out-of-order range k. */
static inline void TcpOooRemove(Tcb *t, s16 k) {
    s16 j;

    if (k >= 0 && t->mOooCount >= 0 && k <= t->mOooCount) {
        t->mOooBytes -= t->mOoo[k].mEnd - t->mOoo[k].mStart;
        for (j = k; j < t->mOooCount; j++) {
            t->mOoo[j] = t->mOoo[j + 1];
        }
        t->mOooCount--;
    }
}

/* Takes in a segment that arrived ahead of the expected sequence number:
 * its data goes into the ring at its place, and its range into the
 * out-of-order list (merged with its neighbours). */
s32 fn_8009B058(IoList *list, u16 off, Tcb *t, TcpSeqHdr *seg) {
    BufCursor dst;
    BufCursor src;
    u32 skip;
    s32 total;
    s32 gap;
    u32 size;
    u32 n;
    u32 i;
    u32 pos;
    u32 room;
    s16 last;
    s32 start;
    s32 end;
    s32 d;
    s16 k;
    TcbRange *r;

    if (!((t->mFlags2 >> 6) & 1)) {
        skip = 0;
        total = 0;
        gap = seg->mSeq - t->mRcvNext;
        if (gap <= 0) {
            return 0;
        }
        size = t->mRecvSize;
        if (gap + (list->unk8 - off) > size - t->mRecvCount) {
            return 0;
        }
        n = list->mCount;
        for (i = 0; i < n; i++) {
            if ((u16)list->mVecs[i].mLen > off) {
                skip = off;
                break;
            }
            off -= list->mVecs[i].mLen;
        }
        if (i == n) {
            return 0;
        }
        pos = t->mRecvWrite + gap;
        if (pos > size) {
            pos -= size;
        }
        fn_80074960(&dst, &t->mRecvBuf, 8);
        fn_800817EC(&dst, pos);
        for (; i < list->mCount; i++) {
            fn_80074960(&src, &list->mVecs[i].mCur, 8);
            if (skip != 0) {
                fn_800817EC(&src, skip);
            }
            skip = list->mVecs[i].mLen - skip;
            room = t->mRecvSize - t->mRecvCount;
            if (skip > room) {
                skip = room;
            }
            total += skip;
            if (pos + skip >= t->mRecvSize) {
                fn_8008190C(&dst, &src, t->mRecvSize - pos);
                fn_80074960(&dst, &t->mRecvBuf, 8);
                fn_800817EC(&src, t->mRecvSize - pos);
                skip -= t->mRecvSize - pos;
            }
            if (skip != 0) {
                fn_8008190C(&dst, &src, skip);
                fn_800817EC(&dst, (s16)skip);
            }
            skip = 0;
        }
        last = t->mOooCount;
        start = seg->mSeq;
        end = start + total;
        if (last == -1) {
            fn_8009B4E4((u8 *)t, 0, start, end);
            t->mOooLast = 0;
        } else {
            if ((s32)(start - t->mOoo[0].mStart) <= 0) {
                fn_8009B4E4((u8 *)t, 0, start, end);
                k = 0;
                goto merge;
            }
            for (k = 1; k <= last; k++) {
                if ((s32)(start - t->mOoo[k].mStart) <= 0) {
                    r = &t->mOoo[k - 1];
                    if ((s32)(start - r->mEnd) <= 0) {
                        d = end - r->mEnd;
                        if (d < 0) {
                            goto done;
                        }
                        k--;
                        t->mOooBytes += d;
                        r->mEnd = end;
                    } else {
                        fn_8009B4E4((u8 *)t, k, start, end);
                    }
                    break;
                }
            }
            if (k == t->mOooCount + 1) {
                r = &t->mOoo[k - 1];
                if ((s32)(start - r->mEnd) <= 0) {
                    d = end - r->mEnd;
                    if (d < 0) {
                        goto done;
                    }
                    k--;
                    t->mOooBytes += d;
                    r->mEnd = end;
                } else {
                    fn_8009B4E4((u8 *)t, k, start, end);
                }
            }
        merge:
            t->mOooLast = k;
            while (k + 1 <= t->mOooCount) {
                if ((s32)(t->mOoo[k].mEnd - t->mOoo[k + 1].mStart) < 0) {
                    break;
                }
                if ((s32)(t->mOoo[k].mEnd - t->mOoo[k + 1].mEnd) >= 0) {
                    TcpOooRemove(t, k + 1);
                } else {
                    t->mOooBytes += t->mOoo[k + 1].mEnd - t->mOoo[k].mEnd;
                    t->mOoo[k].mEnd = t->mOoo[k + 1].mEnd;
                    TcpOooRemove(t, k + 1);
                }
            }
        }
    done:
        fn_8009B618((u8 *)t);
        return 0;
    }
    return -1;
}

void fn_8009B4E4(u8 *arg0, s16 arg1, s32 arg2, s32 arg3) {
    Tcb *t;
    s16 i;

    t = (Tcb *) arg0;
    if (arg1 < 0) {
        return;
    }
    if (arg1 > t->mOooCount + 1) {
        return;
    }
    if (arg1 > 0x1F) {
        return;
    }
    if (t->mOooCount >= 0x1F) {
        t->mOooCount = 0x1E;
    }
    for (i = t->mOooCount; i >= arg1; i--) {
        t->mOoo[i + 1] = t->mOoo[i];
    }
    t->mOoo[arg1].mStart = arg2;
    t->mOoo[arg1].mEnd = arg3;
    t->mOooCount++;
    t->mOooBytes += arg3 - arg2;
}

void fn_8009B588(u8 *arg0) {
    Tcb *t;
    s16 i;
    s16 j;

    t = (Tcb *) arg0;
    i = 0;
    while (i < 5) {
        if (t->mSack[i].mStart == t->mSack[i].mEnd) {
            return;
        }
        if ((s32) (t->mSack[i].mEnd - t->mRcvNext) <= 0) {
            for (j = i; j < 4; j++) {
                t->mSack[j] = t->mSack[j + 1];
            }
            t->mSack[4].mStart = 0;
            t->mSack[4].mEnd = 0;
        } else {
            i++;
        }
    }
}

void fn_8009B618(u8 *arg0) {
    Tcb *t;
    u32 start;
    u32 end;
    s16 i;
    s16 j;
    s16 k;

    t = (Tcb *) arg0;
    if (t->mOooLast == -1) {
        return;
    }
    start = t->mOoo[t->mOooLast].mStart;
    end = t->mOoo[t->mOooLast].mEnd;
    for (i = 4; i > 0; i--) {
        t->mSack[i] = t->mSack[i - 1];
    }
    t->mSack[0].mStart = start;
    t->mSack[0].mEnd = end;
    for (i = 4; i > 0; i--) {
        if (t->mSack[i].mStart == t->mSack[i].mEnd) {
            continue;
        }
        for (j = i - 1; j >= 0; j--) {
            if ((s32) (t->mSack[i].mStart - t->mSack[j].mStart) >= 0 &&
                (s32) (t->mSack[i].mEnd - t->mSack[j].mEnd) <= 0) {
                for (k = i; k < 5; k++) {
                    t->mSack[k] = t->mSack[k + 1];
                }
                t->mSack[4].mStart = 0;
                t->mSack[4].mEnd = 0;
                break;
            }
        }
    }
}

s32 fn_8009B73C(u32 arg0, u8 *arg1) {
    u8 sp3E[0x4];
    s16 sp3C;
    s32 sp34;
    s8 sp30;
    s32 sp2C;
    s8 sp20;
    s32 sp1C;
    s32 sp14;
    u8 * var_r27;
    u8 * var_r29;
    s16 temp_r0_4;
    s16 temp_r27_2;
    u32 temp_r31;
    s16 temp_r3_3;
    s16 var_r30_2;
    s16 var_r30_3;
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r29;
    s32 temp_r3;
    u32 temp_r0_2;
    u32 temp_r27;
    u32 temp_r3_2;
    u32 temp_r4;
    u32 temp_r6;
    u32 var_r30;
    u32 var_r3;

    temp_r31 = TCB_INDEX((Tcb *) arg1);
    if ((u32) (((u8) FIELD(arg1, u8 *, 0x204) >> 7U) & 1) == 1) {
        sp30 = 1;
        var_r30 = arg0;
        sp20 = 1;
        if ((arg0 != 0U) && ((u32) FIELD(arg1, u32 *, 0x20) != 0U)) {
            fn_800818FC(&sp1C, &sp34);
            fn_80074960(&sp2C, arg1 + 0x10, 8);
            temp_r0 = FIELD(arg1, s32 *, 0x24);
            if (temp_r0 != 0) {
                fn_800817EC((BufCursor*)((u8*)&sp2C), (u32)(temp_r0 * 0x10));
            }
            fn_8008190C((BufCursor*)((u8*)&sp1C), (BufCursor*)((u8*)&sp2C), (u32)(0x10U));
loop_14:
            if (((u32) sp3C <= var_r30) && ((u32) FIELD(arg1, u32 *, 0x20) != 0U)) {
                FIELD(arg1, u32 *, 0x20) = (u32) (FIELD(arg1, u32 *, 0x20) - 1);
                var_r30 -= sp3C;
                FIELD(arg1, u32 *, 0x34) -= sp3C;
                temp_r3 = FIELD(arg1, s32 *, 0x24);
                if ((u32) temp_r3 < 0x40U) {
                    FIELD(arg1, s32 *, 0x24) = (s32) (temp_r3 + 1);
                } else {
                    FIELD(arg1, s32 *, 0x24) = 0;
                }
                if ((u32) FIELD(arg1, u32 *, 0x20) == 0U) {
                    FIELD(arg1, s32 *, 0x28) = 0;
                    FIELD(arg1, s32 *, 0x24) = 0;
                    FIELD(arg1, u8 *, 0x204) &= ~0x80;
                }
                fn_8009DCDC(temp_r31, (*(u16 *)(sp3E + 0x2)), 0, &sp34);
                temp_r29 = FIELD(arg1, s32 *, 0x24);
                fn_80074960(&sp2C, arg1 + 0x10, 8);
                if (temp_r29 != 0) {
                    fn_800817EC((BufCursor*)((u8*)&sp2C), (u32)(temp_r29 * 0x10));
                }
                fn_8008190C((BufCursor*)((u8*)&sp1C), (BufCursor*)((u8*)&sp2C), (u32)(0x10U));
                goto loop_14;
            }
            if ((var_r30 != 0U) && ((u32) FIELD(arg1, u32 *, 0x20) != 0U)) {
                FIELD(arg1, u32 *, 0x34) -= var_r30;
                sp3C -= (s16) var_r30;
                (*(s16 *)sp3E) += (s16) var_r30;
                fn_8008190C((BufCursor*)&sp2C, (BufCursor*)&sp1C, 0x10U);
            }
        }
        return 0;
    }
    if (arg0 != 0U) {
        temp_r0_2 = FIELD(arg1, u32 *, 0x20);
        if (arg0 <= temp_r0_2) {
            FIELD(arg1, u32 *, 0x20) = (u32) (temp_r0_2 - arg0);
            FIELD(arg1, s32 *, 0x24) += arg0;
            temp_r0_3 = FIELD(arg1, s32 *, 0x24);
            temp_r3_2 = FIELD(arg1, u32 *, 0x530);
            if ((u32) temp_r0_3 >= temp_r3_2) {
                FIELD(arg1, s32 *, 0x24) = (s32) (temp_r0_3 - temp_r3_2);
            }
        } else {
            FIELD(arg1, u32 *, 0x20) = 0U;
            var_r3 = arg0 - temp_r0_2;
            var_r27 = arg1 + 0x38;
            var_r30_2 = 0;
            FIELD(arg1, s32 *, 0x24) = (s32) FIELD(arg1, s32 *, 0x28);
            FIELD(arg1, u32 *, 0x34) -= var_r3;
loop_29:
            if (((u32) var_r30_2 < (u32) FIELD(arg1, u32 *, 0x30)) && (var_r3 != 0)) {
                temp_r0_4 = *var_r27;
                if (var_r3 >= (u32) temp_r0_4) {
                    *var_r27 = 0;
                    var_r3 -= temp_r0_4;
                } else {
                    *var_r27 = temp_r0_4 - var_r3;
                    fn_800817EC((BufCursor*)(var_r27 + 4), (u32)(var_r3));
                    var_r3 = 0;
                }
                var_r27 += 0xC;
                var_r30_2 += 1;
                goto loop_29;
            }
        }
    }
    temp_r4 = FIELD(arg1, u32 *, 0x34);
    if ((temp_r4 != 0U) && (temp_r4 <= (u32) (FIELD(arg1, u32 *, 0x530) - FIELD(arg1, u32 *, 0x20)))) {
        fn_80074960(&sp14, arg1 + 0x10, 8);
        fn_800817EC((BufCursor*)((u8*)&sp14), (u32) FIELD(arg1, s32 *, 0x28));
        var_r29 = arg1 + 0x38;
        var_r30_3 = 0;
loop_39:
        if ((u32) var_r30_3 < (u32) FIELD(arg1, u32 *, 0x30)) {
            temp_r3_3 = *var_r29;
            if (temp_r3_3 > 0) {
                FIELD(arg1, u32 *, 0x20) += temp_r3_3;
                temp_r27 = FIELD(arg1, u32 *, 0x530) - FIELD(arg1, s32 *, 0x28);
                if ((u32) *var_r29 > temp_r27) {
                    fn_8008190C((BufCursor*)((u8*)&sp14), (BufCursor*)(var_r29 + 4), (u32)(temp_r27));
                    fn_800817EC((BufCursor*)(var_r29 + 4), (u32)(temp_r27));
                    *var_r29 -= temp_r27;
                    temp_r6 = FIELD(arg1, u32 *, 0x34) - temp_r27;
                    FIELD(arg1, u32 *, 0x34) = temp_r6;
                    FIELD(arg1, s32 *, 0x28) = 0;
                    fn_80074960(&sp14, arg1 + 0x10, 8);
                }
                temp_r27_2 = *var_r29;
                fn_8008190C((BufCursor*)((u8*)&sp14), (BufCursor*)(var_r29 + 4), (u32) temp_r27_2);
                FIELD(arg1, s32 *, 0x28) += temp_r27_2;
                fn_800817EC((BufCursor*)((u8*)&sp14), (u32) temp_r27_2);
                FIELD(arg1, u32 *, 0x34) -= temp_r27_2;
                *var_r29 = 0;
            }
            var_r29 += 0xC;
            var_r30_3 += 1;
            goto loop_39;
        }
        if ((u32) FIELD(arg1, u32 *, 0x34) != 0U) {
            return 0;
        }
        FIELD(arg1, u32 *, 0x34) = 0U;
        FIELD(arg1, u32 *, 0x30) = 0U;
        fn_8009E410(temp_r31, FIELD(arg1, s32 *, 0x1FC), 0);
        goto block_45;
    }
    if (temp_r4 == 0U) {
        fn_8009E410(temp_r31, FIELD(arg1, s32 *, 0x1FC), 0);
    }
block_45:
    return 0;
}

/* A record of a record-mode send ring (0x10 bytes). */
typedef struct SendRec {
    /* 0x0 */ BufCursor mCur;
    /* 0x8 */ s16 mLen;
    /* 0xA */ s16 mOff;
    /* 0xC */ u8 unkC[4];
} SendRec;

/* Gathers len bytes of t's send data from off on into out's pieces: from
 * the record ring (record mode), or from the byte ring and then the user
 * segments queued after it. */
s32 fn_8009BB54(u32 off, u32 len, IoList* out, Tcb* t) {
    s32 idx;
    SendRec rec;
    BufCursor c30;
    BufCursor c28;
    BufCursor c20;
    u32 left;
    u32 pos;
    s32 start;
    s32 n;
    s32 i;
    s32 j;
    IoVec* dst;
    IoVec* src;
    s16 tmp;
    s32 seg;
    BufCursor c18;
    s32 k;
    u32 uoff;
    u32 cnt;
    IoVec* v;
    s32 first;
    IoVec* p;
    u32 got;
    s16 l;

    if ((u32)((t->mFlags2 >> 7) & 1) == 1) {
        c30.mKind = 1;
        left = len;
        c28.mKind = 1;
        c20.mKind = 1;
        if (len != 0 && t->mSendCount != 0) {
        fn_800818FC(&c20, &rec);
        idx = t->mSendRead;
        fn_80074960(&c30, &t->mSendBuf, 8);
        if (idx != 0) {
            fn_800817EC(&c30, idx << 4);
        }
        fn_8008190C(&c20, &c30, 0x10);
        if (off != 0) {
            while (rec.mLen <= off) {
                off -= rec.mLen;
                if (idx < 0x40) {
                    idx++;
                } else {
                    idx = 0;
                }
                fn_80074960(&c30, &t->mSendBuf, 8);
                if (idx != 0) {
                    fn_800817EC(&c30, idx << 4);
                }
                fn_8008190C(&c20, &c30, 0x10);
            }
            fn_80074960(&c28, &rec, 8);
            rec.mLen -= (s16)off;
            fn_800817EC(&c28, rec.mOff);
            fn_800817EC(&c28, off);
        } else {
            fn_80074960(&c28, &rec, 8);
            fn_800817EC(&c28, rec.mOff);
        }
        start = out->mCount;
        while (left != 0) {
            v = &out->mVecs[out->mCount];
            if (left >= (l = rec.mLen)) {
                out->unk8 += (v->mLen = l);
                left -= rec.mLen;
            } else {
                v->mLen = left;
                out->unk8 += left;
                left = 0;
            }
            fn_80074960(&v->mCur, &c28, 8);
            out->mCount++;
            if (left != 0) {
                if (idx < 0x40) {
                    idx++;
                } else {
                    idx = 0;
                }
                fn_80074960(&c30, &t->mSendBuf, 8);
                if (idx != 0) {
                    fn_800817EC(&c30, idx << 4);
                }
                fn_8008190C(&c20, &c30, 0x10);
                fn_80074960(&c28, &rec, 8);
            }
        }
        n = out->mCount - start;
        i = (n - 2) / 2;
        j = (n + 1) / 2;
        while (i >= 0 && j < n) {
            fn_80074960(&c18, &out->mVecs[j].mCur, 8);
            fn_80074960(&out->mVecs[j].mCur, &out->mVecs[i].mCur, 8);
            fn_80074960(&out->mVecs[i].mCur, &c18, 4);
            tmp = out->mVecs[j].mLen;
            out->mVecs[j].mLen = out->mVecs[i].mLen;
            out->mVecs[i].mLen = tmp;
            i--;
            j++;
        }
        return 0;
        }
        return -1;
    }

    cnt = t->mSendCount;
    uoff = (u16)off;
    seg = -1;
    pos = uoff + t->mSendRead;
    k = 0;
    if (off >= cnt + t->mSegBytes) {
        return -1;
    }
    if (off < cnt) {
        if (len + off <= cnt) {
            if (t->mSendRead + off < t->mSendSize) {
                if (len + (t->mSendRead + off) <= t->mSendSize) {
                    out->mCount = 1;
                    fn_80074960(&out->mVecs[0].mCur, &t->mSendBuf, 8);
                    fn_800817EC(&out->mVecs[0].mCur, pos);
                    out->mVecs[0].mLen = len;
                } else {
                    out->mCount = 2;
                    fn_80074960(&out->mVecs[0].mCur, &t->mSendBuf, 8);
                    fn_80074960(&out->mVecs[1].mCur, &t->mSendBuf, 8);
                    fn_800817EC(&out->mVecs[1].mCur, pos);
                    got = t->mSendSize - pos;
                    out->mVecs[1].mLen = got;
                    out->mVecs[0].mLen = len - got;
                }
            } else {
                out->mCount = 1;
                fn_80074960(&out->mVecs[0].mCur, &t->mSendBuf, 8);
                fn_800817EC(&out->mVecs[0].mCur, pos - t->mSendSize);
                out->mVecs[0].mLen = len;
            }
            out->unk8 = len;
            return 0;
        }
        len -= cnt - uoff;
    } else {
        off -= cnt;
        p = t->mSegs;
        for (k = 0; k < t->mSegCount; k++, p++) {
            if (off < p->mLen) {
                out->mCount = 1;
                first = k;
                uoff = (u16)off;
                fn_80074960(&out->mVecs[0].mCur, &p->mCur, 8);
                fn_800817EC(&out->mVecs[0].mCur, uoff);
                out->unk8 = len;
                out->mVecs[0].mLen = len;
                if (len + off <= p->mLen) {
                    out->unk8 = len;
                    out->mVecs[0].mLen = len;
                    return 0;
                }
                got = p->mLen - uoff;
                out->unk8 = got;
                out->mVecs[0].mLen = got;
                k++;
                while (k < t->mSegCount) {
                    i = k - first;
                    src = out->mVecs;
                    src += i - 1;
                    dst = &out->mVecs[i];
                    for (; i > 0; i--) {
                        fn_80074960(&dst->mCur, &src->mCur, 8);
                        dst->mLen = src->mLen;
                        src--;
                        dst--;
                    }
                    len -= got;
                    out->mCount++;
                    fn_80074960(&out->mVecs[0].mCur, &(++p)->mCur, 8);
                    if ((s32)len <= p->mLen) {
                        out->mVecs[0].mLen = len;
                        out->unk8 += len;
                        return 0;
                    }
                    out->mVecs[0].mLen = p->mLen;
                    k++;
                    out->unk8 += p->mLen;
                    got = p->mLen;
                }
                out->unk8 = 0;
                out->mVecs[0].mLen = 0;
                out->mVecs[1].mLen = 0;
                return 0;
            }
            off -= p->mLen;
        }
        return 0;
    }

    p = &t->mSegs[i = 0];
    for (; i < t->mSegCount; i++, p++) {
        if (len <= p->mLen) {
            out->mCount = 1;
            fn_80074960(&out->mVecs[0].mCur, &p->mCur, 8);
            out->unk8 = len;
            out->mVecs[0].mLen = len;
            k = 1;
            break;
        }
        len -= p->mLen;
    }
    v = out->mVecs;
    v += k;
    p--;
    i--;
    while (i > -1) {
        out->mCount++;
        fn_80074960(&v->mCur, &p->mCur, 8);
        k++;
        v->mLen = p->mLen;
        out->unk8 += p->mLen;
        p--;
        i--;
        v++;
    }
    v = &out->mVecs[k];
    if (seg < 0) {
        pos = uoff;
        pos += t->mSendRead;
        if (pos < t->mSendSize) {
            if (t->mSendRead + t->mSendCount <= t->mSendSize) {
                out->mCount++;
                fn_80074960(&v->mCur, &t->mSendBuf, 8);
                fn_800817EC(&v->mCur, pos);
                v->mLen = t->mSendCount - uoff;
            } else {
                out->mCount += 2;
                fn_80074960(&v->mCur, &t->mSendBuf, 8);
                fn_80074960(&v[1].mCur, &t->mSendBuf, 8);
                fn_800817EC(&v[1].mCur, pos);
                l = t->mSendSize - pos;
                v[1].mLen = l;
                v->mLen = (t->mSendCount - uoff) - l;
            }
        } else {
            out->mCount++;
            fn_80074960(&v->mCur, &t->mSendBuf, 8);
            fn_800817EC(&v->mCur, pos - t->mSendSize);
            v->mLen = t->mSendCount - uoff;
        }
        out->unk8 += t->mSendCount - uoff;
    } else {
        out->mCount++;
        fn_80074960(&v->mCur, &t->mSegs[seg].mCur, 4);
        fn_800817EC(&v->mCur, uoff);
        l = t->mSegFirstLen - uoff;
        v->mLen = l;
        out->unk8 += l;
    }
    return 0;
}

typedef struct SendPend {
    u8 pad0[0x20];
    s32 m20;
    u8 pad24[0x10];
    u32 m34;
    u8 pad38[0x1FC - 0x38];
    s32 m1FC;
    u8 pad200[4];
    u8 mFlag : 1;
    u8 mRest : 7;
} SendPend;

static inline u32 SendPendBytes(SendPend *t) {
    return t->mFlag ? t->m34 : t->m20 + t->m34;
}

s32 fn_8009C314(s32 arg0, u8 *arg1, s32 arg2) {
    SendPend *t = (SendPend *) arg1;

    if (t->mFlag == 1 && SendPendBytes(t) != 0) {
        return -1;
    }
    t->m1FC = arg2;
    fn_80074960((void*)(arg1 + 0x2C), (const void*)(arg0), (u32)(0x9C));
    t->mFlag = 0;
    return 0;
}

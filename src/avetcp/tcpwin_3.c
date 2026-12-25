/* AVE-TCP: tcpwin_3 (see docs/avetcp.md).
 * NONMATCHING: AT_TCP_PutRecvWindow and AT_TCP_GetSendWindow. */
#include "avetcp/avetcp.h"

s32 AT_VP_SetVptrLocal();
s32 AT_API_SendfNotify(s16 n, s32 cb, s16 result, void *rec);
s32 AT_API_RecvNotify(s16 n, s32 cb, s16 result);
s32 AT_API_SendNotify(s16 n, s32 cb, s16 result);

s32 AT_TCP_PutRecvWindow(IoList *list, u16 off, Tcb *t);
void AT_TCP_RecvWindowMerge(Tcb *t);
s32 AT_TCP_PutRecvWindowDisorder(IoList *list, u16 off, Tcb *t, struct TcpSeqHdr *seg);
void AT_TCP_InsertDisorder(u8 *arg0, s16 arg1, s32 arg2, s32 arg3);
void AT_TCP_UpdateSackList(u8 *arg0);
void AT_TCP_BuildSack(u8 *arg0);
s32 AT_TCP_FreeSendWindow(u32 n, Tcb *t);
s32 AT_TCP_GetSendWindow(u32 off, u32 len, IoList* out, Tcb* t);
s32 AT_TCP_PutSendWindow(s32 arg0, u8 *arg1, s32 arg2);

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
        AT_API_RecvNotify(id, t->mUserArg, -7);
        break;
    }
}

/* Takes in a segment's data (list, from byte off of its second piece on):
 * straight into the user's waiting buffer while there is one, the rest
 * into the receive ring.
 * NONMATCHING: two spots. The original tests mBusy again after the last closing
 * callback, as a loop does; a `while` whose body ends in `break` gives that code
 * (99.9%), but nothing explains such a loop, so it is not used. And
 * `n = room left` differs: the original loads mUserGot
 * to r3 and mUserLen to r4 and subtracts straight into n (r30); `n -=` loads
 * mUserLen into r30 first. `n = t->mUserLen - t->mUserGot` (as a statement, in
 * the condition, through a room local or an inline) lets the compiler merge len
 * with n or adds a copy, and moves the saved registers, whatever the types and
 * the declaration order. */
s32 AT_TCP_PutRecvWindow(IoList *list, u16 off, Tcb *t) {
    BufCursor dst;
    BufCursor src;
    u32 n;
    s16 id = TCB_INDEX(t);
    s16 i;
    u32 skip;
    u32 len;

    if (!((t->mFlags2 >> 6) & 1)) {
        skip = 0;
        for (i = 1; i < (u32)list->mCount; i++) {
            if ((u16)list->mVecs[i].mLen > off) {
                skip = off;
                break;
            }
            off -= list->mVecs[i].mLen;
        }
        if (i == (u32)list->mCount) {
            return 0;
        }
        if (t->mBusy != 0) {
            AT_memcpy(&dst, &t->mUserPos, 8);
            while (i < (u32)list->mCount) {
                AT_memcpy(&src, &list->mVecs[i].mCur, 8);
                if (skip != 0) {
                    AT_VP_IncVptr(&src, skip);
                }
                n = t->mUserLen;
                n -= t->mUserGot;
                if (n >= (len = list->mVecs[i].mLen - skip)) {
                    n = len;
                    AT_VP_Vmemcpy(&dst, &src, n);
                    t->mUserGot += n;
                    t->mRecvRead += n;
                    if (t->mRecvRead >= t->mRecvSize) {
                        t->mRecvRead -= t->mRecvSize;
                    }
                    t->mRecvWrite += n;
                    if (t->mRecvWrite >= t->mRecvSize) {
                        t->mRecvWrite -= t->mRecvSize;
                    }
                    AT_VP_IncVptr(&dst, n);
                    skip = 0;
                    i++;
                } else {
                    AT_VP_Vmemcpy(&dst, &src, n);
                    t->mUserGot += n;
                    t->mRecvRead += n;
                    if (t->mRecvRead >= t->mRecvSize) {
                        t->mRecvRead -= t->mRecvSize;
                    }
                    t->mRecvWrite += n;
                    if (t->mRecvWrite >= t->mRecvSize) {
                        t->mRecvWrite -= t->mRecvSize;
                    }
                    skip += n;
                }
                if (t->mUserLen == t->mUserGot) {
                    t->mBusy = 0;
                    AT_API_RecvNotify(id, t->mUserArg, (s16)t->mUserGot);
                    if (t->mBusy == 0) {
                        goto ring;
                    }
                    AT_memcpy(&dst, &t->mUserPos, 8);
                    if (i >= (u32)list->mCount) {
                        TcpUserClosing(t, id);
                        goto done;
                    }
                }
            }
            t->mBusy = 0;
            AT_API_RecvNotify(id, t->mUserArg, (s16)t->mUserGot);
            if (t->mBusy != 0) {
                TcpUserClosing(t, id);
            }
        } else {
        ring:
            AT_memcpy(&dst, &t->mRecvBuf, 8);
            AT_VP_IncVptr(&dst, t->mRecvWrite);
            for (; i < (u32)list->mCount; i++) {
                AT_memcpy(&src, &list->mVecs[i].mCur, 8);
                if (skip != 0) {
                    AT_VP_IncVptr(&src, skip);
                }
                n = list->mVecs[i].mLen - skip;
                if (n > t->mRecvSize - t->mRecvCount) {
                    n = t->mRecvSize - t->mRecvCount;
                }
                t->mRecvCount += n;
                if (t->mRecvWrite + n >= t->mRecvSize) {
                    AT_VP_Vmemcpy(&dst, &src, t->mRecvSize - t->mRecvWrite);
                    AT_memcpy(&dst, &t->mRecvBuf, 8);
                    AT_VP_IncVptr(&src, t->mRecvSize - t->mRecvWrite);
                    n -= t->mRecvSize - t->mRecvWrite;
                    t->mRecvWrite = 0;
                }
                if (n != 0) {
                    AT_VP_Vmemcpy(&dst, &src, n);
                    t->mRecvWrite += n;
                    AT_VP_IncVptr(&dst, n);
                }
                skip = 0;
            }
        }
    done:
        AT_TCP_RecvWindowMerge(t);
        return 0;
    }
    return -1;
}



/* Takes the out-of-order ranges the expected sequence number has reached
 * into the ring, and drops them from the list. */
void AT_TCP_RecvWindowMerge(Tcb *t) {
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
        AT_TCP_UpdateSackList((u8 *)t);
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
s32 AT_TCP_PutRecvWindowDisorder(IoList *list, u16 off, Tcb *t, TcpSeqHdr *seg) {
    BufCursor dst;
    BufCursor src;
    s32 unused0[3]; /* sizes the original frame */
    u32 i;
    u32 skip;
    u32 len;
    s16 k;
    u32 pos;
    s32 start;
    s32 total;
    s32 end;
    s32 gap;
    u32 room;
    s16 last;
    s32 d;

    if (!((t->mFlags2 >> 6) & 1)) {
        skip = 0;
        total = 0;
        gap = seg->mSeq - t->mRcvNext;
        if (gap <= 0) {
            return 0;
        }
        if (gap + (list->unk8 - off) > t->mRecvSize - t->mRecvCount) {
            return 0;
        }
        for (i = 0; i < list->mCount; i++) {
            if ((u16)list->mVecs[i].mLen > off) {
                skip = off;
                break;
            }
            off -= list->mVecs[i].mLen;
        }
        if (i == list->mCount) {
            return 0;
        }
        pos = t->mRecvWrite + gap;
        if (pos > t->mRecvSize) {
            pos -= t->mRecvSize;
        }
        AT_memcpy(&dst, &t->mRecvBuf, 8);
        AT_VP_IncVptr(&dst, pos);
        for (; i < list->mCount; i++) {
            AT_memcpy(&src, &list->mVecs[i].mCur, 8);
            if (skip != 0) {
                AT_VP_IncVptr(&src, skip);
            }
            if ((len = list->mVecs[i].mLen - skip) > (room = t->mRecvSize - t->mRecvCount)) {
                len = room;
            }
            total += len;
            if (pos + len >= t->mRecvSize) {
                AT_VP_Vmemcpy(&dst, &src, t->mRecvSize - pos);
                AT_memcpy(&dst, &t->mRecvBuf, 8);
                AT_VP_IncVptr(&src, t->mRecvSize - pos);
                len -= t->mRecvSize - pos;
            }
            if (len != 0) {
                AT_VP_Vmemcpy(&dst, &src, len);
                AT_VP_IncVptr(&dst, (s16)len);
            }
            skip = 0;
        }
        last = t->mOooCount;
        start = seg->mSeq;
        end = start + total;
        if (last == -1) {
            AT_TCP_InsertDisorder((u8 *)t, 0, start, end);
            t->mOooLast = 0;
        } else {
            if ((s32)(start - t->mOoo[0].mStart) <= 0) {
                AT_TCP_InsertDisorder((u8 *)t, 0, start, end);
                k = 0;
                goto merge;
            }
            for (k = 1; k <= last; k++) {
                if ((s32)(start - t->mOoo[k].mStart) <= 0) {
                    if ((s32)(start - t->mOoo[k - 1].mEnd) <= 0) {
                        d = end - t->mOoo[k - 1].mEnd;
                        if (d < 0) {
                            goto done;
                        }
                        t->mOooBytes += d;
                        t->mOoo[k - 1].mEnd = end;
                        k--;
                    } else {
                        AT_TCP_InsertDisorder((u8 *)t, k, start, end);
                    }
                    break;
                }
            }
            if (k == t->mOooCount + 1) {
                if ((s32)(start - t->mOoo[k - 1].mEnd) <= 0) {
                    d = end - t->mOoo[k - 1].mEnd;
                    if (d < 0) {
                        goto done;
                    }
                    t->mOooBytes += d;
                    t->mOoo[k - 1].mEnd = end;
                    k--;
                } else {
                    AT_TCP_InsertDisorder((u8 *)t, k, start, end);
                }
            }
        merge:
            t->mOooLast = k;
            while (k + 1 <= t->mOooCount && (s32)(t->mOoo[k].mEnd - t->mOoo[k + 1].mStart) >= 0) {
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
        AT_TCP_BuildSack((u8 *)t);
        return 0;
    }
    return -1;
}



void AT_TCP_InsertDisorder(u8 *arg0, s16 arg1, s32 arg2, s32 arg3) {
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



void AT_TCP_UpdateSackList(u8 *arg0) {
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



void AT_TCP_BuildSack(u8 *arg0) {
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


/* mFlags2 as bits: record mode is the top one. */
typedef struct TcbFlags2 {
    u8 mRecord : 1;
    u8 mRest : 7;
} TcbFlags2;

/* A record in the send ring of a record-mode connection (0x10 bytes): a
 * user's buffer, the bytes left in it and its callback. */
typedef struct TcpSendRec {
    /* 0x0 */ BufCursor mCur;
    /* 0x8 */ s16 mLen;
    /* 0xA */ s16 mOff;
    /* 0xC */ u32 mCb; /* the callback */
} TcpSendRec;


/* Drops n acknowledged bytes from the send side: whole records (each one
 * called back) in record mode, else the ring and then the queued user
 * segments; then moves what fits of the segments into the ring. */
s32 AT_TCP_FreeSendWindow(u32 n, Tcb *t) {
    TcpSendRec rec;
    BufCursor ring;
    BufCursor unused0; /* sizes the original frame */
    BufCursor src;
    BufCursor dst;
    s32 unused1; /* sizes the original frame */
    s16 id = TCB_INDEX(t);
    u32 left;
    s32 k;
    s16 i;
    s16 j;
    IoVec *v;
    IoVec *w;
    u32 room;
    u32 len;

    if ((u32)((t->mFlags2 >> 7) & 1) == 1) {
        ring.mKind = 1;
        left = n;
        src.mKind = 1;
        if (n != 0 && t->mSendCount != 0) {
            AT_VP_SetVptrLocal(&src, (u32)&rec);
            AT_memcpy(&ring, &t->mSendBuf, 8);
            if ((s32)t->mSendRead != 0) {
                AT_VP_IncVptr(&ring, t->mSendRead * 0x10);
            }
            AT_VP_Vmemcpy(&src, &ring, 0x10);
            while ((u32)rec.mLen <= left && t->mSendCount != 0) {
                t->mSendCount--;
                left -= rec.mLen;
                t->mSegBytes -= rec.mLen;
                if (t->mSendRead < 0x40) {
                    t->mSendRead++;
                } else {
                    t->mSendRead = 0;
                }
                if (t->mSendCount == 0) {
                    t->mSendWrite = 0;
                    t->mSendRead = 0;
                    ((TcbFlags2 *)&t->mFlags2)->mRecord = 0;
                }
                AT_API_SendfNotify(id, rec.mCb, 0, &rec);
                k = t->mSendRead;
                AT_memcpy(&ring, &t->mSendBuf, 8);
                if (k != 0) {
                    AT_VP_IncVptr(&ring, k * 0x10);
                }
                AT_VP_Vmemcpy(&src, &ring, 0x10);
            }
            if (left != 0 && t->mSendCount != 0) {
                t->mSegBytes -= left;
                rec.mLen -= (s16)left;
                rec.mOff += (s16)left;
                AT_VP_Vmemcpy(&ring, &src, 0x10);
            }
        }
        return 0;
    }
    if (n != 0) {
        if (n <= t->mSendCount) {
            t->mSendCount -= n;
            t->mSendRead += n;
            if (t->mSendRead >= t->mSendSize) {
                t->mSendRead -= t->mSendSize;
            }
        } else {
            n -= t->mSendCount;
            t->mSendCount = 0;
            t->mSendRead = t->mSendWrite;
            t->mSegBytes -= n;
            v = t->mSegs;
            for (i = 0; i < t->mSegCount && n != 0; v++, i++) {
                if (n >= v->mLen) {
                    n -= v->mLen;
                    v->mLen = 0;
                } else {
                    v->mLen -= n;
                    AT_VP_IncVptr(&v->mCur, n);
                    n = 0;
                }
            }
        }
    }
    if (t->mSegBytes != 0 && t->mSegBytes <= t->mSendSize - t->mSendCount) {
        AT_memcpy(&dst, &t->mSendBuf, 8);
        AT_VP_IncVptr(&dst, t->mSendWrite);
        w = t->mSegs;
        for (j = 0; j < t->mSegCount; w++, j++) {
            if (w->mLen > 0) {
                t->mSendCount += w->mLen;
                if (w->mLen > (room = t->mSendSize - t->mSendWrite)) {
                    AT_VP_Vmemcpy(&dst, &w->mCur, room);
                    AT_VP_IncVptr(&w->mCur, room);
                    w->mLen -= room;
                    t->mSegBytes -= room;
                    t->mSendWrite = 0;
                    AT_memcpy(&dst, &t->mSendBuf, 8);
                }
                len = w->mLen;
                AT_VP_Vmemcpy(&dst, &w->mCur, len);
                t->mSendWrite += len;
                AT_VP_IncVptr(&dst, len);
                t->mSegBytes -= len;
                w->mLen = 0;
            }
        }
        if (t->mSegBytes != 0) {
            return 0;
        }
        t->mSegBytes = 0;
        t->mSegCount = 0;
        AT_API_SendNotify(id, t->m1FC, 0);
    } else if (t->mSegBytes == 0) {
        AT_API_SendNotify(id, t->m1FC, 0);
    }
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
 * segments queued after it.
 * NONMATCHING: the structure is right up to three spots. The original shifts
 * out's pieces with two separate indices (i and i - 1 each get a walking
 * pointer; `j = k - first, m = j - 1` gives that shape but costs registers
 * here), stores mVecs[1].mLen without extending it first, and sets k = 1 after
 * the memcpy (here 1 is shared with mCount). k, seg and the loop index
 * then get other registers; declaration orders and shared locals searched.
 * With two indices in the shift loop (`for (j = m = k - first, m--; j > 0;
 * j--, m--)`) 8 instructions differ apart from register numbers; k++ for
 * k = 1 and other types for k and room change nothing. `k = out->mCount` there
 * drops the shared 1 but reloads the count. mVecs[1].mLen through a u16, or as
 * the expression without a local, still extends or adds loads. Reusing one local
 * for two of p, v, q or of first, n2, j, i, or pos for pos2, doesn't place the
 * registers either (annealed with the forms above).
 * On the mVecs[1].mLen store: MWCC leaves the extsh out only when the stored
 * expression is used once; stored and then used again (a local of any width, a chained
 * assignment, the expression twice with mSendSize in a local) it is always extended,
 * and the original uses it again. */
s32 AT_TCP_GetSendWindow(u32 off, u32 len, IoList* out, Tcb* t) {
    SendRec rec;
    BufCursor c30;
    BufCursor c28;
    BufCursor c20;
    BufCursor c18;
    s16 tmp;
    s32 idx;
    u16 uoff;
    u32 left;
    s32 seg;
    s32 n;
    s32 first;
    s32 room;
    IoVec *p;
    s32 n2;
    s32 i;
    s32 k;
    IoVec *v;
    s32 start;
    u32 pos;
    s16 l;
    IoVec *q;
    s32 j;
    u32 pos2;
    s32 got;

    if ((u32)((t->mFlags2 >> 7) & 1) == 1) {
        c30.mKind = 1;
        left = len;
        c28.mKind = 1;
        c20.mKind = 1;
        if (len != 0 && t->mSendCount != 0) {
        AT_VP_SetVptrLocal(&c20, &rec);
        idx = t->mSendRead;
        AT_memcpy(&c30, &t->mSendBuf, 8);
        if (idx != 0) {
            AT_VP_IncVptr(&c30, idx << 4);
        }
        AT_VP_Vmemcpy(&c20, &c30, 0x10);
        if (off != 0) {
            while (rec.mLen <= off) {
                off -= rec.mLen;
                if (idx < 0x40) {
                    idx++;
                } else {
                    idx = 0;
                }
                AT_memcpy(&c30, &t->mSendBuf, 8);
                if (idx != 0) {
                    AT_VP_IncVptr(&c30, idx << 4);
                }
                AT_VP_Vmemcpy(&c20, &c30, 0x10);
            }
            AT_memcpy(&c28, &rec, 8);
            rec.mLen -= (s16)off;
            AT_VP_IncVptr(&c28, rec.mOff);
            AT_VP_IncVptr(&c28, off);
        } else {
            AT_memcpy(&c28, &rec, 8);
            AT_VP_IncVptr(&c28, rec.mOff);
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
            AT_memcpy(&v->mCur, &c28, 8);
            out->mCount++;
            if (left != 0) {
                if (idx < 0x40) {
                    idx++;
                } else {
                    idx = 0;
                }
                AT_memcpy(&c30, &t->mSendBuf, 8);
                if (idx != 0) {
                    AT_VP_IncVptr(&c30, idx << 4);
                }
                AT_VP_Vmemcpy(&c20, &c30, 0x10);
                AT_memcpy(&c28, &rec, 8);
            }
        }
        n = out->mCount - start;
        i = (n - 2) / 2;
        j = (n + 1) / 2;
        while (i >= 0 && j < n) {
            AT_memcpy(&c18, &out->mVecs[j].mCur, 8);
            AT_memcpy(&out->mVecs[j].mCur, &out->mVecs[i].mCur, 8);
            AT_memcpy(&out->mVecs[i].mCur, &c18, 4);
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

    uoff = (u16)off;
    seg = -1;
    pos = uoff + t->mSendRead;
    k = 0;
    if (off >= t->mSendCount + t->mSegBytes) {
        return -1;
    }
    if (off < t->mSendCount) {
        if (len + off <= t->mSendCount) {
            if (t->mSendRead + off < t->mSendSize) {
                if (len + (t->mSendRead + off) <= t->mSendSize) {
                    out->mCount = 1;
                    AT_memcpy(&out->mVecs[0].mCur, &t->mSendBuf, 8);
                    AT_VP_IncVptr(&out->mVecs[0].mCur, pos);
                    out->mVecs[0].mLen = len;
                } else {
                    out->mCount = 2;
                    AT_memcpy(&out->mVecs[0].mCur, &t->mSendBuf, 8);
                    AT_memcpy(&out->mVecs[1].mCur, &t->mSendBuf, 8);
                    AT_VP_IncVptr(&out->mVecs[1].mCur, pos);
                    room = t->mSendSize - pos;
                    out->mVecs[1].mLen = room;
                    out->mVecs[0].mLen = len - room;
                }
            } else {
                out->mCount = 1;
                AT_memcpy(&out->mVecs[0].mCur, &t->mSendBuf, 8);
                AT_VP_IncVptr(&out->mVecs[0].mCur, pos - t->mSendSize);
                out->mVecs[0].mLen = len;
            }
            out->unk8 = len;
            return 0;
        }
        len -= t->mSendCount - uoff;
    } else {
        off -= t->mSendCount;
        p = t->mSegs;
        for (k = 0; k < t->mSegCount; p++, k++) {
            if (off < p->mLen) {
                out->mCount = 1;
                first = k;
                uoff = (u16)off;
                AT_memcpy(&out->mVecs[0].mCur, &p->mCur, 8);
                AT_VP_IncVptr(&out->mVecs[0].mCur, uoff);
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
                    for (j = k - first; j > 0; j--) {
                        AT_memcpy(&out->mVecs[j].mCur, &out->mVecs[j - 1].mCur, 8);
                        out->mVecs[j].mLen = out->mVecs[j - 1].mLen;
                    }
                    len -= got;
                    out->mCount++;
                    p++;
                    AT_memcpy(&out->mVecs[0].mCur, &p->mCur, 8);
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
                break;
            }
            off -= p->mLen;
        }
        return 0;
    }

    q = &t->mSegs[n2 = 0];
    for (; n2 < t->mSegCount; q++, n2++) {
        if (len <= q->mLen) {
            out->mCount = 1;
            AT_memcpy(&out->mVecs[0].mCur, &q->mCur, 8);
            out->unk8 = len;
            out->mVecs[0].mLen = len;
            k = 1;
            break;
        }
        len -= q->mLen;
    }
    for (q--, n2--; n2 > -1; q--, n2--) {
        out->mCount++;
        AT_memcpy(&out->mVecs[k].mCur, &q->mCur, 8);
        out->unk8 += (out->mVecs[k].mLen = q->mLen);
        k++;
    }
    v = &out->mVecs[k];
    if (seg < 0) {
        pos2 = uoff;
        pos2 += t->mSendRead;
        if (pos2 < t->mSendSize) {
            if (t->mSendRead + t->mSendCount <= t->mSendSize) {
                out->mCount++;
                AT_memcpy(&v->mCur, &t->mSendBuf, 8);
                AT_VP_IncVptr(&v->mCur, pos2);
                v->mLen = t->mSendCount - uoff;
            } else {
                out->mCount += 2;
                AT_memcpy(&v->mCur, &t->mSendBuf, 8);
                AT_memcpy(&v[1].mCur, &t->mSendBuf, 8);
                AT_VP_IncVptr(&v[1].mCur, pos2);
                l = t->mSendSize - pos2;
                v[1].mLen = l;
                v->mLen = (t->mSendCount - uoff) - l;
            }
        } else {
            out->mCount++;
            AT_memcpy(&v->mCur, &t->mSendBuf, 8);
            AT_VP_IncVptr(&v->mCur, pos2 - t->mSendSize);
            v->mLen = t->mSendCount - uoff;
        }
        out->unk8 += t->mSendCount - uoff;
    } else {
        out->mCount++;
        AT_memcpy(&v->mCur, &t->mSegs[seg].mCur, 4);
        AT_VP_IncVptr(&v->mCur, uoff);
        out->unk8 += (v->mLen = t->mSegFirstLen - uoff);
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


s32 AT_TCP_PutSendWindow(s32 arg0, u8 *arg1, s32 arg2) {
    SendPend *t = (SendPend *) arg1;

    if (t->mFlag == 1 && SendPendBytes(t) != 0) {
        return -1;
    }
    t->m1FC = arg2;
    AT_memcpy((void*)(arg1 + 0x2C), (const void*)(arg0), (u32)(0x9C));
    t->mFlag = 0;
    return 0;
}

/* AVE-TCP: buffer cursors (moving, resolving and copying between them) and
 * a small table of 0x138-byte work slots. Names are placeholders. */
#include "avetcp/avetcp.h"

typedef struct Slot {
    /* 0x00 */ s16 mUsed;
    /* 0x02 */ u8 unk2[0x9C - 0x2];
} Slot;

typedef struct SlotTable {
    /* 0x0 */ s16 mCount;
    /* 0x4 */ Slot* mSlots;
} SlotTable;

extern SlotTable lbl_804D8BC8;

void fn_800734E8(SlotTable* t);
void fn_800734EC(SlotTable* t);
s16 fn_80090698(BufCursor* c);

/* A packet handle's address (0 if the buffer number is out of range). */
#define PKT_OK(h) (gPktTable.mCount >= (s16)((h) >> 24))
#define PKT_ADDR(h, e)                                                            \
    ((e) = (PktBuf*)(gPktTable.mBufs + (s16)((h) >> 24) * 0x3C),                  \
     (e)->mSegs[(s16)(u8)((h) >> 16)].mOffset + ((u16)(h) + (e)->mBase))

s32 fn_80081418(void) {
    fn_800734E8(&lbl_804D8BC8);
    lbl_804D8BC8.mCount = 0;
    return 0;
}

s32 fn_80081448(void) {
    s16 i;
    Slot* slot;

    fn_800734EC(&lbl_804D8BC8);
    slot = lbl_804D8BC8.mSlots;
    for (i = 0; i < lbl_804D8BC8.mCount; i++, slot++) {
        slot->mUsed = 0;
    }
    return 0;
}

s32 fn_800814A0(BufCursor* c) {
    if (c != 0) {
        switch (c->mKind) {
        case 1:
            break;
        case 2:
        case 4:
            if (fn_80090698(c) < 0) {
                return -1;
            }
            return 0;
        case 3:
            break;
        }
    }
    return -1;
}

void fn_800817EC(BufCursor* c, u32 n) {
    switch (c->mKind) {
    case 1:
        c->mAddr += n;
        break;
    case 2:
        c->mAddr += n;
        break;
    case 3:
        c->mAddr += n;
        break;
    case 4:
        break;
    }
}

u32 fn_80081840(BufCursor* c) {
    PktBuf* e;
    u32 h;
    s16 idx;

    switch (c->mKind) {
    case 4:
    case 1:
        return c->mAddr;
    case 2:
        h = c->mAddr;
        idx = h >> 24;
        if (gPktTable.mCount < idx) {
            return 0;
        }
        e = (PktBuf*)(gPktTable.mBufs + idx * 0x3C);
        return e->mSegs[(s16)(u8)(h >> 16)].mOffset + ((u16)h + e->mBase);
    case 3:
        return c->mAddr;
    default:
        return 0;
    }
}

void fn_800818DC(BufCursor* c, u32 addr) {
    c->mAddr = addr;
    c->mKind = 4;
}

void fn_800818EC(BufCursor* c, u32 addr) {
    c->mAddr = addr;
    c->mKind = 3;
}

void fn_800818FC(BufCursor* c, u32 addr) {
    c->mAddr = addr;
    c->mKind = 1;
}

#define PKT_RESOLVE(h, out)                                                 \
    e = (PktBuf*)(gPktTable.mBufs + idx * 0x3C);                            \
    out = e->mSegs[(s16)(u8)((h) >> 16)].mOffset + ((u16)(h) + e->mBase)

void fn_8008190C(BufCursor* dst, BufCursor* src, u32 n) {
    PktBuf* e;
    u32 h;
    u32 a;
    s16 idx;

    switch (src->mKind) {
    case 4:
    case 1:
        switch (dst->mKind) {
        case 4:
        case 1:
            fn_80074960((void*)dst->mAddr, (void*)src->mAddr, n);
            return;
        case 2:
            h = dst->mAddr;
            idx = h >> 24;
            if (gPktTable.mCount >= idx) {
                PKT_RESOLVE(h, a);
                fn_80074960((void*)a, (void*)src->mAddr, n);
                return;
            }
            return;
        case 3:
            fn_80074960((void*)dst->mAddr, (void*)src->mAddr, n);
            return;
        }
        break;
    case 2:
        switch (dst->mKind) {
        case 4:
        case 1:
            h = src->mAddr;
            idx = h >> 24;
            if (gPktTable.mCount >= idx) {
                PKT_RESOLVE(h, a);
                fn_80074960((void*)dst->mAddr, (void*)a, n);
                return;
            }
            break;
        case 2:
            h = src->mAddr;
            idx = h >> 24;
            if (gPktTable.mCount >= idx) {
                u32 b;
                PKT_RESOLVE(h, b);
                h = dst->mAddr;
                idx = h >> 24;
                if (gPktTable.mCount >= idx) {
                    PKT_RESOLVE(h, a);
                    fn_80074960((void*)a, (void*)b, n);
                    return;
                }
            }
            break;
        case 3:
            h = src->mAddr;
            idx = h >> 24;
            if (gPktTable.mCount >= idx) {
                PKT_RESOLVE(h, a);
                fn_80074960((void*)dst->mAddr, (void*)a, n);
                return;
            }
            break;
        }
        break;
    case 3:
        switch (dst->mKind) {
        case 4:
        case 1:
            fn_80074960((void*)dst->mAddr, (void*)src->mAddr, n);
            return;
        case 2:
            h = dst->mAddr;
            idx = h >> 24;
            if (gPktTable.mCount >= idx) {
                PKT_RESOLVE(h, a);
                fn_80074960((void*)a, (void*)src->mAddr, n);
                return;
            }
            break;
        case 3:
            fn_80074960((void*)dst->mAddr, (void*)src->mAddr, n);
            break;
        }
        break;
    }
}

void fn_80081BF8(Slot* p) {
    s16 i;
    Slot* slot = lbl_804D8BC8.mSlots;

    for (i = 0; i < lbl_804D8BC8.mCount; i++, slot++) {
        if (slot->mUsed == 1 && slot == p) {
            slot->mUsed = 0;
            return;
        }
    }
}

Slot* fn_80081C44(void) {
    Slot* slot = lbl_804D8BC8.mSlots;
    s16 i;

    for (i = 0; i < lbl_804D8BC8.mCount; i++, slot++) {
        if (slot->mUsed == 0) {
            slot->mUsed = 1;
            return slot;
        }
    }
    return 0;
}

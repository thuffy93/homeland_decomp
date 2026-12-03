/* AVE-TCP: dix (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

/* The DIX (Ethernet II) layer's state and its protocol entries. */
typedef struct DixEntry {
    /* 0x0 */ s16 mUsed;
    /* 0x2 */ s16 mIf;
    /* 0x4 */ s16 m4;
    /* 0x6 */ u8 unk6[0xA];
} DixEntry;

typedef struct DixState {
    /* 0x0 */ s16 mCount;
    /* 0x2 */ s16 m2;
    /* 0x4 */ s16 m4;
    /* 0x6 */ s16 m6;
    /* 0x8 */ u8* m8;
    /* 0xC */ DixEntry* mEntries;
} DixState;
extern u8 lbl_804A2220[];


s32 OSDisableInterrupts();
s32 OSRestoreInterrupts();
s32 fn_800735B0();
s32 fn_800735E0();
s32 fn_8007368C();
s16 fn_800736B4();
s32 fn_80074940();
s32 fn_80081C8C();
s32 fn_80082254();
s32 fn_80082274();
s32 fn_80082294();
s32 fn_80082344();
s16 fn_80082364();
s32 fn_80084800();
s16 fn_8008489C();
s32 fn_800848F0();
s32 fn_8008499C();
s16 fn_80084A24();
s32 fn_800A1790();
s8 * fn_800A19BC();

s32 dix_term(void);
s16 dix_init(void);
u8 *fn_8008398C(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
s32 fn_80083C08(s16 arg0, s16 arg1, u8 *arg2, s32 arg3);
s16 fn_80083E78(s16 arg0, u8 *arg1, u8 *arg2);
s32 fn_80083F0C(s16 arg0, s32 arg1);
s32 fn_80083FB8(s16 arg0, s16 arg1, u8 *arg2);
s32 fn_80084110(s16 arg0, s16 arg1, s32 arg2);
s32 fn_800841EC(s16 arg0, s32 arg1);
s32 fn_800842DC(s16 arg0);
s32 fn_8008437C();
s32 fn_800843CC(s16 arg0);
s16 fn_80084498(s16 arg0, u16 arg1, s32 arg2, s32 arg3);
s32 fn_800846F4(s16 arg0, u8 *arg1);



s32 dix_term(void) {
    DixState* st;
    s16 n;
    s16 i;
    DixEntry* e;

    st = (DixState*)lbl_804A2220;
    i = 0;
    n = st->mCount;
    e = st->mEntries;
    for (; i < n; i++, e++) {
        if (e->mUsed != 0) {
            fn_8008499C(e->mIf);
            e->mUsed = 0;
            e->mIf = 0;
            e->m4 = 0;
        }
    }
    st->m2 = 0;
    st->m4 = 0;
    st->m6 = 0;
    fn_800735B0(st);
    return 0;
}

/* A driver's entry in the DIX driver table (0x1C bytes; only the init used here). */
typedef struct DixDriver {
    /* 0x00 */ s16 (*mInit)(s16 index);
    /* 0x04 */ u8 unk4[4];
    /* 0x08 */ s32 (*mClose)(s16 key, u16 type); /* a protocol is closed */
    /* 0x0C */ s32 (*mJoin)(s16 key, u8 *mac);  /* joins a multicast group */
    /* 0x10 */ s32 (*mLeave)(s16 key, u8 *mac); /* leaves it */
    /* 0x14 */ void *mGetMac;                      /* set when the driver has a MAC address */
    /* 0x18 */ u8 unk18[4];
} DixDriver;

/* The DIX entry points registered for each driver. */
typedef struct DixOps {
    void *mFuncs[11];
} DixOps;

s16 dix_init(void) {
    DixEntry **pent;
    u8 *st;
    DixOps ops;
    s16 first;
    s16 count;
    s16 i;
    DixEntry *ent;
    s16 r;

    st = lbl_804A2220;
    if (fn_800736B4(2) != 0) {
        return -9;
    }
    fn_800735E0(lbl_804A2220);
    pent = &((DixState *)st)->mEntries;
    fn_80074940(((DixState *)st)->mEntries, 0, ((DixState *)st)->m2 * 0x10);
    fn_80074940(*(u8 **)(st + 0x10), 0, ((DixState *)st)->m4 * 0x10);
    fn_80074940(*(u8 **)(st + 0x14), 0, ((DixState *)st)->m6 * 0x5F8);
    ops.mFuncs[0] = (void *)fn_800846F4;
    ops.mFuncs[1] = (void *)fn_80084498;
    ops.mFuncs[2] = (void *)fn_800843CC;
    ops.mFuncs[3] = (void *)fn_8008437C;
    ops.mFuncs[4] = (void *)fn_800842DC;
    ops.mFuncs[5] = (void *)fn_800841EC;
    ops.mFuncs[6] = (void *)fn_80084110;
    ops.mFuncs[7] = (void *)fn_80083FB8;
    ops.mFuncs[8] = (void *)fn_80083F0C;
    ops.mFuncs[9] = (void *)fn_80083E78;
    ops.mFuncs[10] = (void *)fn_80083C08;
    first = -1;
    i = 0;
    count = ((DixState *)st)->mCount;
    st = ((DixState *)st)->m8;
    ent = *pent;
    while (i < count) {
        if (((DixDriver *)st)->mInit != 0) {
            r = ((DixDriver *)st)->mInit(i);
            if (r < 0) {
                fn_8007368C(2, 0);
                return r;
            }
        } else {
            fn_8007368C(2, 0);
            return -0x111;
        }
        r = fn_80084A24(&ops, 0x7C);
        if (r < 0) {
            fn_8007368C(2, 0);
            return r;
        }
        if (first < 0) {
            first = r;
        }
        ent->mUsed = 1;
        st += sizeof(DixDriver);
        ent->mIf = r;
        ent->m4 = i;
        i++;
        ent++;
    }
    return first;
}

// The receive path's protocol table entries and receive slots.
typedef struct DixProto {
    /* 0x0 */ s16 mUsed;
    /* 0x2 */ s16 mIf;
    /* 0x4 */ s16 mKey;
    /* 0x6 */ u16 mType;
    /* 0x8 */ u8 unk8[4];
    /* 0xC */ struct DixSlot *mSlot;
} DixProto;

typedef struct DixSlot {
    /* 0x0 */ s16 mUsed;
    /* 0x2 */ s16 mKey;
    /* 0x4 */ s16 mProto;
    /* 0x6 */ s16 mIf;
    /* 0x8 */ s16 mLen;
    /* 0xA */ u8 mData[0x5EE];
} DixSlot;

typedef struct DixRecvState {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ s16 mProtoCount;
    /* 0x06 */ s16 mSlotCount;
    /* 0x08 */ u8 unk8[8];
    /* 0x10 */ DixProto *mProtos;
    /* 0x14 */ DixSlot *mSlots;
} DixRecvState;

typedef struct DixHdr {
    u8 mDst[6];
    u8 mSrc[6];
    u16 mType;
} DixHdr;

static inline DixProto *DixFindProto(DixRecvState *st, s16 key, u16 type) {
    DixProto *e = st->mProtos;
    s16 n;
    for (n = st->mProtoCount; n > 0; n--, e++) {
        if (e->mUsed != 0 && e->mKey == key && e->mType == type) {
            return e;
        }
    }
    return 0;
}

u8 *fn_8008398C(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
    DixHdr h;
    DixRecvState *st = (DixRecvState *)lbl_804A2220;
    DixProto *e;
    DixSlot *s;
    s16 n;

    fn_80074960(h.mDst, (u8 *)arg3, 6);
    fn_80074960(h.mSrc, (u8 *)arg3 + 6, 6);
    fn_80074960(&h.mType, (u8 *)arg3 + 12, 2);
    if (arg1 == 0) {
        if (arg2 > 0x5EA) {
            return 0;
        }
        e = DixFindProto(st, arg0, h.mType);
        if (e == 0) {
            return 0;
        }
        e->mSlot = 0;
        s = st->mSlots;
        for (n = st->mSlotCount; n > 0; n--, s++) {
            if (s->mUsed == 0) {
                s->mUsed = 1;
                s->mKey = arg0;
                s->mProto = e - st->mProtos;
                s->mIf = e->mIf;
                s->mLen = arg2;
                break;
            }
        }
        if (n <= 0) {
            s = 0;
        }
        if (s == 0) {
            return 0;
        }
        e->mSlot = s;
        return s->mData;
    } else if (arg1 == 1) {
        e = DixFindProto(st, arg0, h.mType);
        if (e == 0) {
            return 0;
        }
        s = e->mSlot;
        if (s == 0) {
            return 0;
        }
        if (s->mKey == arg0 && s->mProto == (s16)(e - st->mProtos) && s->mIf == e->mIf && s->mLen == arg2) {
            fn_80084800(s->mData + 0xE, s->mLen - 0xE);
            return 0;
        }
        OSDisableInterrupts();
        s->mUsed = 0;
        s->mKey = 0;
        s->mProto = 0;
        s->mIf = 0;
        s->mLen = 0;
        OSRestoreInterrupts();
        return 0;
    }
    return 0;
}

/* Sends a packet on a DIX (Ethernet II) protocol entry: builds the header
   for a unicast (0), broadcast (1) or multicast (2) destination. */
s32 fn_80083C08(s16 arg0, s16 arg1, u8 *arg2, s32 arg3) {
    u8 *dev;
    u8 *ent;
    u8 *st;
    s16 n;
    s16 id;
    s16 len;
    s32 total;
    s32 (*send)(s16, u8 *, s16);
    u8 hdr[0xE];

    st = lbl_804A2220;
    if (arg0 < 0 || arg0 >= *(s16 *)(st + 4)) {
        return -0x111;
    }
    ent = *(u8 **)(st + 0x10);
    ent += arg0 * 0x10;
    if (*(s16 *)ent == 0) {
        return -2;
    }
    id = *(s16 *)(ent + 2);
    for (dev = *(u8 **)(st + 0xC), n = *(s16 *)(st + 2); n > 0; n--, dev += 0x10) {
        if (*(s16 *)dev == 0 || *(s16 *)(dev + 2) != id) {
            continue;
        }
        goto found;
    }
    dev = 0;
found:
    if (dev == 0) {
        return -2;
    }
    switch (arg1) {
    case 0:
        fn_80074960(hdr, arg2, 6);
        break;
    case 1:
        fn_80074940(hdr, 0xFF, 6);
        break;
    case 2:
        if (*(u16 *)(ent + 6) == 0x800) {
            hdr[0] = 1;
            hdr[1] = 0;
            hdr[2] = 5;
            hdr[3] = arg2[1] & 0x7F;
            hdr[4] = arg2[2];
            hdr[5] = arg2[3];
        } else if (*(u16 *)(ent + 6) == 0x86DD) {
            hdr[0] = hdr[1] = 0x33;
            hdr[2] = arg2[0xC];
            hdr[3] = arg2[0xD];
            hdr[4] = arg2[0xE];
            hdr[5] = arg2[0xF];
        } else {
            return -2;
        }
        break;
    default:
        return -2;
    }
    len = fn_8008489C(arg3);
    if (len > 0x5DC) {
        return -2;
    }
    if (len + 0xE < 0x3C) {
        len = 0x2E;
    }
    total = len + 0xE;
    *(u8 **)(dev + 0xC) = (u8 *)fn_800A19BC(total);
    if (*(u8 **)(dev + 0xC) == 0) {
        return 0;
    }
    fn_80074960(hdr + 6, dev + 6, 6);
    *(u16 *)(hdr + 0xC) = *(u16 *)(ent + 6);
    fn_80074960(*(u8 **)(dev + 0xC), hdr, 0xE);
    fn_800848F0(*(u8 **)(dev + 0xC) + 0xE, arg3);
    if ((send = *(s32 (**)(s16, u8 *, s16))(*(u8 **)(st + 8) + *(s16 *)(ent + 4) * 0x1C + 0x18)) != 0) {
        send(*(s16 *)(dev + 4), *(u8 **)(dev + 0xC), total);
        return 0;
    }
    fn_800A1790(*(u8 **)(dev + 0xC));
    return -0x111;
}

s16 fn_80083E78(s16 arg0, u8 *arg1, u8 *arg2) {
    u8 *temp_r6;
    s16 h;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A2220, s16 *, 4))) {
        return -0x111;
    }
    temp_r6 = (u8 *) (FIELD(lbl_804A2220, s32 *, 0x10) + (arg0 * 0x10));
    if ((s16) FIELD(temp_r6, s16 *, 0) == 0) {
        return -2;
    }
    if ((s32) FIELD(temp_r6, u16 *, 6) != 0x800) {
        return -2;
    }
    if ((h = FIELD(temp_r6, s16 *, 8)) >= 0) {
        return fn_80082344(h, arg1, arg2);
    }
    return -2;
}

s32 fn_80083F0C(s16 arg0, s32 arg1) {
    DixRecvState *st;
    DixSlot *s;
    u8 *data;
    s16 count;
    s16 i;
    s32 level;

    st = (DixRecvState *)lbl_804A2220;
    if (arg0 < 0 || arg0 >= st->mProtoCount) {
        return -0x111;
    }
    s = st->mSlots;
    data = (u8 *)(arg1 - 0xE);
    count = st->mSlotCount;
    for (i = 0; i < count; i++, s++) {
        if (s->mData == data) {
            level = OSDisableInterrupts();
            s->mUsed = 0;
            s->mKey = 0;
            s->mProto = 0;
            s->mIf = 0;
            s->mLen = 0;
            OSRestoreInterrupts(level);
            return 0;
        }
    }
    return -2;
}

s32 fn_80083FB8(s16 arg0, s16 arg1, u8 *arg2) {
    u8 mac[6];
    DixRecvState *st;
    DixProto *p;
    u16 type;
    DixDriver *d;

    st = (DixRecvState *)lbl_804A2220;
    if (arg0 < 0 || arg0 >= st->mProtoCount) {
        return -0x111;
    }
    p = &st->mProtos[arg0];
    if (p->mUsed == 0) {
        return -2;
    }
    type = p->mType;
    if (type == 0x800 || type == 0x86DD) {
        d = (DixDriver *)(*(u8 **)((u8 *)st + 8) + p->mKey * 0x1C);
        if (d->mJoin == 0) {
            return -0x111;
        }
        if (type == 0x800) {
            mac[0] = 1;
            mac[1] = 0;
            mac[2] = 5;
            mac[3] = arg2[1] & 0x7F;
            mac[4] = arg2[2];
            mac[5] = arg2[3];
        } else {
            mac[0] = 0x33;
            mac[1] = 0x33;
            mac[2] = arg2[0xC];
            mac[3] = arg2[0xD];
            mac[4] = arg2[0xE];
            mac[5] = arg2[0xF];
        }
        switch (arg1) {
        case 1:
            return d->mJoin(p->mKey, mac);
        case 2:
            return d->mLeave(p->mKey, mac);
        default:
            return -2;
        }
    } else {
        return -2;
    }
}

s32 fn_80084110(s16 arg0, s16 arg1, s32 arg2) {
    u16 temp_r6;
    u8 *temp_r7;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A2220, s16 *, 4))) {
        return -0x111;
    }
    temp_r7 = (u8 *) (FIELD(lbl_804A2220, s32 *, 0x10) + (arg0 * 0x10));
    if ((s16) FIELD(temp_r7, s16 *, 0) == 0) {
        return -2;
    }
    temp_r6 = FIELD(temp_r7, u16 *, 6);
    switch ((s32) temp_r6) {                        /* switch 1; irregular */
    case 0x800:                                     /* switch 1 */
        if ((s16) FIELD(temp_r7, s16 *, 8) < 0) {
            return -2;
        }
        switch (arg1) {                             /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            return fn_80082274(arg2);
        case 2:                                     /* switch 2 */
            return fn_80082254(arg2);
        default:                                    /* switch 2 */
            return -2;
        }
        break;
    case 0x86DD:                                    /* switch 1 */
        return 0;
    default:                                        /* switch 1 */
        return -2;
    }
}

/* The DIX state block (lbl_804A2220) seen whole. */
typedef struct DixAll {
    /* 0x00 */ s16 mDriverCount;
    /* 0x02 */ s16 mEntryCount;
    /* 0x04 */ s16 mProtoCount;
    /* 0x06 */ s16 mSlotCount;
    /* 0x08 */ DixDriver *mDrivers;
    /* 0x0C */ DixEntry *mEntries;
    /* 0x10 */ DixProto *mProtos;
    /* 0x14 */ DixSlot *mSlots;
} DixAll;

/* The interface entry bound to interface ifno (0: none). */
static inline DixEntry *DixFindEntry(DixAll *st, s16 ifno) {
    DixEntry *e;
    s16 n;

    e = st->mEntries;
    for (n = st->mEntryCount; n > 0; n--, e++) {
        if (e->mUsed != 0 && e->mIf == ifno) {
            return e;
        }
    }
    return 0;
}

s32 fn_800841EC(s16 arg0, s32 arg1) {
    DixAll *st;
    DixProto *p;
    DixEntry *e;

    st = (DixAll *)lbl_804A2220;
    if (arg0 < 0 || arg0 >= st->mProtoCount) {
        return -0x111;
    }
    p = &st->mProtos[arg0];
    if (p->mUsed == 0) {
        return -2;
    }
    e = DixFindEntry(st, p->mIf);
    if (e == 0) {
        return -2;
    }
    if (st->mDrivers[p->mKey].mGetMac != 0) {
        fn_80074960((u8 *)arg1, (u8 *)e + 6, 6);
    } else {
        return -0x111;
    }
    return 0;
}

s32 fn_800842DC(s16 arg0) {
    DixAll *st;
    DixProto *p;

    st = (DixAll *)lbl_804A2220;
    if (arg0 < 0 || arg0 >= st->mProtoCount) {
        return -0x111;
    }
    p = &st->mProtos[arg0];
    if (p->mUsed == 0) {
        return -2;
    }
    if (DixFindEntry(st, p->mIf) == 0) {
        return -2;
    }
    return 6;
}

s32 fn_8008437C(arg0)
s16 arg0;
{
    u8 *e;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A2220, s16 *, 4))) {
        return -0x111;
    }
    e = FIELD(lbl_804A2220, u8 **, 0x10);
    e += arg0 * 0x10;
    if (*(s16 *)e == 0) {
        return -2;
    }
    return 0x5DC;
}

s32 fn_800843CC(s16 arg0) {
    DixRecvState *st;
    DixProto *p;
    DixDriver *d;

    st = (DixRecvState *)lbl_804A2220;
    if (arg0 < 0 || arg0 >= st->mProtoCount) {
        return -0x111;
    }
    p = &st->mProtos[arg0];
    if (p->mUsed == 0) {
        return -2;
    }
    if (*(s16 *)p->unk8 >= 0) {
        fn_80082294(*(s16 *)p->unk8);
    }
    d = (DixDriver *)(*(u8 **)((u8 *)st + 8) + p->mKey * 0x1C);
    if (d->mClose != 0) {
        d->mClose(p->mKey, p->mType);
    }
    p->mUsed = 0;
    p->mIf = 0;
    p->mKey = 0;
    p->mType = 0;
    *(s16 *)p->unk8 = 0;
    p->mSlot = 0;
    return 0;
}

s16 fn_80084498(s16 arg0, u16 arg1, s32 arg2, s32 arg3) {
    s16 (*temp_r12)(u16);
    s16 (*temp_r12_2)(s16, void *);
    s16 *var_r26;
    s16 *var_r4;
    s16 temp_r25;
    s16 var_r3;
    s16 var_r5;
    s16 var_r8;
    s16 var_r8_2;
    u8 *temp_r24;
    u8 *var_r27;

    var_r27 = FIELD_B(lbl_804A2220, u8 **, 0xC);
    var_r8 = FIELD_B(lbl_804A2220, s16 *, 2);
loop_5:
    if (var_r8 <= 0) {
        var_r27 = NULL;
    } else if (((s16) FIELD_B(var_r27, s16 *, 0) != 0) && ((s16) FIELD_B(var_r27, s16 *, 2) == arg0)) {

    } else {
        var_r8 -= 1;
        var_r27 += 0x10;
        goto loop_5;
    }
    if (var_r27 == NULL) {
        return -0x111;
    }
    if ((arg1 != 0x800) && (arg1 != -0x7923U) && (arg1 != 0x806)) {
        return -2;
    }
    var_r8_2 = FIELD_B(lbl_804A2220, s16 *, 4);
    var_r26 = FIELD_B(lbl_804A2220, s16 **, 0x10);
    var_r5 = var_r8_2;
    var_r4 = var_r26;
loop_19:
    if (var_r5 <= 0) {
        var_r4 = NULL;
    } else if (((s16) FIELD_B(var_r4, s16 *, 0) != 0) && ((s16) FIELD_B(var_r4, s16 *, 4) == (s16) FIELD_B(var_r27, s16 *, 4)) && ((u16) FIELD_B(var_r4, u16 *, 6) == arg1)) {

    } else {
        var_r5 -= 1;
        var_r4 += 0x10;
        goto loop_19;
    }
    if (var_r4 != NULL) {
        return -2;
    }
loop_27:
    if (var_r8_2 <= 0) {
        var_r26 = NULL;
    } else if ((s16) *var_r26 == 0) {

    } else {
        var_r8_2 -= 1;
        var_r26 += 0x10;
        goto loop_27;
    }
    if (var_r26 == NULL) {
        return -0x111;
    }
    FIELD_B(var_r26, s16 *, 0) = 1;
    FIELD_B(var_r26, u16 *, 6) = arg1;
    FIELD_B(var_r26, s16 *, 2) = arg0;
    FIELD_B(var_r26, s16 *, 4) = (s16) FIELD_B(var_r27, s16 *, 4);
    temp_r24 = (u8 *) (FIELD_B(lbl_804A2220, s32 *, 8) + (FIELD_B(var_r27, s16 *, 4) * 0x1C));
    temp_r12 = FIELD_B(temp_r24, s16 (**)(u16), 4);
    temp_r25 = (s16) ((s32) (var_r26 - FIELD_B(lbl_804A2220, s16 **, 0x10)) / 16);
    if (temp_r12 != NULL) {
        var_r3 = temp_r12(arg1);
        if (var_r3 < 0) {
            goto block_46;
        }
        temp_r12_2 = FIELD_B(temp_r24, s16 (**)(s16, void *), 0x14);
        if (temp_r12_2 != NULL) {
            var_r3 = temp_r12_2(FIELD_B(var_r27, s16 *, 4), var_r27 + 6);
            if (var_r3 == 6) {
                if ((s32) arg1 != 0x800) {
                    FIELD_B(var_r26, s16 *, 8) = -1;
                    goto block_45;
                }
                fn_80081C8C(arg0);
                var_r3 = fn_80082364(arg0, temp_r25, 1, arg1, 6, var_r27 + 6, arg2, arg3);
                if (var_r3 < 0) {
                    goto block_46;
                }
                FIELD_B(var_r26, s16 *, 8) = var_r3;
block_45:
                return temp_r25;
            }
            goto block_46;
        }
        var_r3 = -0x111;
        goto block_46;
    }
    var_r3 = -0x111;
block_46:
    FIELD_B(var_r26, s16 *, 0) = 0;
    FIELD_B(var_r26, u16 *, 6) = 0U;
    return var_r3;
}

s32 fn_800846F4(s16 arg0, u8 *arg1) {
    u8 sp10[0x6];
    s16 (*temp_r12)(u8 *);
    s16 var_r4;
    u8 *var_r6;

    var_r6 = FIELD(lbl_804A2220, u8 **, 0xC);
    var_r4 = FIELD(lbl_804A2220, s16 *, 2);
loop_5:
    if (var_r4 <= 0) {
        var_r6 = NULL;
    } else if (((s16) FIELD(var_r6, s16 *, 0) != 0) && ((s16) FIELD(var_r6, s16 *, 2) == arg0)) {

    } else {
        var_r4 -= 1;
        var_r6 += 0x10;
        goto loop_5;
    }
    if (var_r6 == NULL) {
        return -0x111;
    }
    temp_r12 = FIELD((FIELD(lbl_804A2220, s32 *, 8) + (FIELD(var_r6, s16 *, 4) * 0x1C)), s16 (**)(u8 *), 0x14);
    if (temp_r12 != NULL) {
        if (temp_r12(sp10) != 6) {
            return -0x111;
        }
        FIELD(arg1, s8 *, 0) = (s8) ((*(u8 *)sp10) | 2);
        FIELD(arg1, u8 *, 1) = (*(u8 *)(sp10 + 0x1));
        FIELD(arg1, u8 *, 2) = (*(u8 *)(sp10 + 0x2));
        FIELD(arg1, u8 *, 3) = 0xFF;
        FIELD(arg1, s8 *, 4) = 0xFE;
        FIELD(arg1, u8 *, 5) = (*(u8 *)(sp10 + 0x3));
        FIELD(arg1, u8 *, 6) = (*(u8 *)(sp10 + 0x4));
        FIELD(arg1, u8 *, 7) = (*(u8 *)(sp10 + 0x5));
        return 0;
    }
    return -0x111;
}

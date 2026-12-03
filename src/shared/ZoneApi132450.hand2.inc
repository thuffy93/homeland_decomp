// Hand-written part 2 of ZoneApi132450.cpp (batch 52). Names are
// placeholders (alone address). Included last: the .rodata constants of
// the earlier parts must keep their order until the unit is complete.

#define ZHANG() for (;;)

// Offsets in SZone that are 0x40 higher in the server.
#ifdef MODULE_SERVER
#define ZOFF(x) ((x) + 0x40)
#else
#define ZOFF(x) (x)
#endif

class SAccountPlayer;
class SZone {
public:
    void DropPlayer(SAccountPlayer* player);
};
extern "C" int lbl_804D6DA4;

// The zone's marked IDs (cleared by Zone1338B8).
struct MarkEntry {
    u16 mId;
    u8 mHit;
};
#define sMarkCount (*(u16*)&SBD_A9622)
#define sMarks ((MarkEntry*)&SBD_A9624)

u8* Zone132450(int id) {
    u8* c = (u8*)SBC_103EFC((void*)SBC_11AA58(), id);
    return c ? c + 0x60 : 0;
}

void* Zone132CB4(int a, f32 f) {
    return SBC_132AF8(SBC_80006BD0(), f, a);
}

s8* Zone132DB4() {
    int self = SBC_11AA58();
    SBC_80006BD0();
    s8* p = SBC_C9BB4();
    if ((u32)self == *(u32*)(p + 0x110)) {
        return p + 0x60;
    }
    return 0;
}

// Server: a stub that hangs.
void Zone132FD4(int name) {
#ifdef MODULE_SERVER
    ZHANG();
#else
    if (lbl_804D6DA4 != 0) {
        SAccountPlayer* p = (SAccountPlayer*)SBC_C388C(SBC_11EA74(SBC_11EAB0(name)));
        ((SZone*)SBC_11AA58())->DropPlayer(p);
    } else {
        ZHANG();
    }
#endif
}

void Zone1338C8(int id) {
    if (sMarkCount < 0x20) {
        u16 i = sMarkCount++;
        sMarks[i].mId = id;
        sMarks[i].mHit = 0;
    }
}

static inline MarkEntry* MarkAt(int i) {
    return &((MarkEntry*)&SBD_A9624)[(u16)i];
}

void Zone133904(int id) {
    u16 n = sMarkCount;
    for (u16 i = 0; i < n; i++) {
        if (id == sMarks[i].mId) {
            MarkAt(i)->mHit = 1;
            return;
        }
    }
}

void Zone134220() {
    u8* self = (u8*)SBC_11AA58();
    *(u16*)(self + ZOFF(0x50C)) = 0xFFFF;
}

void Zone134320(s16 bit) {
    if ((u32)bit >= 0x146U) ZHANG();
    ((u8*)&SBD_57B4C)[(u32)bit >> 3] |= 1 << (bit & 7);
}

void Zone134390(s16 bit) {
    if ((u32)bit >= 0x146U) ZHANG();
    ((u8*)&SBD_57B20)[(u32)bit >> 3] |= 1 << (bit & 7);
}

void Zone1349DC(int a, int b, f32 x, f32 y) {
    Zone134A24(a, b, 0, x, y);
}

void Zone134A00(int a, int b, f32 x, f32 y) {
    Zone134B34(a, b, 0, x, y);
}

void Zone134E04(int on) {
    u8* self = (u8*)SBC_11AA58();
    self[ZOFF(0x53A)] = on != 0;
}

void Zone134E3C(int on) {
    u8* self = (u8*)SBC_11AA58();
    self[ZOFF(0x53B)] = on != 0;
}

void Zone136730(int on) {
    u8* self = (u8*)SBC_11AA58();
    if (on) {
        self[ZOFF(0x23C)] |= 1;
    } else {
        self[ZOFF(0x23C)] &= ~1;
    }
}

u8* Zone136780(void* p) {
    u8* q = (u8*)SBC_1017EC(p);
    return q ? q + ZOFF(0x2266C) : 0;
}

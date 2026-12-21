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
    // (part 3)
    void* SpawnObject(void* cls, int a, int dir, f32 x, f32 y);
    void Send288(struct Vec3* from, struct Vec3* to, f32 f);
    void Send289(struct Vec3* at, u32 a, u32 b);
    void Send28A(struct Vec3* at, u32 a, u32 b);
    void Send291(f32 f, u32 a, u32 b);
    void Send293(struct Vec3* at, f32 a, f32 b, f32 c, u32 d, u32 e);
    void Send295(struct Vec3* at);
    void SetColors01(const struct ZoneColor* a, const struct ZoneColor* b, int frames);
    void SetColors23(const struct ZoneColor* a, const struct ZoneColor* b, int frames);
    void SetFog(s16 frames, const struct ZoneColor* color, u8 on);
    void SlotsOn(u16 a, u16 b, u16 c, u16 d, u16 e);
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
    return !c ? 0 : c + 0x60;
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

static inline MarkEntry* MarkAt(int i) {
    return &((MarkEntry*)&SBD_A9624)[(u16)i];
}

void Zone1338C8(int id) {
    if (sMarkCount < 0x20) {
        u16 i = sMarkCount++;
        sMarks[i].mId = id;
        MarkAt(i)->mHit = 0;
    }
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
        ((s8*)self)[ZOFF(0x23C)] &= ~1;
    }
}

u8* Zone136780(void* p) {
    u8* q = (u8*)SBC_1017EC(p);
    return q ? q + ZOFF(0x2266C) : 0;
}

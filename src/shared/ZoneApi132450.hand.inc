// Hand-written part of ZoneApi132450.cpp (functions the generator can't do).
// Included by the generated source; tools/codegen/wrapdrive.py skips any
// function defined here. Names are placeholders (alone address).
// NONMATCHING (server only): Zone134A24 and Zone134B34 put the object ID in
// r29 instead of reusing the lookup's r30.

// The unit's .rodata starts with constants from a shared header (copies are
// in about 27 host units of each module); only their bytes are known.
static const u32 sZoneConsts[400] = {
    0x0, 0x0, 0x6, 0x0, 0xEBEBEBE6, 0x10101010, 0x1EC, 0x1EC,
    0x1EC, 0x1, 0x18, 0x10, 0x198, 0x4, 0x1, 0x4,
    0x1, 0x4, 0x1, 0xC, 0x1EC, 0x1EC, 0x1, 0x98,
    0x60, 0x58, 0x38, 0x3C, 0x28, 0x2C, 0x1EC, 0x1EC,
    0x1EC, 0x1EC, 0x2, 0x10, 0x1EC, 0x10, 0x1EC, 0x18,
    0xC, 0x10, 0x10, 0x10, 0x10, 0x1EC, 0x4, 0x4,
    0x4, 0x4, 0x4, 0x4, 0x8, 0x4, 0x4, 0xC,
    0x8, 0x8, 0xC, 0xC, 0x8, 0x2, 0x10, 0x20,
    0x4, 0xA0, 0xA0, 0xA0, 0xA4, 0xA0, 0x2, 0x2,
    0x2, 0x2, 0x4, 0xA0, 0x2, 0x2, 0x6, 0x28,
    0x2, 0x4, 0x4, 0x10, 0x24, 0x24, 0x28, 0x4,
    0x1EC, 0x1EC, 0x1EC, 0x6, 0x4, 0x2, 0x2, 0x4,
    0x6, 0x4, 0x6, 0x4, 0x2, 0xA, 0x8, 0x4,
    0x4, 0x2, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4,
    0x4, 0x24, 0xC, 0xC8, 0x1EC, 0x68, 0x6, 0xA,
    0x4, 0x4, 0x4, 0x6, 0x2, 0x8, 0x4, 0x2,
    0x4, 0x2, 0x18, 0x14, 0x18, 0x8, 0x10, 0x10,
    0x10, 0x2, 0x2, 0x14, 0x4, 0x4, 0xC, 0x4,
    0x28, 0x2, 0x2, 0x8, 0x4, 0x10, 0x4, 0x4,
    0x4, 0x2, 0x4, 0x2E, 0x2E, 0x2, 0x10, 0x4,
    0x34, 0x24, 0x1EC, 0x4, 0x2, 0x4, 0x8, 0x4,
    0x18, 0x2, 0x8, 0x4, 0x20, 0x1C, 0x2, 0x10,
    0x8, 0x24, 0x6, 0x6, 0x6, 0x4, 0x4, 0x4,
    0x2, 0x4, 0x50, 0x2, 0x4, 0x1EC, 0x1EC, 0x2,
    0x88, 0x6, 0x2, 0x60, 0x2, 0x38, 0xD4, 0x14,
    0xC4, 0x2, 0xC4, 0x6, 0x4, 0x4, 0x2, 0x2,
    0x2, 0x4, 0x8, 0x6, 0x2, 0x8, 0xC, 0x4,
    0x1EC, 0x1EC, 0x1EC, 0x6, 0x2, 0x4, 0x4, 0x1EC,
    0x2, 0xFE, 0x4, 0x6, 0x2, 0x2, 0x2, 0x18,
    0x18, 0xC, 0x10, 0xC, 0x10, 0xC, 0x10, 0xC,
    0x8, 0x4, 0x40, 0x6, 0x2, 0x4, 0x4, 0x4,
    0x4, 0x4, 0x2, 0x4, 0x2, 0x4, 0x1E, 0x4,
    0x8, 0x4, 0x4, 0x2, 0x2, 0x4, 0x2, 0x4,
    0x4, 0x1EC, 0x2, 0x2, 0x2, 0x8, 0x6, 0x6,
    0x1EC, 0x6, 0x10, 0x18, 0x1, 0x8, 0xA, 0x2,
    0x4, 0x8, 0x4, 0xC, 0x2, 0x4, 0x1, 0x1,
    0x2, 0x1, 0x4, 0x1C, 0x14, 0x14, 0xC, 0x8,
    0xC, 0x8, 0xC, 0x8, 0xC, 0x4, 0x20, 0x8,
    0xC, 0x4, 0x8, 0x4, 0x1, 0x1, 0x1, 0x8,
    0x4, 0x10, 0x2, 0x4, 0x8, 0x4, 0x1EC, 0x4,
    0x4, 0x4, 0x4, 0x4, 0x4, 0x8, 0x10, 0x10,
    0x10, 0x10, 0xC, 0xC, 0x1, 0x1, 0x1, 0x1,
    0x1, 0x1, 0x1, 0x8, 0x8, 0x1C, 0x18, 0xC,
    0x8, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1,
    0x2C, 0x1, 0x1, 0x2C, 0x1, 0x1, 0x2C, 0x28,
    0x2C, 0x28, 0x24, 0x8, 0x8, 0x8, 0x1, 0x8,
    0x8, 0x4, 0x1, 0x4, 0x1, 0x1, 0x8, 0x4,
    0x8, 0x2, 0x1, 0x8, 0x4, 0x4, 0x1, 0x10,
    0x1, 0x4, 0x1, 0x8, 0x1, 0x1EC, 0x259FFFF, 0x259FFFF,
    0x6000, 0x6000, 0xC000, 0x4000, 0x10000, 0x4000, 0x14000, 0xC000,
};

// The current self's script class list.
#ifdef MODULE_SERVER
#define SELF_CLASSES 0x580
#else
#define SELF_CLASSES 0x540
#endif

// An angle (radians) to one of 16 directions; the original rounds with pi/16.
static inline int ToDir16(f32 angle) {
    return (int)(0.19634955f + 16.0f * angle / 6.2831855f) % 16;
}

void Zone132498(int p0, int p1, int p2, f32 angle) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_103524((void*)self, (void*)cls, p1, ToDir16(angle), (u16)p2, 0);
}

void Zone132630(int p0, int p1, int p2, f32 angle) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_1035A4((void*)self, (void*)cls, p1, ToDir16(angle), (u16)p2, 0);
}

void Zone1327C8(int p0, int p1, int p2, f32 angle) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_103624((void*)self, (void*)cls, p1, ToDir16(angle), (u16)p2, 0);
}

void Zone132960(int p0, int p1, int p2, f32 angle) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_1036A4((void*)self, (void*)cls, p1, ToDir16(angle), (u16)p2, 0);
}

void Zone132550(int p0, int p1, f32 angle, f32 f1, f32 f2) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_1034E8((void*)self, (void*)cls, p1, ToDir16(angle), 0, f1, f2);
}

void Zone1326E8(int p0, int p1, f32 angle, f32 f1, f32 f2) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_103568((void*)self, (void*)cls, p1, ToDir16(angle), 0, f1, f2);
}

void Zone132880(int p0, int p1, f32 angle, f32 f1, f32 f2) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_1035E8((void*)self, (void*)cls, p1, ToDir16(angle), 0, f1, f2);
}

void Zone132A18(int p0, int p1, f32 angle, f32 f1, f32 f2) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_103668((void*)self, (void*)cls, p1, ToDir16(angle), 0, f1, f2);
}

void Zone132E00(int p0, int p1, int p2, int p3, int p4, int p5, f32 angle) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_10378C((void*)self, (void*)cls, p1, ToDir16(angle), (u16)p2, (u8)p3, p4, (u16)p5);
}

// The message stream: direct calls in alone, virtual in the server.
#ifdef MODULE_SERVER
struct HostStream {
    virtual void V8();
    virtual void WriteU8(u8 v);
    virtual void WriteS16(u16 v);
    virtual void V14();
    virtual void WriteFloat(f32 v);
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void WriteU32(int v);
};
#define STREAM ((HostStream*)SBD_4ACB8)
#define SEND_U8(x) STREAM->WriteU8(x)
#define SEND_S16(x) STREAM->WriteS16(x)
#define SEND_F32(x) STREAM->WriteFloat(x)
#define SEND_U32(x) STREAM->WriteU32(x)
#else
#define SEND_U8(x) SBC_80018A7C(SBD_4ACB8, x)
#define SEND_S16(x) SBC_80018A94(SBD_4ACB8, x)
#define SEND_F32(x) SBC_80018B2C(SBD_4ACB8, x)
#define SEND_U32(x) SBC_80018ACC(SBD_4ACB8, x)
#endif

// Seconds to frames (30 per second).
#define FRAMES(t) (int)(30.0f * (t))

void Zone134500(f32 time) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2A5)) {
        SEND_U32(FRAMES(time));
        SBC_A3668();
    }
}

void Zone134574(f32 time) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2A6)) {
        SEND_U32(FRAMES(time));
        SBC_A3668();
    }
}

void Zone1345E8(f32 time) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2A7)) {
        SEND_U32(FRAMES(time));
        SBC_A3668();
    }
}

void Zone13465C(f32 time) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2A8)) {
        SEND_U32(FRAMES(time));
        SBC_A3668();
    }
}

void Zone1346D0(f32 time) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2A9)) {
        SEND_U32(FRAMES(time));
        SBC_A3668();
    }
}

void Zone1347E4(int p0, int p1, int p2, f32 time, f32 f) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2AB)) {
        SEND_U32(FRAMES(time));
        SEND_F32(f);
        SEND_U8((u8)p0);
        SEND_S16((u16)p1);
        SEND_S16((u16)p2);
        SBC_A3668();
    }
}

void Zone1348E0(int p0, int p1, int p2, f32 time, f32 f) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2AC)) {
        SEND_U32(FRAMES(time));
        SEND_F32(f);
        SEND_U8((u8)p0);
        SEND_S16((u16)p1);
        SEND_S16((u16)p2);
        SBC_A3668();
    }
}

void Zone134A24(int p0, int p1, int p2, f32 time, f32 f) {
    int self = SBC_11AA58();
    int obj = SBC_11EA74(p1);
    SBC_A341C(self);
    obj = *(u16*)obj;
    u16 id = obj;
    if ((u8)SBC_A35EC(0x2AD)) {
        SEND_U32(FRAMES(time));
        SEND_F32(f);
        SEND_U8((u8)p0);
        SEND_S16(id);
        SEND_U8((u8)p2);
        SBC_A3668();
    }
}

void Zone134B34(int p0, int p1, int p2, f32 time, f32 f) {
    int self = SBC_11AA58();
    int obj = SBC_11EA74(p1);
    SBC_A341C(self);
    obj = *(u16*)obj;
    u16 id = obj;
    if ((u8)SBC_A35EC(0x2AE)) {
        SEND_U32(FRAMES(time));
        SEND_F32(f);
        SEND_U8((u8)p0);
        SEND_S16(id);
        SEND_U8((u8)p2);
        SBC_A3668();
    }
}

void Zone134C44(int p0, int p1, f32 time, f32 f) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2AF)) {
        SEND_U32(FRAMES(time));
        SEND_F32(f);
        SEND_U8((u8)p0);
        SEND_S16((u16)p1);
        SBC_A3668();
    }
}

void Zone134D24(int p0, int p1, f32 time, f32 f) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2B0)) {
        SEND_U32(FRAMES(time));
        SEND_F32(f);
        SEND_U8((u8)p0);
        SEND_S16((u16)p1);
        SBC_A3668();
    }
}

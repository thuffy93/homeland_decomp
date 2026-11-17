// The client's connection to the world host (port 9003). Docs:
// docs/PROTOCOL_PS.md (message tables), docs/NETWORK.md (transport).
#include "types.h"
#include "game/CSocket.h"
#include "game/NetMessage.h"

f32 NormalizeAngle(f32 angle);

static NetMessage* sCurMsg; // the message being dispatched

// Read n consecutive values into dst (the readers' counted loops).
static inline void ReadArrayU8(u8* dst, u32 n) {
    while (n--) {
        sCurMsg->ReadU8(dst);
        dst++;
    }
}
static inline void ReadArrayS8(s8* dst, u32 n) {
    while (n--) {
        sCurMsg->ReadS8(dst);
        dst++;
    }
}
static inline void ReadArrayU16(u16* dst, u32 n) {
    while (n--) {
        sCurMsg->ReadU16(dst);
        dst++;
    }
}
static inline void ReadArrayS16(s16* dst, u32 n) {
    while (n--) {
        sCurMsg->ReadS16(dst);
        dst++;
    }
}
static inline void ReadArrayS32(s32* dst, u32 n) {
    while (n--) {
        sCurMsg->ReadS32(dst);
        dst++;
    }
}
static inline void ReadArrayU32(u32* dst, u32 n) {
    while (n--) {
        sCurMsg->ReadU32(dst);
        dst++;
    }
}

static inline void ReadArrayAngle(f32* dst, u32 n) {
    while (n--) {
        f32 angle;
        sCurMsg->ReadF32(&angle);
        *dst = NormalizeAngle(angle);
        dst++;
    }
}

void PsHandlerStub0(u8* p) {}
void PsHandlerStub1(u8* p) {}
void PsHandlerStub2(u8* p) {}

void PsReadKind00(u8* p) {

}

void PsReadKind01(u8* p) {

}

void PsReadKind02(u8* p) {
    sCurMsg->ReadU16((u16*)p);
}

void PsReadKind03(u8* p) {
    sCurMsg->ReadU16((u16*)p);
}

void PsReadKind04(u8* p) {
    sCurMsg->ReadU16((u16*)p);
}

void PsReadKind05(u8* p) {
    sCurMsg->ReadU16((u16*)p);
}

void PsReadKind06(u8* p) {
    sCurMsg->ReadU16((u16*)p);
}

void PsReadKind07(u8* p) {
    sCurMsg->ReadU16((u16*)p);
}

void PsReadKind08(u8* p) {
    sCurMsg->ReadU16((u16*)p);
}

void PsReadKind09(u8* p) {
    sCurMsg->ReadU16((u16*)p);
}

void PsReadKind10(u8* p) {
    sCurMsg->ReadU16((u16*)p);
}

void PsReadKind11(u8* p) {

}

void PsReadKind12(u8* p) {

}

void PsReadKind13(u8* p) {

}

void PsReadKind14(u8* p) {

}

void PsRead_016E(u8* p) {

}

void PsRead_016F(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU8((u8*)(p + 0x8), 0xd);
    sCurMsg->ReadS8((s8*)(p + 0x15));
}

void PsRead_0170(u8* p) {
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadU16((u16*)(p + 0x8));
    sCurMsg->ReadS32((s32*)(p + 0xc));
}

void PsRead_0171(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    ReadArrayU8((u8*)(p + 0x4), *(s32*)(p + 0x0));
    sCurMsg->ReadU16((u16*)(p + 0x196));
}

void PsRead_0172(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_0173(u8* p) {

}

void PsRead_0174(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_0175(u8* p) {

}

void PsRead_0176(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_0177(u8* p) {

}

void PsRead_0178(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x8));
    sCurMsg->ReadU8((u8*)(p + 0x9));
}

void PsRead_017A(u8* p) {
    ReadArrayU8((u8*)(p + 0x0), 0x1ec);
}

void PsRead_017B(u8* p) {
    sCurMsg->ReadS8((s8*)p);
}

void PsRead_017C(u8* p) {
    f32 angle0;
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
    sCurMsg->ReadU16((u16*)(p + 0x10));
    sCurMsg->ReadU32((u32*)(p + 0x14));
    sCurMsg->ReadU8((u8*)(p + 0x18));
    sCurMsg->ReadS8((s8*)(p + 0x19));
    sCurMsg->ReadS8((s8*)(p + 0x1a));
    sCurMsg->ReadF32((f32*)(p + 0x1c));
    sCurMsg->ReadF32((f32*)(p + 0x20));
    sCurMsg->ReadS16((s16*)(p + 0x24));
    sCurMsg->ReadS16((s16*)(p + 0x26));
    sCurMsg->ReadU8((u8*)(p + 0x28));
    sCurMsg->ReadS32((s32*)(p + 0x2c));
    sCurMsg->ReadU32((u32*)(p + 0x30));
    ReadArrayU8((u8*)(p + 0x34), 0x2e);
    ReadArrayU8((u8*)(p + 0x62), 0x4);
    sCurMsg->ReadU32((u32*)(p + 0x68));
    ReadArrayU16((u16*)(p + 0x6c), 0x8);
    ReadArrayS8((s8*)(p + 0x7c), 0x3);
    sCurMsg->ReadS8((s8*)(p + 0x7f));
    sCurMsg->ReadU8((u8*)(p + 0x80));
    sCurMsg->ReadS32((s32*)(p + 0x84));
    sCurMsg->ReadS16((s16*)(p + 0x88));
    sCurMsg->ReadU16((u16*)(p + 0x8a));
    sCurMsg->ReadU8((u8*)(p + 0x8c));
    sCurMsg->ReadS8((s8*)(p + 0x8d));
    sCurMsg->ReadS8((s8*)(p + 0x8e));
    sCurMsg->ReadU8((u8*)(p + 0x8f));
    sCurMsg->ReadS8((s8*)(p + 0x90));
    sCurMsg->ReadS32((s32*)(p + 0x94));
}

void PsRead_017D(u8* p) {
    f32 angle0;
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
    sCurMsg->ReadU16((u16*)(p + 0x10));
    sCurMsg->ReadU32((u32*)(p + 0x14));
    sCurMsg->ReadU8((u8*)(p + 0x18));
    sCurMsg->ReadS8((s8*)(p + 0x19));
    sCurMsg->ReadS8((s8*)(p + 0x1a));
    sCurMsg->ReadF32((f32*)(p + 0x1c));
    sCurMsg->ReadF32((f32*)(p + 0x20));
    sCurMsg->ReadS16((s16*)(p + 0x24));
    sCurMsg->ReadS16((s16*)(p + 0x26));
    sCurMsg->ReadU8((u8*)(p + 0x28));
    ReadArrayU8((u8*)(p + 0x29), 0x2e);
    sCurMsg->ReadU32((u32*)(p + 0x58));
    sCurMsg->ReadS8((s8*)(p + 0x5c));
}

void PsRead_017E(u8* p) {
    f32 angle0;
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
    sCurMsg->ReadU16((u16*)(p + 0x10));
    sCurMsg->ReadU32((u32*)(p + 0x14));
    sCurMsg->ReadU8((u8*)(p + 0x18));
    sCurMsg->ReadS8((s8*)(p + 0x19));
    sCurMsg->ReadS8((s8*)(p + 0x1a));
    sCurMsg->ReadF32((f32*)(p + 0x1c));
    sCurMsg->ReadF32((f32*)(p + 0x20));
    sCurMsg->ReadU8((u8*)(p + 0x24));
    sCurMsg->ReadS16((s16*)(p + 0x26));
    sCurMsg->ReadS16((s16*)(p + 0x28));
    sCurMsg->ReadU8((u8*)(p + 0x2a));
    sCurMsg->ReadS32((s32*)(p + 0x2c));
    ReadArrayU8((u8*)(p + 0x30), 0xd);
    ReadArrayU16((u16*)(p + 0x3e), 0x3);
    sCurMsg->ReadS32((s32*)(p + 0x44));
    ReadArrayU8((u8*)(p + 0x48), 0x4);
    sCurMsg->ReadU32((u32*)(p + 0x4c));
    sCurMsg->ReadU8((u8*)(p + 0x50));
    sCurMsg->ReadU16((u16*)(p + 0x52));
    sCurMsg->ReadU8((u8*)(p + 0x54));
    sCurMsg->ReadS8((s8*)(p + 0x55));
    sCurMsg->ReadU8((u8*)(p + 0x56));
    sCurMsg->ReadU8((u8*)(p + 0x57));
}

void PsRead_017F(u8* p) {
    f32 angle0;
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
    sCurMsg->ReadF32((f32*)(p + 0x10));
    sCurMsg->ReadU16((u16*)(p + 0x14));
    sCurMsg->ReadU32((u32*)(p + 0x18));
    sCurMsg->ReadU8((u8*)(p + 0x1c));
    sCurMsg->ReadS8((s8*)(p + 0x1d));
    sCurMsg->ReadS8((s8*)(p + 0x1e));
    sCurMsg->ReadF32((f32*)(p + 0x20));
    sCurMsg->ReadF32((f32*)(p + 0x24));
    sCurMsg->ReadU8((u8*)(p + 0x28));
    sCurMsg->ReadS16((s16*)(p + 0x2a));
    sCurMsg->ReadU32((u32*)(p + 0x2c));
    sCurMsg->ReadS8((s8*)(p + 0x30));
    sCurMsg->ReadS8((s8*)(p + 0x31));
    sCurMsg->ReadU8((u8*)(p + 0x32));
    sCurMsg->ReadU16((u16*)(p + 0x34));
    sCurMsg->ReadU8((u8*)(p + 0x36));
    sCurMsg->ReadS8((s8*)(p + 0x37));
}

void PsRead_0180(u8* p) {
    f32 angle0;
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
    sCurMsg->ReadF32((f32*)(p + 0x10));
    sCurMsg->ReadU16((u16*)(p + 0x14));
    sCurMsg->ReadU32((u32*)(p + 0x18));
    sCurMsg->ReadU8((u8*)(p + 0x1c));
    sCurMsg->ReadS8((s8*)(p + 0x1d));
    sCurMsg->ReadS8((s8*)(p + 0x1e));
    sCurMsg->ReadF32((f32*)(p + 0x20));
    sCurMsg->ReadF32((f32*)(p + 0x24));
    sCurMsg->ReadU8((u8*)(p + 0x28));
    sCurMsg->ReadS16((s16*)(p + 0x2a));
    sCurMsg->ReadU16((u16*)(p + 0x2c));
    sCurMsg->ReadU32((u32*)(p + 0x30));
    sCurMsg->ReadU16((u16*)(p + 0x34));
    sCurMsg->ReadU8((u8*)(p + 0x36));
    sCurMsg->ReadS8((s8*)(p + 0x37));
    sCurMsg->ReadS8((s8*)(p + 0x38));
}

void PsRead_0181(u8* p) {
    f32 angle0;
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
    sCurMsg->ReadU16((u16*)(p + 0x10));
    sCurMsg->ReadU32((u32*)(p + 0x14));
    sCurMsg->ReadU8((u8*)(p + 0x18));
    sCurMsg->ReadS8((s8*)(p + 0x19));
    sCurMsg->ReadS8((s8*)(p + 0x1a));
    sCurMsg->ReadF32((f32*)(p + 0x1c));
    sCurMsg->ReadF32((f32*)(p + 0x20));
    sCurMsg->ReadU8((u8*)(p + 0x24));
}

void PsRead_0182(u8* p) {
    f32 angle0;
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
    sCurMsg->ReadU16((u16*)(p + 0x10));
    sCurMsg->ReadU32((u32*)(p + 0x14));
    sCurMsg->ReadU8((u8*)(p + 0x18));
    sCurMsg->ReadS8((s8*)(p + 0x19));
    sCurMsg->ReadS8((s8*)(p + 0x1a));
    sCurMsg->ReadF32((f32*)(p + 0x1c));
    sCurMsg->ReadF32((f32*)(p + 0x20));
    sCurMsg->ReadU8((u8*)(p + 0x24));
    sCurMsg->ReadU16((u16*)(p + 0x26));
    sCurMsg->ReadU16((u16*)(p + 0x28));
}

void PsRead_0187(u8* p) {

}

void PsRead_0188(u8* p) {
    f32 angle0;
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
}

void PsRead_018A(u8* p) {
    f32 angle0;
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
}

void PsRead_018C(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
    sCurMsg->ReadF32((f32*)(p + 0x10));
    sCurMsg->ReadS8((s8*)(p + 0x14));
}

void PsRead_018D(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
}

void PsRead_018E(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
}

void PsRead_018F(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
}

void PsRead_0190(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
}

void PsRead_0191(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
}

void PsRead_0193(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_0194(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_0195(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_0196(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_0197(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_0198(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_0199(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
}

void PsRead_019A(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
}

void PsRead_019B(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
}

void PsRead_019C(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadS16((s16*)(p + 0x8));
    sCurMsg->ReadS16((s16*)(p + 0xa));
}

void PsRead_019D(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0x4) = NormalizeAngle(angle0);
}

void PsRead_019E(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0x4) = NormalizeAngle(angle0);
}

void PsRead_019F(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0x4) = NormalizeAngle(angle0);
    sCurMsg->ReadF32((f32*)(p + 0x8));
}

void PsRead_01A0(u8* p) {
    f32 angle0;
    sCurMsg->ReadS16((s16*)(p + 0x2));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0x4) = NormalizeAngle(angle0);
    sCurMsg->ReadF32((f32*)(p + 0x8));
}

void PsRead_01A1(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0x4) = NormalizeAngle(angle0);
}

void PsRead_01A2(u8* p) {

}

void PsRead_01A3(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
}

void PsRead_01A4(u8* p) {
    f32 angle0;
    f32 angle1;
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
    sCurMsg->ReadU16((u16*)(p + 0x10));
    sCurMsg->ReadF32((f32*)(p + 0x14));
    sCurMsg->ReadF32((f32*)(p + 0x18));
    sCurMsg->ReadF32(&angle1);
    *(f32*)(p + 0x1c) = NormalizeAngle(angle1);
}

void PsRead_01A5(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_01A6(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU8((u8*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_01A7(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU8((u8*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_01A8(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU8((u8*)(p + 0x8), *(s32*)(p + 0x4));
    sCurMsg->ReadS8((s8*)(p + 0x9e));
}

void PsRead_01A9(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU8((u8*)(p + 0x8), *(s32*)(p + 0x4));
    sCurMsg->ReadU16((u16*)(p + 0x9e));
    sCurMsg->ReadS8((s8*)(p + 0xa0));
    sCurMsg->ReadS8((s8*)(p + 0xa1));
}

void PsRead_01AA(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU8((u8*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_01AB(u8* p) {

}

void PsRead_01AC(u8* p) {

}

void PsRead_01AD(u8* p) {

}

void PsRead_01AE(u8* p) {

}

void PsRead_01AF(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
    sCurMsg->ReadS8((s8*)(p + 0x3));
}

void PsRead_01B0(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU8((u8*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_01B1(u8* p) {

}

void PsRead_01B2(u8* p) {

}

void PsRead_01B3(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
}

void PsRead_01B4(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
    ReadArrayU8((u8*)(p + 0xc), *(s32*)(p + 0x8));
}

void PsRead_01B5(u8* p) {

}

void PsRead_01B6(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_01B7(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_01B8(u8* p) {
    f32 angle0;
    sCurMsg->ReadS8((s8*)(p + 0x2));
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
}

void PsRead_01B9(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU8((u8*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_01BA(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU8((u8*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_01BB(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
    ReadArrayU8((u8*)(p + 0xc), *(s32*)(p + 0x8));
}

void PsRead_01BC(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_01C0(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    sCurMsg->ReadU8((u8*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x5));
}

void PsRead_01C1(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadS8((s8*)(p + 0x3));
}

void PsRead_01C2(u8* p) {

}

void PsRead_01C3(u8* p) {

}

void PsRead_01C4(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_01C5(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadS8((s8*)(p + 0x4));
}

void PsRead_01C6(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_01C7(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadS8((s8*)(p + 0x3));
    sCurMsg->ReadS8((s8*)(p + 0x4));
}

void PsRead_01C8(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_01C9(u8* p) {

}

void PsRead_01CA(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadS16((s16*)(p + 0x6));
    sCurMsg->ReadU8((u8*)(p + 0x8));
}

void PsRead_01CB(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x6));
    sCurMsg->ReadU8((u8*)(p + 0x7));
}

void PsRead_01CC(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_01CD(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01CE(u8* p) {

}

void PsRead_01CF(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01D0(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01D1(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01D2(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01D3(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
    sCurMsg->ReadS8((s8*)(p + 0x3));
}

void PsRead_01D4(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01D5(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01D6(u8* p) {
    f32 angle0;
    f32 angle1;
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0x4) = NormalizeAngle(angle0);
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32((f32*)(p + 0xc));
    sCurMsg->ReadU16((u16*)(p + 0x10));
    sCurMsg->ReadF32(&angle1);
    *(f32*)(p + 0x14) = NormalizeAngle(angle1);
    sCurMsg->ReadF32((f32*)(p + 0x18));
    sCurMsg->ReadF32((f32*)(p + 0x1c));
    sCurMsg->ReadS8((s8*)(p + 0x20));
}

void PsRead_01D7(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0x4) = NormalizeAngle(angle0);
    sCurMsg->ReadU8((u8*)(p + 0x8));
    sCurMsg->ReadU8((u8*)(p + 0x9));
}

void PsRead_01D8(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayAngle((f32*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_01DA(u8* p) {
    sCurMsg->ReadU32((u32*)(p + 0x4));
    ReadArrayU16((u16*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_01DB(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadS8((s8*)(p + 0x4));
}

void PsRead_01DC(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadS16((s16*)(p + 0x6));
    sCurMsg->ReadS8((s8*)(p + 0x8));
}

void PsRead_01DD(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01DE(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01DF(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_01E0(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
}

void PsRead_01E1(u8* p) {

}

void PsRead_01E2(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadS16((s16*)(p + 0x6));
}

void PsRead_01E3(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_01E4(u8* p) {

}

void PsRead_01E5(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01E6(u8* p) {

}

void PsRead_01E7(u8* p) {
    sCurMsg->ReadU32((u32*)(p + 0x4));
    sCurMsg->ReadS16((s16*)(p + 0x8));
    sCurMsg->ReadS16((s16*)(p + 0xa));
    sCurMsg->ReadF32((f32*)(p + 0xc));
    sCurMsg->ReadU8((u8*)(p + 0x10));
    sCurMsg->ReadU8((u8*)(p + 0x11));
    sCurMsg->ReadU8((u8*)(p + 0x12));
    sCurMsg->ReadU8((u8*)(p + 0x13));
    sCurMsg->ReadS8((s8*)(p + 0x14));
    sCurMsg->ReadS8((s8*)(p + 0x15));
}

void PsRead_01E8(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32((f32*)(p + 0xc));
    sCurMsg->ReadS16((s16*)(p + 0x10));
    sCurMsg->ReadS8((s8*)(p + 0x12));
}

void PsRead_01E9(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadS16((s16*)(p + 0x8));
    sCurMsg->ReadF32((f32*)(p + 0xc));
    sCurMsg->ReadF32((f32*)(p + 0x10));
    sCurMsg->ReadS8((s8*)(p + 0x14));
    sCurMsg->ReadU8((u8*)(p + 0x15));
}

void PsRead_01EA(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
}

void PsRead_01EB(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32((f32*)(p + 0xc));
}

void PsRead_01EC(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadS16((s16*)(p + 0xc));
}

void PsRead_01ED(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadS16((s16*)(p + 0xc));
}

void PsRead_01EE(u8* p) {

}

void PsRead_01EF(u8* p) {

}

void PsRead_01F0(u8* p) {
    sCurMsg->ReadU32((u32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32((f32*)(p + 0xc));
    sCurMsg->ReadF32((f32*)(p + 0x10));
}

void PsRead_01F1(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_01F2(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_01F3(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x8));
    sCurMsg->ReadS16((s16*)(p + 0xa));
}

void PsRead_01F4(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01F5(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadU32((u32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
    ReadArrayU8((u8*)(p + 0xc), *(s32*)(p + 0x8));
}

void PsRead_01F6(u8* p) {

}

void PsRead_01F7(u8* p) {

}

void PsRead_01F8(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
}

void PsRead_01F9(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
}

void PsRead_01FA(u8* p) {
    ReadArrayU8((u8*)(p + 0x2), 0xd);
}

void PsRead_01FB(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01FC(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01FD(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_01FE(u8* p) {

}

void PsRead_01FF(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_0200(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    ReadArrayU16((u16*)(p + 0x4), *(s16*)(p + 0x2));
}

void PsRead_0201(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    ReadArrayU16((u16*)(p + 0x4), *(s16*)(p + 0x2));
}

void PsRead_0202(u8* p) {

}

void PsRead_0203(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
}

void PsRead_0204(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
    sCurMsg->ReadU8((u8*)(p + 0x3));
}

void PsRead_0205(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
    sCurMsg->ReadS8((s8*)(p + 0x3));
    ReadArrayU8((u8*)(p + 0x4), *(s8*)(p + 0x3));
    sCurMsg->ReadS8((s8*)(p + 0x32));
}

void PsRead_0206(u8* p) {
    f32 angle0;
    f32 angle1;
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
    sCurMsg->ReadU16((u16*)(p + 0x10));
    sCurMsg->ReadF32((f32*)(p + 0x14));
    sCurMsg->ReadF32((f32*)(p + 0x18));
    sCurMsg->ReadF32(&angle1);
    *(f32*)(p + 0x1c) = NormalizeAngle(angle1);
    sCurMsg->ReadU8((u8*)(p + 0x20));
}

void PsRead_0208(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_0209(u8* p) {

}

void PsRead_020A(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_020B(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadU16((u16*)(p + 0x4));
    sCurMsg->ReadS8((s8*)(p + 0x6));
    sCurMsg->ReadS8((s8*)(p + 0x7));
}

void PsRead_020C(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_020D(u8* p) {
    sCurMsg->ReadU32((u32*)(p + 0x4));
    sCurMsg->ReadS16((s16*)(p + 0x8));
    sCurMsg->ReadS16((s16*)(p + 0xa));
    sCurMsg->ReadF32((f32*)(p + 0xc));
    sCurMsg->ReadU8((u8*)(p + 0x10));
    sCurMsg->ReadU8((u8*)(p + 0x11));
    sCurMsg->ReadU8((u8*)(p + 0x12));
    sCurMsg->ReadU8((u8*)(p + 0x13));
    sCurMsg->ReadS8((s8*)(p + 0x14));
    sCurMsg->ReadS8((s8*)(p + 0x15));
}

void PsRead_020E(u8* p) {

}

void PsRead_020F(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0x4) = NormalizeAngle(angle0);
}

void PsRead_0210(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_0211(u8* p) {
    sCurMsg->ReadU32((u32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
    ReadArrayU8((u8*)(p + 0xc), *(s32*)(p + 0x8));
    sCurMsg->ReadS8((s8*)(p + 0x1f));
}

void PsRead_0212(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
    sCurMsg->ReadU16((u16*)(p + 0x10));
    sCurMsg->ReadF32((f32*)(p + 0x14));
    sCurMsg->ReadF32((f32*)(p + 0x18));
}

void PsRead_0213(u8* p) {

}

void PsRead_0214(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
}

void PsRead_0215(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_0216(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU8((u8*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_0217(u8* p) {
    ReadArrayU8((u8*)(p + 0x2), 0x4);
}

void PsRead_0218(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
}

void PsRead_0219(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
    sCurMsg->ReadU16((u16*)(p + 0x4));
}

void PsRead_021A(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
    sCurMsg->ReadS8((s8*)(p + 0x3));
}

void PsRead_021B(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_021C(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_021D(u8* p) {

}

void PsRead_021E(u8* p) {
    u8 flag;
    sCurMsg->ReadU8(&flag);
    *(u8*)(p + 0x2) = flag != 0;
}

void PsRead_021F(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x8));
    ReadArrayU16((u16*)(p + 0xa), *(u8*)(p + 0x8));
    ReadArrayU16((u16*)(p + 0x26), *(u8*)(p + 0x8));
    ReadArrayU8((u8*)(p + 0x42), *(u8*)(p + 0x8));
}

void PsRead_0220(u8* p) {

}

void PsRead_0221(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_0224(u8* p) {

}

void PsRead_0225(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
    ReadArrayU8((u8*)(p + 0xc), *(s32*)(p + 0x8));
}

void PsRead_0226(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
}

void PsRead_0227(u8* p) {

}

void PsRead_0228(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
    ReadArrayU16((u16*)(p + 0x4), *(s8*)(p + 0x2));
    ReadArrayS32((s32*)(p + 0x24), *(s8*)(p + 0x2));
}

void PsRead_0229(u8* p) {

}

void PsRead_022A(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU8((u8*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_022B(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadS16((s16*)(p + 0x8));
    sCurMsg->ReadS16((s16*)(p + 0xa));
    sCurMsg->ReadS32((s32*)(p + 0xc));
    sCurMsg->ReadS32((s32*)(p + 0x10));
    ReadArrayU8((u8*)(p + 0x14), *(s32*)(p + 0x10));
    sCurMsg->ReadS32((s32*)(p + 0x90));
    ReadArrayU8((u8*)(p + 0x94), *(s32*)(p + 0x90));
    sCurMsg->ReadU8((u8*)(p + 0xd1));
}

void PsRead_022C(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
    sCurMsg->ReadS32((s32*)(p + 0xc));
    sCurMsg->ReadS32((s32*)(p + 0x10));
}

void PsRead_022D(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
    ReadArrayU8((u8*)(p + 0xc), *(s32*)(p + 0x8));
}

void PsRead_022E(u8* p) {

}

void PsRead_022F(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
    ReadArrayU8((u8*)(p + 0xc), *(s32*)(p + 0x8));
}

void PsRead_0230(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
}

void PsRead_0231(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_0232(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_0233(u8* p) {

}

void PsRead_0234(u8* p) {

}

void PsRead_0235(u8* p) {

}

void PsRead_0236(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_0237(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadU16((u16*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x6));
}

void PsRead_0238(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadS8((s8*)(p + 0x4));
}

void PsRead_0239(u8* p) {

}

void PsRead_023A(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_023B(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadS16((s16*)(p + 0x8));
}

void PsRead_023C(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_0240(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadS8((s8*)(p + 0x4));
}

void PsRead_0241(u8* p) {

}

void PsRead_0242(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_0243(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_0245(u8* p) {

}

void PsRead_0246(u8* p) {
    ReadArrayU8((u8*)(p + 0x2), 0xfb);
}

void PsRead_0247(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_0248(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadS8((s8*)(p + 0x4));
}

void PsRead_0249(u8* p) {

}

void PsRead_024A(u8* p) {

}

void PsRead_024B(u8* p) {

}

void PsRead_024C(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32((f32*)(p + 0xc));
    sCurMsg->ReadS32((s32*)(p + 0x10));
    sCurMsg->ReadS32((s32*)(p + 0x14));
}

void PsRead_024D(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32((f32*)(p + 0xc));
    sCurMsg->ReadS32((s32*)(p + 0x10));
    sCurMsg->ReadS32((s32*)(p + 0x14));
}

void PsRead_024E(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
}

void PsRead_024F(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
    sCurMsg->ReadS32((s32*)(p + 0xc));
}

void PsRead_0250(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
}

void PsRead_0251(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
    sCurMsg->ReadS32((s32*)(p + 0xc));
}

void PsRead_0252(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
}

void PsRead_0253(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
    sCurMsg->ReadS32((s32*)(p + 0xc));
}

void PsRead_0254(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
}

void PsRead_0255(u8* p) {
    sCurMsg->ReadF32((f32*)(p + 0x4));
}

void PsRead_0256(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
}

void PsRead_0257(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
    ReadArrayU8((u8*)(p + 0x4), *(s16*)(p + 0x2));
}

void PsRead_0258(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
    sCurMsg->ReadS16((s16*)(p + 0x4));
}

void PsRead_0259(u8* p) {

}

void PsRead_025A(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_025B(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_025C(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_025D(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
}

void PsRead_025E(u8* p) {
    sCurMsg->ReadS16((s16*)(p + 0x2));
}

void PsRead_025F(u8* p) {

}

void PsRead_0260(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_0261(u8* p) {

}

void PsRead_0262(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
    sCurMsg->ReadU8((u8*)(p + 0x3));
}

void PsRead_0263(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
    ReadArrayS8((s8*)(p + 0x3), *(s8*)(p + 0x2));
    ReadArrayS8((s8*)(p + 0x10), *(s8*)(p + 0x2));
}

void PsRead_0264(u8* p) {
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_0265(u8* p) {
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_0266(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_0267(u8* p) {
    sCurMsg->ReadS8((s8*)(p + 0x2));
}

void PsRead_0268(u8* p) {

}

void PsRead_0269(u8* p) {

}

void PsRead_026A(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_026B(u8* p) {

}

void PsRead_026C(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_026D(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_026F(u8* p) {

}

void PsRead_0270(u8* p) {

}

void PsRead_0271(u8* p) {

}

void PsRead_0272(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadU16((u16*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x6));
}

void PsRead_0273(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadS8((s8*)(p + 0x4));
}

void PsRead_0274(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadU16((u16*)(p + 0x4));
}

void PsRead_0276(u8* p) {
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadU8((u8*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x5));
}

void PsRead_0277(u8* p) {
    f32 angle0;
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32(&angle0);
    *(f32*)(p + 0xc) = NormalizeAngle(angle0);
}

void PsRead_0278(u8* p) {
    ReadArrayU8((u8*)(p + 0x2), 0x15);
}

void PsRead_0279(u8* p) {
    sCurMsg->ReadS8((s8*)p);
}

void PsRead_027A(u8* p) {
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadS8((s8*)(p + 0x2));
    sCurMsg->ReadS8((s8*)(p + 0x3));
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_027B(u8* p) {
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadU16((u16*)(p + 0x2));
    sCurMsg->ReadU16((u16*)(p + 0x4));
    sCurMsg->ReadU16((u16*)(p + 0x6));
    sCurMsg->ReadU16((u16*)(p + 0x8));
}

void PsRead_027C(u8* p) {
    sCurMsg->ReadU16((u16*)p);
}

void PsRead_027D(u8* p) {
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_027E(u8* p) {
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
}

void PsRead_027F(u8* p) {
    sCurMsg->ReadF32((f32*)p);
}

void PsRead_0280(u8* p) {
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
}

void PsRead_0281(u8* p) {
    sCurMsg->ReadU16((u16*)p);
}

void PsRead_0282(u8* p) {
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadU8((u8*)(p + 0x3));
}

void PsRead_0283(u8* p) {

}

void PsRead_0284(u8* p) {

}

void PsRead_0285(u8* p) {
    sCurMsg->ReadS8((s8*)p);
    sCurMsg->ReadS8((s8*)(p + 0x1));
}

void PsRead_0286(u8* p) {
    u8 flag;
    sCurMsg->ReadU8(&flag);
    *(u8*)(p + 0x0) = flag != 0;
}

void PsRead_0287(u8* p) {
    u8 flag;
    sCurMsg->ReadU8(&flag);
    *(u8*)(p + 0x0) = flag != 0;
    sCurMsg->ReadU16((u16*)(p + 0x2));
}

void PsRead_0288(u8* p) {
    sCurMsg->ReadF32((f32*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32((f32*)(p + 0xc));
    sCurMsg->ReadF32((f32*)(p + 0x10));
    sCurMsg->ReadF32((f32*)(p + 0x14));
    sCurMsg->ReadF32((f32*)(p + 0x18));
}

void PsRead_0289(u8* p) {
    sCurMsg->ReadF32((f32*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadS32((s32*)(p + 0xc));
    sCurMsg->ReadS32((s32*)(p + 0x10));
}

void PsRead_028A(u8* p) {
    sCurMsg->ReadF32((f32*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadS32((s32*)(p + 0xc));
    sCurMsg->ReadS32((s32*)(p + 0x10));
}

void PsRead_028B(u8* p) {
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
}

void PsRead_028C(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_028D(u8* p) {
    sCurMsg->ReadF32((f32*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
}

void PsRead_028E(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_028F(u8* p) {
    sCurMsg->ReadF32((f32*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
}

void PsRead_0290(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_0291(u8* p) {
    sCurMsg->ReadF32((f32*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
}

void PsRead_0292(u8* p) {
    sCurMsg->ReadF32((f32*)p);
}

void PsRead_0293(u8* p) {
    sCurMsg->ReadF32((f32*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32((f32*)(p + 0xc));
    sCurMsg->ReadF32((f32*)(p + 0x10));
    sCurMsg->ReadF32((f32*)(p + 0x14));
    sCurMsg->ReadS32((s32*)(p + 0x18));
    sCurMsg->ReadS32((s32*)(p + 0x1c));
}

void PsRead_0294(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_0295(u8* p) {
    sCurMsg->ReadF32((f32*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadF32((f32*)(p + 0x8));
}

void PsRead_0296(u8* p) {
    sCurMsg->ReadF32((f32*)p);
}

void PsRead_0297(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_0298(u8* p) {
    sCurMsg->ReadF32((f32*)p);
}

void PsRead_0299(u8* p) {
    sCurMsg->ReadS8((s8*)p);
}

void PsRead_029A(u8* p) {
    sCurMsg->ReadS8((s8*)p);
}

void PsRead_029B(u8* p) {

}

void PsRead_029C(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_029D(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_029E(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadS32((s32*)(p + 0x8));
    sCurMsg->ReadS32((s32*)(p + 0xc));
}

void PsRead_029F(u8* p) {
    sCurMsg->ReadU16((u16*)p);
}

void PsRead_02A0(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_02A1(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_02A2(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_02A4(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_02A5(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_02A6(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_02A7(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_02A8(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_02A9(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_02AA(u8* p) {
    sCurMsg->ReadS16((s16*)p);
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadU8((u8*)(p + 0x3));
    sCurMsg->ReadU8((u8*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x5));
    sCurMsg->ReadU8((u8*)(p + 0x6));
}

void PsRead_02AB(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x8));
    sCurMsg->ReadU16((u16*)(p + 0xa));
    sCurMsg->ReadU16((u16*)(p + 0xc));
}

void PsRead_02AC(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x8));
    sCurMsg->ReadU16((u16*)(p + 0xa));
    sCurMsg->ReadU16((u16*)(p + 0xc));
}

void PsRead_02AD(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x8));
    sCurMsg->ReadU16((u16*)(p + 0xa));
    sCurMsg->ReadU8((u8*)(p + 0xc));
}

void PsRead_02AE(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x8));
    sCurMsg->ReadU16((u16*)(p + 0xa));
    sCurMsg->ReadU8((u8*)(p + 0xc));
}

void PsRead_02AF(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x8));
    sCurMsg->ReadU16((u16*)(p + 0xa));
}

void PsRead_02B0(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    sCurMsg->ReadF32((f32*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x8));
    sCurMsg->ReadU16((u16*)(p + 0xa));
}

void PsRead_02B1(u8* p) {
    sCurMsg->ReadS8((s8*)p);
}

void PsRead_02B2(u8* p) {
    sCurMsg->ReadS8((s8*)p);
}

void PsRead_02B3(u8* p) {

}

void PsRead_02B4(u8* p) {

}

void PsRead_02B5(u8* p) {

}

void PsRead_02B6(u8* p) {
    sCurMsg->ReadS8((s8*)p);
}

void PsRead_02B7(u8* p) {
    sCurMsg->ReadS8((s8*)p);
}

void PsRead_02B8(u8* p) {
    sCurMsg->ReadU8((u8*)p);
    sCurMsg->ReadU8((u8*)(p + 0x1));
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadU8((u8*)(p + 0x3));
    sCurMsg->ReadU8((u8*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x5));
    sCurMsg->ReadS16((s16*)(p + 0x6));
}

void PsRead_02B9(u8* p) {
    sCurMsg->ReadU8((u8*)p);
    sCurMsg->ReadU8((u8*)(p + 0x1));
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadU8((u8*)(p + 0x3));
    sCurMsg->ReadU8((u8*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x5));
    sCurMsg->ReadS16((s16*)(p + 0x6));
}

void PsRead_02BA(u8* p) {
    sCurMsg->ReadU32((u32*)p);
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadS16((s16*)(p + 0x6));
    sCurMsg->ReadF32((f32*)(p + 0x8));
    sCurMsg->ReadF32((f32*)(p + 0xc));
    sCurMsg->ReadF32((f32*)(p + 0x10));
    sCurMsg->ReadF32((f32*)(p + 0x14));
    sCurMsg->ReadU8((u8*)(p + 0x18));
    sCurMsg->ReadS8((s8*)(p + 0x19));
}

void PsRead_02BB(u8* p) {
    sCurMsg->ReadU32((u32*)p);
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadS16((s16*)(p + 0x6));
    sCurMsg->ReadU16((u16*)(p + 0x8));
    sCurMsg->ReadF32((f32*)(p + 0xc));
    sCurMsg->ReadF32((f32*)(p + 0x10));
    sCurMsg->ReadU8((u8*)(p + 0x14));
    sCurMsg->ReadS8((s8*)(p + 0x15));
}

void PsRead_02BC(u8* p) {
    sCurMsg->ReadU32((u32*)p);
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadS16((s16*)(p + 0x6));
    sCurMsg->ReadU8((u8*)(p + 0x8));
}

void PsRead_02BD(u8* p) {
    sCurMsg->ReadU32((u32*)p);
    sCurMsg->ReadS16((s16*)(p + 0x4));
}

void PsRead_02BE(u8* p) {

}

void PsRead_02BF(u8* p) {

}

void PsRead_02C0(u8* p) {
    sCurMsg->ReadS8((s8*)p);
}

void PsRead_02C1(u8* p) {
    sCurMsg->ReadS8((s8*)p);
}

void PsRead_02C2(u8* p) {

}

void PsRead_02C3(u8* p) {
    sCurMsg->ReadU8((u8*)p);
}

void PsRead_02C4(u8* p) {

}

void PsRead_02C5(u8* p) {
    sCurMsg->ReadS16((s16*)p);
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU16((u16*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_02C6(u8* p) {

}

void PsRead_02C7(u8* p) {

}

void PsRead_02C8(u8* p) {
    sCurMsg->ReadU8((u8*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU16((u16*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_02C9(u8* p) {

}

void PsRead_02CA(u8* p) {

}

void PsRead_02CB(u8* p) {
    sCurMsg->ReadU8((u8*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU16((u16*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_02CC(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    ReadArrayU16((u16*)(p + 0x4), *(s32*)(p + 0x0));
}

void PsRead_02CD(u8* p) {
    sCurMsg->ReadU8((u8*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
    ReadArrayU16((u16*)(p + 0x8), *(s32*)(p + 0x4));
}

void PsRead_02CE(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    ReadArrayU16((u16*)(p + 0x4), *(s32*)(p + 0x0));
}

void PsRead_02CF(u8* p) {
    sCurMsg->ReadU8((u8*)p);
    sCurMsg->ReadU8((u8*)(p + 0x1));
    sCurMsg->ReadS32((s32*)(p + 0x4));
    sCurMsg->ReadU8((u8*)(p + 0x8));
    sCurMsg->ReadU8((u8*)(p + 0x9));
    sCurMsg->ReadS32((s32*)(p + 0xc));
    sCurMsg->ReadU8((u8*)(p + 0x10));
    sCurMsg->ReadU8((u8*)(p + 0x11));
    sCurMsg->ReadS32((s32*)(p + 0x14));
    sCurMsg->ReadU8((u8*)(p + 0x18));
    sCurMsg->ReadU8((u8*)(p + 0x19));
    sCurMsg->ReadU8((u8*)(p + 0x1a));
    sCurMsg->ReadS32((s32*)(p + 0x1c));
    sCurMsg->ReadU8((u8*)(p + 0x20));
    sCurMsg->ReadS8((s8*)(p + 0x21));
    sCurMsg->ReadS8((s8*)(p + 0x22));
    sCurMsg->ReadS8((s8*)(p + 0x23));
}

void PsRead_02D0(u8* p) {
    sCurMsg->ReadU8((u8*)p);
    sCurMsg->ReadU8((u8*)(p + 0x1));
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_02D1(u8* p) {
    sCurMsg->ReadU8((u8*)p);
    sCurMsg->ReadU8((u8*)(p + 0x1));
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_02D2(u8* p) {
    sCurMsg->ReadU8((u8*)p);
    sCurMsg->ReadU8((u8*)(p + 0x1));
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_02D3(u8* p) {
    sCurMsg->ReadU8((u8*)p);
}

void PsRead_02D4(u8* p) {
    sCurMsg->ReadU8((u8*)p);
    sCurMsg->ReadU8((u8*)(p + 0x1));
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_02D5(u8* p) {
    sCurMsg->ReadU8((u8*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_02D6(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_02D7(u8* p) {
    sCurMsg->ReadS8((s8*)p);
}

void PsRead_02D8(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_02D9(u8* p) {

}

void PsRead_02DA(u8* p) {
    sCurMsg->ReadS8((s8*)p);
}

void PsRead_02DB(u8* p) {
    sCurMsg->ReadU8((u8*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_02DC(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_02DD(u8* p) {
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadU8((u8*)(p + 0x3));
    sCurMsg->ReadS16((s16*)(p + 0x4));
    sCurMsg->ReadS8((s8*)(p + 0x6));
}

void PsRead_02DE(u8* p) {
    sCurMsg->ReadU16((u16*)p);
}

void PsRead_02DF(u8* p) {

}

void PsRead_02E0(u8* p) {
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadU8((u8*)(p + 0x3));
    sCurMsg->ReadU8((u8*)(p + 0x4));
    sCurMsg->ReadS16((s16*)(p + 0x6));
}

void PsRead_02E1(u8* p) {
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadU8((u8*)(p + 0x2));
}

void PsRead_02E2(u8* p) {
    sCurMsg->ReadU16((u16*)p);
    sCurMsg->ReadU8((u8*)(p + 0x2));
    sCurMsg->ReadU8((u8*)(p + 0x3));
}

void PsRead_02E3(u8* p) {
    sCurMsg->ReadU8((u8*)p);
}

void PsRead_02E4(u8* p) {
    sCurMsg->ReadS32((s32*)p);
    ReadArrayU16((u16*)(p + 0x4), *(s32*)(p + 0x0));
}

void PsRead_02E5(u8* p) {

}

void PsRead_02E6(u8* p) {
    sCurMsg->ReadS32((s32*)p);
}

void PsRead_02E7(u8* p) {

}

void PsRead_02E8(u8* p) {
    sCurMsg->ReadS8((s8*)p);
    sCurMsg->ReadS32((s32*)(p + 0x4));
}

void PsRead_02E9(u8* p) {

}


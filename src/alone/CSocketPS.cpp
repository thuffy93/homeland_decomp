// alone.rel's copy of CSocketPS (local play; the host is in the same
// process). Same tables and dispatch as client/CSocketPS.cpp; its own
// message structs, so the 368 readers are generated separately
// (tools/gen_ps_readers.py --alone). NONMATCHING: PsOn_0171 as in client.
// alone.rel helpers used by the shared code
#define PS_FIND_OBJECT fn_2_44538
#define PS_GET_NET_STATE SocketStatus
#define PS_ON_MODE11 GameModeOnSaveSettings
#define PS_SYSTEM_TEXTS lbl_2_data_1AFB8
#define PS_WAIT_FRAME_TIME lbl_2_rodata_3AA24

#include "shared/CSocketPS_pre.inc"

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

extern "C" {
void PsOn_0270();
void PsOn_0271();
void PsOn_0272();
void PsOn_0273();
void PsOn_0274();
void PsOn_0275();
void PsOn_0276();
void PsOn_0277();
void SetNameFrom__8CCitizenFPCc(); // CCitizen::SetNameFrom (CCitizen.cpp), by its mangled name
void PsOn_025E();
void PsOn_025F();
void PsOn_0260();
void PsOn_0264();
void PsOn_0262();
void PsOn_0263();
void PsOn_0261();
void PsOn_0265();
void PsOn_0266();
void PsOn_0267();
void PsOn_0268();
void StartGuard();
void EndGuard();
void PsOn_0187();
void PsOn_0188();
void PsOn_018C();
void PsOn_018A();
void PsOn_018D();
void PsOn_018E();
void PsOn_018F();
void PsOn_0190();
void PsOn_0189();
void PsOn_018B();
void PsOn_0191();
void PsOn_0192();
void PsOn_0193();
void PsOn_0194();
void PsOn_0195();
void PsOn_0196();
void PsOn_0197();
void PsOn_0198();
void PsOn_01A6();
void PsOn_01A7();
void PsOn_01A8();
void PsOn_01A9();
void PsOn_01AB();
void PsOn_01AA();
void PsOn_01AC();
void PsOn_01AD();
void PsOn_01AE();
void PsOn_01AF();
void PsOn_01B0();
void PsOn_01B1();
void PsOn_01B2();
void PsOn_01B3();
void PsOn_019A();
void PsOn_019B();
void PsOn_019C();
void PsOn_0199();
void PsOn_019D();
void PsOn_019E();
void PsOn_019F();
void PsOn_01A0();
void PsOn_01A1();
void PsOn_01A2();
void PsOn_01A3();
void PsOn_01A4();
void PsOn_01A5();
void PsOn_01BE();
void PsOn_01BF();
void PsOn_01C0();
void PsOn_01C1();
void PsOn_01C2();
void PsOn_01C3();
void PsOn_01C4();
void PsOn_01C5();
void PsOn_01B4();
void PsOn_01B7();
void PsOn_01B8();
void PsOn_01B9();
void PsOn_01BA();
void PsOn_01BB();
void PsOn_01BC();
void PsOn_01BD();
void PsOn_01C6();
void PsOn_01C7();
void PsOn_01C8();
void PsOn_01C9();
void PsOn_01CA();
void PsOn_01CB();
void PsOn_01CC();
void PsOn_01CD();
void PsOn_01CE();
void PsOn_01CF();
void PsOn_01D0();
void PsOn_01D1();
void PsOn_01D2();
void PsOn_01D3();
void PsOn_01D4();
void PsOn_01D5();
void PsOn_01D6();
void PsOn_01D7();
void PsOn_01D8();
void PsOn_01D9();
void PsOn_01DA();
void PsOn_01DB();
void PsOn_01DC();
void PsOn_01DD();
void PsOn_01DE();
void PsOn_01DF();
void PsOn_01E0();
void PsOn_01E1();
void PsOn_01E2();
void PsOn_01E3();
void PsOn_01E4();
void PsOn_01E5();
void PsOn_01E6();
void PsOn_01E7();
void PsOn_01EA();
void PsOn_01EB();
void PsOn_01E8();
void PsOn_01E9();
void PsOn_01EC();
void PsOn_01ED();
void PsOn_01EE();
void PsOn_01EF();
void PsOn_01F0();
void PsOn_01F1();
void PsOn_01F2();
void PsOn_01F3();
void PsOn_01F4();
void PsOn_01F5();
void PsOn_01F6();
void PsOn_01F7();
void PsOn_01F8();
void PsOn_01F9();
void PsOn_017C();
void PsOn_017D();
void PsOn_017E();
void PsOn_017F();
void PsOn_0180();
void PsOn_0181();
void PsOn_0182();
void PsOn_0183();
void PsOn_0184();
void PsOn_0185();
void PsOn_0186();
// The monster handlers (CMonster.cpp, C++), by their mangled names.
void OnMonsterAttack__FP8CMonsterPC10MonsterMsg();
void OnMonsterBinders__FP8CMonsterPC10MonsterMsg();
void OnMonsterBindStart__FP8CMonsterPC10MonsterMsg();
void OnMonsterBindEnd__FP8CMonsterPC10MonsterMsg();
void OnMonsterHit__FP8CMonsterP9mpsStream();
void OnMonsterVanish__FP8CMonsterPC10MonsterMsg();
void PsOn_021C();
void PsOn_021D();
void PsOn_024C();
void PsOn_024D();
void PsOn_024E();
void PsOn_024F();
void PsOn_0250();
void PsOn_0251();
void PsOn_0252();
void PsOn_0253();
void PsOn_0254();
void PsOn_0255();
void PsOn_025D();
void PsOn_021F();
void PsOn_0220();
void PsOn_0221();
void PsOn_021E();
void PsOn_0222();
void PsOn_0223();
void PsOn_0227();
void PsOn_0225();
void PsOn_0226();
void PsOn_0228();
void PsOn_0229();
void PsOn_022A();
void PsOn_022C();
void PsOn_022B();
void PsOn_022D();
void PsOn_022E();
void PsOn_022F();
void PsOn_0230();
void PsOn_0231();
void PsOn_0232();
void PsOn_0233();
void PsOn_0234();
void PsOn_0235();
void PsOn_0236();
void PsOn_0237();
void PsOn_0238();
void PsOn_0239();
void PsOn_023A();
void PsOn_0240();
void PsOn_0241();
void PsOn_0242();
void PsOn_0243();
void PsOn_023B();
void PsOn_023C();
void PsOn_0244();
void PsOn_0245();
void PsOn_0246();
void PsOn_0247();
void PsOn_024A();
void PsOn_024B();
void PsOn_0248();
void PsOn_0249();
void PsOn_023D();
void PsOn_023E();
void PsOn_023F();
void PsOn_0256();
void PsOn_0257();
void PsOn_0258();
void PsOn_0259();
void PsOn_025A();
void PsOn_025B();
void PsOn_025C();
void PsOn_0224();
void PsOn_01FA();
void PsOn_01FB();
void PsOn_01FC();
void PsOn_01FD();
void PsOn_01FE();
void PsOn_01FF();
void PsOn_0200();
void PsOn_0201();
void PsOn_0202();
void PsOn_0203();
void PsOn_0204();
void PsOn_0205();
void PsOn_0211();
void PsOn_0206();
void PsOn_0207();
void PsOn_0208();
void PsOn_0209();
void PsOn_020A();
void PsOn_020B();
void PsOn_020D();
void PsOn_020E();
void PsOn_020C();
void PsOn_020F();
void PsOn_0210();
void PsOn_0214();
void PsOn_0215();
void PsOn_0216();
void PsOn_0218();
void PsOn_0212();
void PsOn_0213();
void PsOn_0219();
void PsOn_021A();
void PsOn_021B();
void PsOn_0217();
void fn_2_527A8();
void PsOn_0279();
void PsOn_027A();
void PsOn_027B();
void PsOn_027C();
void PsOn_027D();
void PsOn_027E();
void PsOn_027F();
void PsOn_0280();
void PsOn_0281();
void PsOn_0282();
void PsOn_0283();
void PsOn_0284();
void PsOn_0285();
void PsOn_0286();
void PsOn_0287();
void PsOn_0295();
void PsOn_0288();
void PsOn_0289();
void PsOn_028A();
void PsOn_028B();
void PsOn_028C();
void PsOn_028D();
void PsOn_028E();
void PsOn_028F();
void PsOn_0290();
void PsOn_0292();
void PsOn_0293();
void PsOn_0294();
void PsOn_0296();
void PsOn_0297();
void PsOn_0291();
void PsOn_0298();
void PsOn_0299();
void PsOn_029A();
void PsOn_02A4();
void PsOn_029B();
void PsOn_029C();
void PsOn_029D();
void PsOn_029E();
void PsOn_029F();
void PsOn_02A0();
void PsOn_02A1();
void PsOn_02A2();
void PsOn_02A3();
void PsOn_02A5();
void PsOn_02A6();
void PsOn_02A7();
void PsOn_02A8();
void PsOn_02A9();
void PsOn_02AA();
void PsOn_02AB();
void PsOn_02AC();
void PsOn_02AD();
void PsOn_02AE();
void PsOn_02AF();
void PsOn_02B0();
void PsOn_02B1();
void PsOn_02B2();
void PsOn_02B3();
void PsOn_02B4();
void PsOn_02B5();
void PsOn_02B6();
void PsOn_02B7();
void PsOn_02B8();
void PsOn_02B9();
void PsOn_02BA();
void PsOn_02BB();
void PsOn_02BC();
void PsOn_02BD();
void PsOn_02BE();
void PsOn_02BF();
void PsOn_02C0();
void PsOn_02C1();
void PsOn_02C2();
void PsOn_02C3();
void PsOn_02C4();
void PsOn_02C5();
void PsOn_02C6();
void PsOn_02C7();
void PsOn_02C8();
void PsOn_02C9();
void PsOn_02CA();
void PsOn_02CB();
void PsOn_02CC();
void PsOn_02CD();
void PsOn_02CE();
void PsOn_02D0();
void PsOn_02D1();
void PsOn_02D2();
void PsOn_02D3();
void PsOn_02D4();
void PsOn_02CF();
void PsOn_02D5();
void PsOn_02D6();
void PsOn_02D7();
void PsOn_02D8();
void PsOn_02D9();
void PsOn_02DA();
void PsOn_02DB();
void PsOn_02DC();
void PsOn_02DD();
void PsOn_02DE();
void PsOn_02DF();
void PsOn_02E0();
void PsOn_02E1();
void PsOn_02E2();
void PsOn_02E3();
void PsOn_02E4();
void PsOn_02E5();
}

PsReader sPsKindReaders[16] = {
    PsReadKind00,
    PsReadKind01,
    PsReadKind02,
    PsReadKind03,
    PsReadKind04,
    PsReadKind05,
    PsReadKind06,
    PsReadKind07,
    PsReadKind08,
    PsReadKind09,
    PsReadKind10,
    PsReadKind11,
    PsReadKind12,
    PsReadKind13,
    0,
    0,
};

PsMessageEntry sPsMessages[384] = {
    {0, 0, (PsHandler)PsHandlerStub0}, // 0x16b
    {0, 0, (PsHandler)PsHandlerStub1}, // 0x16c
    {0, 0, (PsHandler)PsHandlerStub2}, // 0x16d
    {0, PsRead_016E, (PsHandler)PsOn_016E}, // 0x16e
    {0, PsRead_016F, (PsHandler)PsOn_016F}, // 0x16f
    {0, PsRead_0170, (PsHandler)PsOn_0170}, // 0x170
    {0, PsRead_0171, (PsHandler)PsOn_0171}, // 0x171
    {0, PsRead_0172, (PsHandler)PsOn_0172}, // 0x172
    {0, PsRead_0173, (PsHandler)PsOn_0173}, // 0x173
    {0, PsRead_0174, (PsHandler)PsOn_0174}, // 0x174
    {0, PsRead_0175, (PsHandler)PsOn_0175}, // 0x175
    {0, PsRead_0176, (PsHandler)PsOn_0176}, // 0x176
    {0, PsRead_0177, (PsHandler)PsOn_0177}, // 0x177
    {0, PsRead_0178, (PsHandler)PsOn_0178}, // 0x178
    {0, 0, (PsHandler)PsOn_0179}, // 0x179
    {0, PsRead_017A, (PsHandler)PsOn_017A}, // 0x17a
    {0, PsRead_017B, (PsHandler)PsOn_017B}, // 0x17b
    {1, PsRead_017C, (PsHandler)PsOn_017C}, // 0x17c
    {1, PsRead_017D, (PsHandler)PsOn_017D}, // 0x17d
    {1, PsRead_017E, (PsHandler)PsOn_017E}, // 0x17e
    {1, PsRead_017F, (PsHandler)PsOn_017F}, // 0x17f
    {1, PsRead_0180, (PsHandler)PsOn_0180}, // 0x180
    {1, PsRead_0181, (PsHandler)PsOn_0181}, // 0x181
    {1, PsRead_0182, (PsHandler)PsOn_0182}, // 0x182
    {1, 0, (PsHandler)PsOn_0183}, // 0x183
    {1, 0, (PsHandler)PsOn_0184}, // 0x184
    {1, 0, (PsHandler)PsOn_0185}, // 0x185
    {1, 0, (PsHandler)PsOn_0186}, // 0x186
    {2, PsRead_0187, (PsHandler)PsOn_0187}, // 0x187
    {2, PsRead_0188, (PsHandler)PsOn_0188}, // 0x188
    {2, 0, (PsHandler)PsOn_0189}, // 0x189
    {2, PsRead_018A, (PsHandler)PsOn_018A}, // 0x18a
    {2, 0, (PsHandler)PsOn_018B}, // 0x18b
    {2, PsRead_018C, (PsHandler)PsOn_018C}, // 0x18c
    {2, PsRead_018D, (PsHandler)PsOn_018D}, // 0x18d
    {2, PsRead_018E, (PsHandler)PsOn_018E}, // 0x18e
    {2, PsRead_018F, (PsHandler)PsOn_018F}, // 0x18f
    {2, PsRead_0190, (PsHandler)PsOn_0190}, // 0x190
    {2, PsRead_0191, (PsHandler)PsOn_0191}, // 0x191
    {2, 0, (PsHandler)PsOn_0192}, // 0x192
    {2, PsRead_0193, (PsHandler)PsOn_0193}, // 0x193
    {2, PsRead_0194, (PsHandler)PsOn_0194}, // 0x194
    {2, PsRead_0195, (PsHandler)PsOn_0195}, // 0x195
    {2, PsRead_0196, (PsHandler)PsOn_0196}, // 0x196
    {2, PsRead_0197, (PsHandler)PsOn_0197}, // 0x197
    {2, PsRead_0198, (PsHandler)PsOn_0198}, // 0x198
    {2, PsRead_0199, (PsHandler)PsOn_0199}, // 0x199
    {2, PsRead_019A, (PsHandler)PsOn_019A}, // 0x19a
    {2, PsRead_019B, (PsHandler)PsOn_019B}, // 0x19b
    {2, PsRead_019C, (PsHandler)PsOn_019C}, // 0x19c
    {2, PsRead_019D, (PsHandler)PsOn_019D}, // 0x19d
    {2, PsRead_019E, (PsHandler)PsOn_019E}, // 0x19e
    {2, PsRead_019F, (PsHandler)PsOn_019F}, // 0x19f
    {2, PsRead_01A0, (PsHandler)PsOn_01A0}, // 0x1a0
    {2, PsRead_01A1, (PsHandler)PsOn_01A1}, // 0x1a1
    {2, PsRead_01A2, (PsHandler)PsOn_01A2}, // 0x1a2
    {2, PsRead_01A3, (PsHandler)PsOn_01A3}, // 0x1a3
    {2, PsRead_01A4, (PsHandler)PsOn_01A4}, // 0x1a4
    {2, PsRead_01A5, (PsHandler)PsOn_01A5}, // 0x1a5
    {2, PsRead_01A6, (PsHandler)PsOn_01A6}, // 0x1a6
    {2, PsRead_01A7, (PsHandler)PsOn_01A7}, // 0x1a7
    {2, PsRead_01A8, (PsHandler)PsOn_01A8}, // 0x1a8
    {2, PsRead_01A9, (PsHandler)PsOn_01A9}, // 0x1a9
    {2, PsRead_01AA, (PsHandler)PsOn_01AA}, // 0x1aa
    {2, PsRead_01AB, (PsHandler)PsOn_01AB}, // 0x1ab
    {2, PsRead_01AC, (PsHandler)PsOn_01AC}, // 0x1ac
    {2, PsRead_01AD, (PsHandler)PsOn_01AD}, // 0x1ad
    {2, PsRead_01AE, (PsHandler)PsOn_01AE}, // 0x1ae
    {2, PsRead_01AF, (PsHandler)PsOn_01AF}, // 0x1af
    {2, PsRead_01B0, (PsHandler)PsOn_01B0}, // 0x1b0
    {2, PsRead_01B1, (PsHandler)PsOn_01B1}, // 0x1b1
    {2, PsRead_01B2, (PsHandler)PsOn_01B2}, // 0x1b2
    {2, PsRead_01B3, (PsHandler)PsOn_01B3}, // 0x1b3
    {2, PsRead_01B4, (PsHandler)PsOn_01B4}, // 0x1b4
    {2, PsRead_01B5, (PsHandler)StartGuard}, // 0x1b5
    {2, PsRead_01B6, (PsHandler)EndGuard}, // 0x1b6
    {2, PsRead_01B7, (PsHandler)PsOn_01B7}, // 0x1b7
    {2, PsRead_01B8, (PsHandler)PsOn_01B8}, // 0x1b8
    {2, PsRead_01B9, (PsHandler)PsOn_01B9}, // 0x1b9
    {2, PsRead_01BA, (PsHandler)PsOn_01BA}, // 0x1ba
    {2, PsRead_01BB, (PsHandler)PsOn_01BB}, // 0x1bb
    {2, PsRead_01BC, (PsHandler)PsOn_01BC}, // 0x1bc
    {2, 0, (PsHandler)PsOn_01BD}, // 0x1bd
    {2, 0, (PsHandler)PsOn_01BE}, // 0x1be
    {2, 0, (PsHandler)PsOn_01BF}, // 0x1bf
    {2, PsRead_01C0, (PsHandler)PsOn_01C0}, // 0x1c0
    {2, PsRead_01C1, (PsHandler)PsOn_01C1}, // 0x1c1
    {2, PsRead_01C2, (PsHandler)PsOn_01C2}, // 0x1c2
    {2, PsRead_01C3, (PsHandler)PsOn_01C3}, // 0x1c3
    {2, PsRead_01C4, (PsHandler)PsOn_01C4}, // 0x1c4
    {2, PsRead_01C5, (PsHandler)PsOn_01C5}, // 0x1c5
    {2, PsRead_01C6, (PsHandler)PsOn_01C6}, // 0x1c6
    {2, PsRead_01C7, (PsHandler)PsOn_01C7}, // 0x1c7
    {2, PsRead_01C8, (PsHandler)PsOn_01C8}, // 0x1c8
    {2, PsRead_01C9, (PsHandler)PsOn_01C9}, // 0x1c9
    {2, PsRead_01CA, (PsHandler)PsOn_01CA}, // 0x1ca
    {2, PsRead_01CB, (PsHandler)PsOn_01CB}, // 0x1cb
    {2, PsRead_01CC, (PsHandler)PsOn_01CC}, // 0x1cc
    {2, PsRead_01CD, (PsHandler)PsOn_01CD}, // 0x1cd
    {2, PsRead_01CE, (PsHandler)PsOn_01CE}, // 0x1ce
    {2, PsRead_01CF, (PsHandler)PsOn_01CF}, // 0x1cf
    {2, PsRead_01D0, (PsHandler)PsOn_01D0}, // 0x1d0
    {2, PsRead_01D1, (PsHandler)PsOn_01D1}, // 0x1d1
    {2, PsRead_01D2, (PsHandler)PsOn_01D2}, // 0x1d2
    {2, PsRead_01D3, (PsHandler)PsOn_01D3}, // 0x1d3
    {2, PsRead_01D4, (PsHandler)PsOn_01D4}, // 0x1d4
    {2, PsRead_01D5, (PsHandler)PsOn_01D5}, // 0x1d5
    {2, PsRead_01D6, (PsHandler)PsOn_01D6}, // 0x1d6
    {2, PsRead_01D7, (PsHandler)PsOn_01D7}, // 0x1d7
    {2, PsRead_01D8, (PsHandler)PsOn_01D8}, // 0x1d8
    {2, 0, (PsHandler)PsOn_01D9}, // 0x1d9
    {2, PsRead_01DA, (PsHandler)PsOn_01DA}, // 0x1da
    {2, PsRead_01DB, (PsHandler)PsOn_01DB}, // 0x1db
    {2, PsRead_01DC, (PsHandler)PsOn_01DC}, // 0x1dc
    {2, PsRead_01DD, (PsHandler)PsOn_01DD}, // 0x1dd
    {2, PsRead_01DE, (PsHandler)PsOn_01DE}, // 0x1de
    {2, PsRead_01DF, (PsHandler)PsOn_01DF}, // 0x1df
    {2, PsRead_01E0, (PsHandler)PsOn_01E0}, // 0x1e0
    {2, PsRead_01E1, (PsHandler)PsOn_01E1}, // 0x1e1
    {2, PsRead_01E2, (PsHandler)PsOn_01E2}, // 0x1e2
    {2, PsRead_01E3, (PsHandler)PsOn_01E3}, // 0x1e3
    {2, PsRead_01E4, (PsHandler)PsOn_01E4}, // 0x1e4
    {2, PsRead_01E5, (PsHandler)PsOn_01E5}, // 0x1e5
    {2, PsRead_01E6, (PsHandler)PsOn_01E6}, // 0x1e6
    {2, PsRead_01E7, (PsHandler)PsOn_01E7}, // 0x1e7
    {2, PsRead_01E8, (PsHandler)PsOn_01E8}, // 0x1e8
    {2, PsRead_01E9, (PsHandler)PsOn_01E9}, // 0x1e9
    {2, PsRead_01EA, (PsHandler)PsOn_01EA}, // 0x1ea
    {2, PsRead_01EB, (PsHandler)PsOn_01EB}, // 0x1eb
    {2, PsRead_01EC, (PsHandler)PsOn_01EC}, // 0x1ec
    {2, PsRead_01ED, (PsHandler)PsOn_01ED}, // 0x1ed
    {2, PsRead_01EE, (PsHandler)PsOn_01EE}, // 0x1ee
    {2, PsRead_01EF, (PsHandler)PsOn_01EF}, // 0x1ef
    {2, PsRead_01F0, (PsHandler)PsOn_01F0}, // 0x1f0
    {2, PsRead_01F1, (PsHandler)PsOn_01F1}, // 0x1f1
    {2, PsRead_01F2, (PsHandler)PsOn_01F2}, // 0x1f2
    {2, PsRead_01F3, (PsHandler)PsOn_01F3}, // 0x1f3
    {2, PsRead_01F4, (PsHandler)PsOn_01F4}, // 0x1f4
    {2, PsRead_01F5, (PsHandler)PsOn_01F5}, // 0x1f5
    {2, PsRead_01F6, (PsHandler)PsOn_01F6}, // 0x1f6
    {2, PsRead_01F7, (PsHandler)PsOn_01F7}, // 0x1f7
    {2, PsRead_01F8, (PsHandler)PsOn_01F8}, // 0x1f8
    {2, PsRead_01F9, (PsHandler)PsOn_01F9}, // 0x1f9
    {3, PsRead_01FA, (PsHandler)PsOn_01FA}, // 0x1fa
    {3, PsRead_01FB, (PsHandler)PsOn_01FB}, // 0x1fb
    {3, PsRead_01FC, (PsHandler)PsOn_01FC}, // 0x1fc
    {3, PsRead_01FD, (PsHandler)PsOn_01FD}, // 0x1fd
    {3, PsRead_01FE, (PsHandler)PsOn_01FE}, // 0x1fe
    {3, PsRead_01FF, (PsHandler)PsOn_01FF}, // 0x1ff
    {3, PsRead_0200, (PsHandler)PsOn_0200}, // 0x200
    {3, PsRead_0201, (PsHandler)PsOn_0201}, // 0x201
    {3, PsRead_0202, (PsHandler)PsOn_0202}, // 0x202
    {4, PsRead_0203, (PsHandler)PsOn_0203}, // 0x203
    {4, PsRead_0204, (PsHandler)PsOn_0204}, // 0x204
    {4, PsRead_0205, (PsHandler)PsOn_0205}, // 0x205
    {4, PsRead_0206, (PsHandler)PsOn_0206}, // 0x206
    {4, 0, (PsHandler)PsOn_0207}, // 0x207
    {4, PsRead_0208, (PsHandler)PsOn_0208}, // 0x208
    {4, PsRead_0209, (PsHandler)PsOn_0209}, // 0x209
    {4, PsRead_020A, (PsHandler)PsOn_020A}, // 0x20a
    {4, PsRead_020B, (PsHandler)PsOn_020B}, // 0x20b
    {4, PsRead_020C, (PsHandler)PsOn_020C}, // 0x20c
    {4, PsRead_020D, (PsHandler)PsOn_020D}, // 0x20d
    {4, PsRead_020E, (PsHandler)PsOn_020E}, // 0x20e
    {4, PsRead_020F, (PsHandler)PsOn_020F}, // 0x20f
    {4, PsRead_0210, (PsHandler)PsOn_0210}, // 0x210
    {4, PsRead_0211, (PsHandler)PsOn_0211}, // 0x211
    {4, PsRead_0212, (PsHandler)PsOn_0212}, // 0x212
    {4, PsRead_0213, (PsHandler)PsOn_0213}, // 0x213
    {4, PsRead_0214, (PsHandler)PsOn_0214}, // 0x214
    {4, PsRead_0215, (PsHandler)PsOn_0215}, // 0x215
    {4, PsRead_0216, (PsHandler)PsOn_0216}, // 0x216
    {4, PsRead_0217, (PsHandler)PsOn_0217}, // 0x217
    {4, PsRead_0218, (PsHandler)PsOn_0218}, // 0x218
    {4, PsRead_0219, (PsHandler)PsOn_0219}, // 0x219
    {4, PsRead_021A, (PsHandler)PsOn_021A}, // 0x21a
    {4, PsRead_021B, (PsHandler)PsOn_021B}, // 0x21b
    {5, PsRead_021C, (PsHandler)PsOn_021C}, // 0x21c
    {5, PsRead_021D, (PsHandler)PsOn_021D}, // 0x21d
    {5, PsRead_021E, (PsHandler)PsOn_021E}, // 0x21e
    {5, PsRead_021F, (PsHandler)PsOn_021F}, // 0x21f
    {5, PsRead_0220, (PsHandler)PsOn_0220}, // 0x220
    {5, PsRead_0221, (PsHandler)PsOn_0221}, // 0x221
    {5, 0, (PsHandler)PsOn_0222}, // 0x222
    {5, 0, (PsHandler)PsOn_0223}, // 0x223
    {5, PsRead_0224, (PsHandler)PsOn_0224}, // 0x224
    {5, PsRead_0225, (PsHandler)PsOn_0225}, // 0x225
    {5, PsRead_0226, (PsHandler)PsOn_0226}, // 0x226
    {5, PsRead_0227, (PsHandler)PsOn_0227}, // 0x227
    {5, PsRead_0228, (PsHandler)PsOn_0228}, // 0x228
    {5, PsRead_0229, (PsHandler)PsOn_0229}, // 0x229
    {5, PsRead_022A, (PsHandler)PsOn_022A}, // 0x22a
    {5, PsRead_022B, (PsHandler)PsOn_022B}, // 0x22b
    {5, PsRead_022C, (PsHandler)PsOn_022C}, // 0x22c
    {5, PsRead_022D, (PsHandler)PsOn_022D}, // 0x22d
    {5, PsRead_022E, (PsHandler)PsOn_022E}, // 0x22e
    {5, PsRead_022F, (PsHandler)PsOn_022F}, // 0x22f
    {5, PsRead_0230, (PsHandler)PsOn_0230}, // 0x230
    {5, PsRead_0231, (PsHandler)PsOn_0231}, // 0x231
    {5, PsRead_0232, (PsHandler)PsOn_0232}, // 0x232
    {5, PsRead_0233, (PsHandler)PsOn_0233}, // 0x233
    {5, PsRead_0234, (PsHandler)PsOn_0234}, // 0x234
    {5, PsRead_0235, (PsHandler)PsOn_0235}, // 0x235
    {5, PsRead_0236, (PsHandler)PsOn_0236}, // 0x236
    {5, PsRead_0237, (PsHandler)PsOn_0237}, // 0x237
    {5, PsRead_0238, (PsHandler)PsOn_0238}, // 0x238
    {5, PsRead_0239, (PsHandler)PsOn_0239}, // 0x239
    {5, PsRead_023A, (PsHandler)PsOn_023A}, // 0x23a
    {5, PsRead_023B, (PsHandler)PsOn_023B}, // 0x23b
    {5, PsRead_023C, (PsHandler)PsOn_023C}, // 0x23c
    {5, 0, (PsHandler)PsOn_023D}, // 0x23d
    {5, 0, (PsHandler)PsOn_023E}, // 0x23e
    {5, 0, (PsHandler)PsOn_023F}, // 0x23f
    {5, PsRead_0240, (PsHandler)PsOn_0240}, // 0x240
    {5, PsRead_0241, (PsHandler)PsOn_0241}, // 0x241
    {5, PsRead_0242, (PsHandler)PsOn_0242}, // 0x242
    {5, PsRead_0243, (PsHandler)PsOn_0243}, // 0x243
    {5, 0, (PsHandler)PsOn_0244}, // 0x244
    {5, PsRead_0245, (PsHandler)PsOn_0245}, // 0x245
    {5, PsRead_0246, (PsHandler)PsOn_0246}, // 0x246
    {5, PsRead_0247, (PsHandler)PsOn_0247}, // 0x247
    {5, PsRead_0248, (PsHandler)PsOn_0248}, // 0x248
    {5, PsRead_0249, (PsHandler)PsOn_0249}, // 0x249
    {5, PsRead_024A, (PsHandler)PsOn_024A}, // 0x24a
    {5, PsRead_024B, (PsHandler)PsOn_024B}, // 0x24b
    {5, PsRead_024C, (PsHandler)PsOn_024C}, // 0x24c
    {5, PsRead_024D, (PsHandler)PsOn_024D}, // 0x24d
    {5, PsRead_024E, (PsHandler)PsOn_024E}, // 0x24e
    {5, PsRead_024F, (PsHandler)PsOn_024F}, // 0x24f
    {5, PsRead_0250, (PsHandler)PsOn_0250}, // 0x250
    {5, PsRead_0251, (PsHandler)PsOn_0251}, // 0x251
    {5, PsRead_0252, (PsHandler)PsOn_0252}, // 0x252
    {5, PsRead_0253, (PsHandler)PsOn_0253}, // 0x253
    {5, PsRead_0254, (PsHandler)PsOn_0254}, // 0x254
    {5, PsRead_0255, (PsHandler)PsOn_0255}, // 0x255
    {5, PsRead_0256, (PsHandler)PsOn_0256}, // 0x256
    {5, PsRead_0257, (PsHandler)PsOn_0257}, // 0x257
    {5, PsRead_0258, (PsHandler)PsOn_0258}, // 0x258
    {5, PsRead_0259, (PsHandler)PsOn_0259}, // 0x259
    {5, PsRead_025A, (PsHandler)PsOn_025A}, // 0x25a
    {5, PsRead_025B, (PsHandler)PsOn_025B}, // 0x25b
    {5, PsRead_025C, (PsHandler)PsOn_025C}, // 0x25c
    {5, PsRead_025D, (PsHandler)PsOn_025D}, // 0x25d
    {6, PsRead_025E, (PsHandler)PsOn_025E}, // 0x25e
    {6, PsRead_025F, (PsHandler)PsOn_025F}, // 0x25f
    {6, PsRead_0260, (PsHandler)PsOn_0260}, // 0x260
    {6, PsRead_0261, (PsHandler)PsOn_0261}, // 0x261
    {6, PsRead_0262, (PsHandler)PsOn_0262}, // 0x262
    {6, PsRead_0263, (PsHandler)PsOn_0263}, // 0x263
    {6, PsRead_0264, (PsHandler)PsOn_0264}, // 0x264
    {6, PsRead_0265, (PsHandler)PsOn_0265}, // 0x265
    {6, PsRead_0266, (PsHandler)PsOn_0266}, // 0x266
    {6, PsRead_0267, (PsHandler)PsOn_0267}, // 0x267
    {6, PsRead_0268, (PsHandler)PsOn_0268}, // 0x268
    {7, PsRead_0269, (PsHandler)fn_2_527A8}, // 0x269
    {8, PsRead_026A, (PsHandler)OnMonsterAttack__FP8CMonsterPC10MonsterMsg}, // 0x26a
    {8, PsRead_026B, (PsHandler)OnMonsterBinders__FP8CMonsterPC10MonsterMsg}, // 0x26b
    {8, PsRead_026C, (PsHandler)OnMonsterBindStart__FP8CMonsterPC10MonsterMsg}, // 0x26c
    {8, PsRead_026D, (PsHandler)OnMonsterBindEnd__FP8CMonsterPC10MonsterMsg}, // 0x26d
    {8, 0, (PsHandler)OnMonsterHit__FP8CMonsterP9mpsStream}, // 0x26e
    {8, PsRead_026F, (PsHandler)OnMonsterVanish__FP8CMonsterPC10MonsterMsg}, // 0x26f
    {9, PsRead_0270, (PsHandler)PsOn_0270}, // 0x270
    {9, PsRead_0271, (PsHandler)PsOn_0271}, // 0x271
    {9, PsRead_0272, (PsHandler)PsOn_0272}, // 0x272
    {9, PsRead_0273, (PsHandler)PsOn_0273}, // 0x273
    {9, PsRead_0274, (PsHandler)PsOn_0274}, // 0x274
    {9, 0, (PsHandler)PsOn_0275}, // 0x275
    {9, PsRead_0276, (PsHandler)PsOn_0276}, // 0x276
    {9, PsRead_0277, (PsHandler)PsOn_0277}, // 0x277
    {10, PsRead_0278, (PsHandler)SetNameFrom__8CCitizenFPCc}, // 0x278
    {11, PsRead_0279, (PsHandler)PsOn_0279}, // 0x279
    {11, PsRead_027A, (PsHandler)PsOn_027A}, // 0x27a
    {11, PsRead_027B, (PsHandler)PsOn_027B}, // 0x27b
    {11, PsRead_027C, (PsHandler)PsOn_027C}, // 0x27c
    {11, PsRead_027D, (PsHandler)PsOn_027D}, // 0x27d
    {11, PsRead_027E, (PsHandler)PsOn_027E}, // 0x27e
    {11, PsRead_027F, (PsHandler)PsOn_027F}, // 0x27f
    {11, PsRead_0280, (PsHandler)PsOn_0280}, // 0x280
    {11, PsRead_0281, (PsHandler)PsOn_0281}, // 0x281
    {11, PsRead_0282, (PsHandler)PsOn_0282}, // 0x282
    {11, PsRead_0283, (PsHandler)PsOn_0283}, // 0x283
    {11, PsRead_0284, (PsHandler)PsOn_0284}, // 0x284
    {11, PsRead_0285, (PsHandler)PsOn_0285}, // 0x285
    {11, PsRead_0286, (PsHandler)PsOn_0286}, // 0x286
    {11, PsRead_0287, (PsHandler)PsOn_0287}, // 0x287
    {11, PsRead_0288, (PsHandler)PsOn_0288}, // 0x288
    {11, PsRead_0289, (PsHandler)PsOn_0289}, // 0x289
    {11, PsRead_028A, (PsHandler)PsOn_028A}, // 0x28a
    {11, PsRead_028B, (PsHandler)PsOn_028B}, // 0x28b
    {11, PsRead_028C, (PsHandler)PsOn_028C}, // 0x28c
    {11, PsRead_028D, (PsHandler)PsOn_028D}, // 0x28d
    {11, PsRead_028E, (PsHandler)PsOn_028E}, // 0x28e
    {11, PsRead_028F, (PsHandler)PsOn_028F}, // 0x28f
    {11, PsRead_0290, (PsHandler)PsOn_0290}, // 0x290
    {11, PsRead_0291, (PsHandler)PsOn_0291}, // 0x291
    {11, PsRead_0292, (PsHandler)PsOn_0292}, // 0x292
    {11, PsRead_0293, (PsHandler)PsOn_0293}, // 0x293
    {11, PsRead_0294, (PsHandler)PsOn_0294}, // 0x294
    {11, PsRead_0295, (PsHandler)PsOn_0295}, // 0x295
    {11, PsRead_0296, (PsHandler)PsOn_0296}, // 0x296
    {11, PsRead_0297, (PsHandler)PsOn_0297}, // 0x297
    {11, PsRead_0298, (PsHandler)PsOn_0298}, // 0x298
    {11, PsRead_0299, (PsHandler)PsOn_0299}, // 0x299
    {11, PsRead_029A, (PsHandler)PsOn_029A}, // 0x29a
    {11, PsRead_029B, (PsHandler)PsOn_029B}, // 0x29b
    {11, PsRead_029C, (PsHandler)PsOn_029C}, // 0x29c
    {11, PsRead_029D, (PsHandler)PsOn_029D}, // 0x29d
    {11, PsRead_029E, (PsHandler)PsOn_029E}, // 0x29e
    {11, PsRead_029F, (PsHandler)PsOn_029F}, // 0x29f
    {11, PsRead_02A0, (PsHandler)PsOn_02A0}, // 0x2a0
    {11, PsRead_02A1, (PsHandler)PsOn_02A1}, // 0x2a1
    {11, PsRead_02A2, (PsHandler)PsOn_02A2}, // 0x2a2
    {11, 0, (PsHandler)PsOn_02A3}, // 0x2a3
    {11, PsRead_02A4, (PsHandler)PsOn_02A4}, // 0x2a4
    {11, PsRead_02A5, (PsHandler)PsOn_02A5}, // 0x2a5
    {11, PsRead_02A6, (PsHandler)PsOn_02A6}, // 0x2a6
    {11, PsRead_02A7, (PsHandler)PsOn_02A7}, // 0x2a7
    {11, PsRead_02A8, (PsHandler)PsOn_02A8}, // 0x2a8
    {11, PsRead_02A9, (PsHandler)PsOn_02A9}, // 0x2a9
    {11, PsRead_02AA, (PsHandler)PsOn_02AA}, // 0x2aa
    {11, PsRead_02AB, (PsHandler)PsOn_02AB}, // 0x2ab
    {11, PsRead_02AC, (PsHandler)PsOn_02AC}, // 0x2ac
    {11, PsRead_02AD, (PsHandler)PsOn_02AD}, // 0x2ad
    {11, PsRead_02AE, (PsHandler)PsOn_02AE}, // 0x2ae
    {11, PsRead_02AF, (PsHandler)PsOn_02AF}, // 0x2af
    {11, PsRead_02B0, (PsHandler)PsOn_02B0}, // 0x2b0
    {11, PsRead_02B1, (PsHandler)PsOn_02B1}, // 0x2b1
    {11, PsRead_02B2, (PsHandler)PsOn_02B2}, // 0x2b2
    {11, PsRead_02B3, (PsHandler)PsOn_02B3}, // 0x2b3
    {11, PsRead_02B4, (PsHandler)PsOn_02B4}, // 0x2b4
    {11, PsRead_02B5, (PsHandler)PsOn_02B5}, // 0x2b5
    {11, PsRead_02B6, (PsHandler)PsOn_02B6}, // 0x2b6
    {11, PsRead_02B7, (PsHandler)PsOn_02B7}, // 0x2b7
    {11, PsRead_02B8, (PsHandler)PsOn_02B8}, // 0x2b8
    {11, PsRead_02B9, (PsHandler)PsOn_02B9}, // 0x2b9
    {11, PsRead_02BA, (PsHandler)PsOn_02BA}, // 0x2ba
    {11, PsRead_02BB, (PsHandler)PsOn_02BB}, // 0x2bb
    {11, PsRead_02BC, (PsHandler)PsOn_02BC}, // 0x2bc
    {11, PsRead_02BD, (PsHandler)PsOn_02BD}, // 0x2bd
    {11, PsRead_02BE, (PsHandler)PsOn_02BE}, // 0x2be
    {11, PsRead_02BF, (PsHandler)PsOn_02BF}, // 0x2bf
    {11, PsRead_02C0, (PsHandler)PsOn_02C0}, // 0x2c0
    {11, PsRead_02C1, (PsHandler)PsOn_02C1}, // 0x2c1
    {12, PsRead_02C2, (PsHandler)PsOn_02C2}, // 0x2c2
    {12, PsRead_02C3, (PsHandler)PsOn_02C3}, // 0x2c3
    {12, PsRead_02C4, (PsHandler)PsOn_02C4}, // 0x2c4
    {12, PsRead_02C5, (PsHandler)PsOn_02C5}, // 0x2c5
    {12, PsRead_02C6, (PsHandler)PsOn_02C6}, // 0x2c6
    {12, PsRead_02C7, (PsHandler)PsOn_02C7}, // 0x2c7
    {12, PsRead_02C8, (PsHandler)PsOn_02C8}, // 0x2c8
    {12, PsRead_02C9, (PsHandler)PsOn_02C9}, // 0x2c9
    {12, PsRead_02CA, (PsHandler)PsOn_02CA}, // 0x2ca
    {12, PsRead_02CB, (PsHandler)PsOn_02CB}, // 0x2cb
    {12, PsRead_02CC, (PsHandler)PsOn_02CC}, // 0x2cc
    {12, PsRead_02CD, (PsHandler)PsOn_02CD}, // 0x2cd
    {12, PsRead_02CE, (PsHandler)PsOn_02CE}, // 0x2ce
    {13, PsRead_02CF, (PsHandler)PsOn_02CF}, // 0x2cf
    {13, PsRead_02D0, (PsHandler)PsOn_02D0}, // 0x2d0
    {13, PsRead_02D1, (PsHandler)PsOn_02D1}, // 0x2d1
    {13, PsRead_02D2, (PsHandler)PsOn_02D2}, // 0x2d2
    {13, PsRead_02D3, (PsHandler)PsOn_02D3}, // 0x2d3
    {13, PsRead_02D4, (PsHandler)PsOn_02D4}, // 0x2d4
    {13, PsRead_02D5, (PsHandler)PsOn_02D5}, // 0x2d5
    {13, PsRead_02D6, (PsHandler)PsOn_02D6}, // 0x2d6
    {13, PsRead_02D7, (PsHandler)PsOn_02D7}, // 0x2d7
    {13, PsRead_02D8, (PsHandler)PsOn_02D8}, // 0x2d8
    {13, PsRead_02D9, (PsHandler)PsOn_02D9}, // 0x2d9
    {13, PsRead_02DA, (PsHandler)PsOn_02DA}, // 0x2da
    {13, PsRead_02DB, (PsHandler)PsOn_02DB}, // 0x2db
    {13, PsRead_02DC, (PsHandler)PsOn_02DC}, // 0x2dc
    {13, PsRead_02DD, (PsHandler)PsOn_02DD}, // 0x2dd
    {13, PsRead_02DE, (PsHandler)PsOn_02DE}, // 0x2de
    {13, PsRead_02DF, (PsHandler)PsOn_02DF}, // 0x2df
    {13, PsRead_02E0, (PsHandler)PsOn_02E0}, // 0x2e0
    {13, PsRead_02E1, (PsHandler)PsOn_02E1}, // 0x2e1
    {13, PsRead_02E2, (PsHandler)PsOn_02E2}, // 0x2e2
    {13, PsRead_02E3, (PsHandler)PsOn_02E3}, // 0x2e3
    {13, PsRead_02E4, (PsHandler)PsOn_02E4}, // 0x2e4
    {13, PsRead_02E5, (PsHandler)PsOn_02E5}, // 0x2e5
    {14, 0, 0}, // 0x2e6
    {14, 0, 0}, // 0x2e7
    {14, 0, 0}, // 0x2e8
    {14, 0, 0}, // 0x2e9
    {15, 0, 0}, // 0x2ea
};

#include "shared/CSocketPS.inc"

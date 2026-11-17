// alone.rel's copy of CSocketPS (local play; the host is in the same
// process). Same tables and dispatch as client/CSocketPS.cpp; its own
// message structs, so the 368 readers are generated separately
// (tools/gen_ps_readers.py --alone). NONMATCHING: PsOn_0171 as in client.
// alone.rel helpers used by the shared code
#define PS_FIND_OBJECT fn_2_44538
#define PS_GET_NET_STATE fn_2_92A10
#define PS_ON_MODE11 fn_2_90FAC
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
void fn_2_35594();
void fn_2_355F4();
void fn_2_35640();
void fn_2_357BC();
void fn_2_35864();
void fn_2_358F8();
void fn_2_35CCC();
void fn_2_35DDC();
void fn_2_361E4();
void fn_2_3A2E4();
void fn_2_3A30C();
void fn_2_3A3E0();
void fn_2_3A3EC();
void fn_2_3A498();
void fn_2_3A5E0();
void fn_2_3A6B8();
void fn_2_3A720();
void fn_2_3A744();
void fn_2_3A870();
void fn_2_3A8C0();
void fn_2_3FF18();
void fn_2_3FFD8();
void fn_2_4042C();
void fn_2_4044C();
void fn_2_40494();
void fn_2_404E8();
void fn_2_40530();
void fn_2_405A8();
void fn_2_40628();
void fn_2_40670();
void fn_2_406B8();
void fn_2_4081C();
void fn_2_40980();
void fn_2_409C8();
void fn_2_40AA0();
void fn_2_40AA4();
void fn_2_40AD0();
void fn_2_40AFC();
void fn_2_40BB0();
void fn_2_40BDC();
void fn_2_40C10();
void fn_2_40C14();
void fn_2_40C5C();
void fn_2_40CB0();
void fn_2_40D3C();
void fn_2_40D60();
void fn_2_40DA4();
void fn_2_40DC8();
void fn_2_40DF0();
void fn_2_40E30();
void fn_2_40EA0();
void fn_2_40EE0();
void fn_2_40F2C();
void fn_2_40F58();
void fn_2_40F90();
void fn_2_40FC0();
void fn_2_40FE4();
void fn_2_41044();
void fn_2_41050();
void fn_2_410D0();
void fn_2_41150();
void fn_2_411CC();
void fn_2_412C0();
void fn_2_412E4();
void fn_2_412F4();
void fn_2_41358();
void fn_2_413E0();
void fn_2_413EC();
void fn_2_41654();
void fn_2_417BC();
void fn_2_41828();
void fn_2_419E8();
void fn_2_41A14();
void fn_2_41A40();
void fn_2_41C7C();
void fn_2_41DE8();
void fn_2_41EC8();
void fn_2_41FB8();
void fn_2_42028();
void fn_2_420EC();
void fn_2_421B4();
void fn_2_42558();
void fn_2_4263C();
void fn_2_42700();
void fn_2_42750();
void fn_2_427DC();
void fn_2_42828();
void fn_2_4284C();
void fn_2_4297C();
void fn_2_42AAC();
void fn_2_42ADC();
void fn_2_42B08();
void fn_2_42B18();
void fn_2_42B44();
void fn_2_42B70();
void fn_2_42B9C();
void fn_2_42BEC();
void fn_2_42C84();
void fn_2_42CB0();
void fn_2_42CDC();
void fn_2_42E1C();
void fn_2_42F18();
void fn_2_43044();
void fn_2_4324C();
void fn_2_432E0();
void fn_2_43314();
void fn_2_433E8();
void fn_2_43424();
void fn_2_43460();
void fn_2_434F8();
void fn_2_43528();
void fn_2_43548();
void fn_2_435C8();
void fn_2_435F0();
void fn_2_43614();
void fn_2_43640();
void fn_2_4368C();
void fn_2_437B0();
void fn_2_4380C();
void fn_2_43870();
void fn_2_4397C();
void fn_2_43A08();
void fn_2_43A3C();
void fn_2_43A70();
void fn_2_43A90();
void fn_2_43B0C();
void fn_2_43B78();
void fn_2_43B9C();
void fn_2_43BC0();
void fn_2_43C08();
void fn_2_43C18();
void fn_2_43CA4();
void fn_2_43CDC();
void fn_2_43D10();
void fn_2_43D88();
void fn_2_44FFC();
void fn_2_45318();
void fn_2_45404();
void fn_2_45880();
void fn_2_45964();
void fn_2_45A2C();
void fn_2_45A9C();
void fn_2_45B20();
void fn_2_45BBC();
void fn_2_45C68();
void fn_2_45D14();
void fn_2_46EA8();
void fn_2_46FC0();
void fn_2_46FE0();
void fn_2_4702C();
void fn_2_47078();
void fn_2_471F0();
void fn_2_48078();
void fn_2_4812C();
void fn_2_48190();
void fn_2_481C8();
void fn_2_48234();
void fn_2_482E8();
void fn_2_48324();
void fn_2_48360();
void fn_2_4839C();
void fn_2_483D8();
void fn_2_48414();
void fn_2_48454();
void fn_2_48484();
void fn_2_4BE30();
void fn_2_4BF8C();
void fn_2_4BFDC();
void fn_2_4C044();
void fn_2_4C070();
void fn_2_4C204();
void fn_2_4C474();
void fn_2_4C494();
void fn_2_4C568();
void fn_2_4C610();
void fn_2_4C6AC();
void fn_2_4C714();
void fn_2_4C824();
void fn_2_4C9A0();
void fn_2_4CA74();
void fn_2_4CAA8();
void fn_2_4CACC();
void fn_2_4CBF8();
void fn_2_4CC8C();
void fn_2_4CCCC();
void fn_2_4CD28();
void fn_2_4CD6C();
void fn_2_4CDB0();
void fn_2_4CDF4();
void fn_2_4CE24();
void fn_2_4CEA8();
void fn_2_4CF34();
void fn_2_4CF80();
void fn_2_4CFA4();
void fn_2_4D058();
void fn_2_4D078();
void fn_2_4D0E4();
void fn_2_4D150();
void fn_2_4D164();
void fn_2_4D170();
void fn_2_4D204();
void fn_2_4D2B0();
void fn_2_4D36C();
void fn_2_4D42C();
void fn_2_4D44C();
void fn_2_4D468();
void fn_2_4D53C();
void fn_2_4D55C();
void fn_2_4D58C();
void fn_2_4D590();
void fn_2_4D670();
void fn_2_4D674();
void fn_2_4D678();
void fn_2_4D67C();
void fn_2_4D680();
void fn_2_4D684();
void fn_2_4D688();
void fn_2_4D6D0();
void fn_2_4E7B0();
void fn_2_4E7D4();
void fn_2_4E800();
void fn_2_4E888();
void fn_2_4E894();
void fn_2_4E8E4();
void fn_2_4E908();
void fn_2_4E92C();
void fn_2_4E988();
void fn_2_50B74();
void fn_2_50C78();
void fn_2_50DC0();
void fn_2_50F24();
void fn_2_5126C();
void fn_2_512F4();
void fn_2_514E8();
void fn_2_51540();
void fn_2_5156C();
void fn_2_515E8();
void fn_2_519B4();
void fn_2_51AB8();
void fn_2_51B04();
void fn_2_51B2C();
void fn_2_51B5C();
void fn_2_51B8C();
void fn_2_51C18();
void fn_2_51C80();
void fn_2_51D0C();
void fn_2_51F08();
void fn_2_52020();
void fn_2_52094();
void fn_2_52128();
void fn_2_52190();
void fn_2_521FC();
void fn_2_527A8();
void fn_2_9C1A0();
void fn_2_9C1B0();
void fn_2_9C288();
void fn_2_9C378();
void fn_2_9C400();
void fn_2_9C4A8();
void fn_2_9C4F0();
void fn_2_9C534();
void fn_2_9C5B4();
void fn_2_9C5E0();
void fn_2_9C624();
void fn_2_9C64C();
void fn_2_9C66C();
void fn_2_9C6A8();
void fn_2_9C6CC();
void fn_2_9C6F8();
void fn_2_9C768();
void fn_2_9C7C0();
void fn_2_9C818();
void fn_2_9C8A0();
void fn_2_9C968();
void fn_2_9CA24();
void fn_2_9CA60();
void fn_2_9CA9C();
void fn_2_9CAD8();
void fn_2_9CB14();
void fn_2_9CB44();
void fn_2_9CBE4();
void fn_2_9CCE4();
void fn_2_9CD1C();
void fn_2_9CD48();
void fn_2_9CD84();
void fn_2_9CDB4();
void fn_2_9CE10();
void fn_2_9CE6C();
void fn_2_9CE8C();
void fn_2_9CEAC();
void fn_2_9CEEC();
void fn_2_9CF04();
void fn_2_9CF48();
void fn_2_9CF6C();
void fn_2_9CF7C();
void fn_2_9CF98();
void fn_2_9CFEC();
void fn_2_9D03C();
void fn_2_9D06C();
void fn_2_9D0A0();
void fn_2_9D138();
void fn_2_9D16C();
void fn_2_9D204();
void fn_2_9D270();
void fn_2_9D2C8();
void fn_2_9D320();
void fn_2_9D3C4();
void fn_2_9D468();
void fn_2_9D530();
void fn_2_9D5F8();
void fn_2_9D61C();
void fn_2_9D62C();
void fn_2_9D650();
void fn_2_9D674();
void fn_2_9D698();
void fn_2_9D6B4();
void fn_2_9D6E8();
void fn_2_9D8B8();
void fn_2_9DA88();
void fn_2_9DB9C();
void fn_2_9DD1C();
void fn_2_9DDCC();
void fn_2_9DE60();
void fn_2_9DE80();
void fn_2_9DEA0();
void fn_2_9DEB0();
void fn_2_9E4FC();
void fn_2_9E534();
void fn_2_9E5AC();
void fn_2_9E648();
void fn_2_9E744();
void fn_2_9E8E4();
void fn_2_9E95C();
void fn_2_9EAAC();
void fn_2_9EBC8();
void fn_2_9EBD8();
void fn_2_9EC64();
void fn_2_9ECE0();
void fn_2_9ED60();
void fn_2_9F3C4();
void fn_2_9F404();
void fn_2_9F444();
void fn_2_9F484();
void fn_2_9F4A8();
void fn_2_9F4F4();
void fn_2_9F5D0();
void fn_2_9F638();
void fn_2_9F6AC();
void fn_2_9F6D8();
void fn_2_9F708();
void fn_2_9F734();
void fn_2_9F870();
void fn_2_9F89C();
void fn_2_9FDB8();
void fn_2_9FE00();
void fn_2_9FE24();
void fn_2_9FE44();
void fn_2_9FE7C();
void fn_2_9FEA8();
void fn_2_9FED8();
void fn_2_9FEE8();
void fn_2_9FF60();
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
    {1, PsRead_017C, (PsHandler)fn_2_44FFC}, // 0x17c
    {1, PsRead_017D, (PsHandler)fn_2_45318}, // 0x17d
    {1, PsRead_017E, (PsHandler)fn_2_45404}, // 0x17e
    {1, PsRead_017F, (PsHandler)fn_2_45880}, // 0x17f
    {1, PsRead_0180, (PsHandler)fn_2_45964}, // 0x180
    {1, PsRead_0181, (PsHandler)fn_2_45A2C}, // 0x181
    {1, PsRead_0182, (PsHandler)fn_2_45A9C}, // 0x182
    {1, 0, (PsHandler)fn_2_45B20}, // 0x183
    {1, 0, (PsHandler)fn_2_45BBC}, // 0x184
    {1, 0, (PsHandler)fn_2_45C68}, // 0x185
    {1, 0, (PsHandler)fn_2_45D14}, // 0x186
    {2, PsRead_0187, (PsHandler)fn_2_4042C}, // 0x187
    {2, PsRead_0188, (PsHandler)fn_2_4044C}, // 0x188
    {2, 0, (PsHandler)fn_2_406B8}, // 0x189
    {2, PsRead_018A, (PsHandler)fn_2_404E8}, // 0x18a
    {2, 0, (PsHandler)fn_2_4081C}, // 0x18b
    {2, PsRead_018C, (PsHandler)fn_2_40494}, // 0x18c
    {2, PsRead_018D, (PsHandler)fn_2_40530}, // 0x18d
    {2, PsRead_018E, (PsHandler)fn_2_405A8}, // 0x18e
    {2, PsRead_018F, (PsHandler)fn_2_40628}, // 0x18f
    {2, PsRead_0190, (PsHandler)fn_2_40670}, // 0x190
    {2, PsRead_0191, (PsHandler)fn_2_40980}, // 0x191
    {2, 0, (PsHandler)fn_2_409C8}, // 0x192
    {2, PsRead_0193, (PsHandler)fn_2_40AA0}, // 0x193
    {2, PsRead_0194, (PsHandler)fn_2_40AA4}, // 0x194
    {2, PsRead_0195, (PsHandler)fn_2_40AD0}, // 0x195
    {2, PsRead_0196, (PsHandler)fn_2_40AFC}, // 0x196
    {2, PsRead_0197, (PsHandler)fn_2_40BB0}, // 0x197
    {2, PsRead_0198, (PsHandler)fn_2_40BDC}, // 0x198
    {2, PsRead_0199, (PsHandler)fn_2_41044}, // 0x199
    {2, PsRead_019A, (PsHandler)fn_2_40F90}, // 0x19a
    {2, PsRead_019B, (PsHandler)fn_2_40FC0}, // 0x19b
    {2, PsRead_019C, (PsHandler)fn_2_40FE4}, // 0x19c
    {2, PsRead_019D, (PsHandler)fn_2_41050}, // 0x19d
    {2, PsRead_019E, (PsHandler)fn_2_410D0}, // 0x19e
    {2, PsRead_019F, (PsHandler)fn_2_41150}, // 0x19f
    {2, PsRead_01A0, (PsHandler)fn_2_411CC}, // 0x1a0
    {2, PsRead_01A1, (PsHandler)fn_2_412C0}, // 0x1a1
    {2, PsRead_01A2, (PsHandler)fn_2_412E4}, // 0x1a2
    {2, PsRead_01A3, (PsHandler)fn_2_412F4}, // 0x1a3
    {2, PsRead_01A4, (PsHandler)fn_2_41358}, // 0x1a4
    {2, PsRead_01A5, (PsHandler)fn_2_413E0}, // 0x1a5
    {2, PsRead_01A6, (PsHandler)fn_2_40C10}, // 0x1a6
    {2, PsRead_01A7, (PsHandler)fn_2_40C14}, // 0x1a7
    {2, PsRead_01A8, (PsHandler)fn_2_40C5C}, // 0x1a8
    {2, PsRead_01A9, (PsHandler)fn_2_40CB0}, // 0x1a9
    {2, PsRead_01AA, (PsHandler)fn_2_40D60}, // 0x1aa
    {2, PsRead_01AB, (PsHandler)fn_2_40D3C}, // 0x1ab
    {2, PsRead_01AC, (PsHandler)fn_2_40DA4}, // 0x1ac
    {2, PsRead_01AD, (PsHandler)fn_2_40DC8}, // 0x1ad
    {2, PsRead_01AE, (PsHandler)fn_2_40DF0}, // 0x1ae
    {2, PsRead_01AF, (PsHandler)fn_2_40E30}, // 0x1af
    {2, PsRead_01B0, (PsHandler)fn_2_40EA0}, // 0x1b0
    {2, PsRead_01B1, (PsHandler)fn_2_40EE0}, // 0x1b1
    {2, PsRead_01B2, (PsHandler)fn_2_40F2C}, // 0x1b2
    {2, PsRead_01B3, (PsHandler)fn_2_40F58}, // 0x1b3
    {2, PsRead_01B4, (PsHandler)fn_2_41DE8}, // 0x1b4
    {2, PsRead_01B5, (PsHandler)fn_2_3FF18}, // 0x1b5
    {2, PsRead_01B6, (PsHandler)fn_2_3FFD8}, // 0x1b6
    {2, PsRead_01B7, (PsHandler)fn_2_41EC8}, // 0x1b7
    {2, PsRead_01B8, (PsHandler)fn_2_41FB8}, // 0x1b8
    {2, PsRead_01B9, (PsHandler)fn_2_42028}, // 0x1b9
    {2, PsRead_01BA, (PsHandler)fn_2_420EC}, // 0x1ba
    {2, PsRead_01BB, (PsHandler)fn_2_421B4}, // 0x1bb
    {2, PsRead_01BC, (PsHandler)fn_2_42558}, // 0x1bc
    {2, 0, (PsHandler)fn_2_4263C}, // 0x1bd
    {2, 0, (PsHandler)fn_2_413EC}, // 0x1be
    {2, 0, (PsHandler)fn_2_41654}, // 0x1bf
    {2, PsRead_01C0, (PsHandler)fn_2_417BC}, // 0x1c0
    {2, PsRead_01C1, (PsHandler)fn_2_41828}, // 0x1c1
    {2, PsRead_01C2, (PsHandler)fn_2_419E8}, // 0x1c2
    {2, PsRead_01C3, (PsHandler)fn_2_41A14}, // 0x1c3
    {2, PsRead_01C4, (PsHandler)fn_2_41A40}, // 0x1c4
    {2, PsRead_01C5, (PsHandler)fn_2_41C7C}, // 0x1c5
    {2, PsRead_01C6, (PsHandler)fn_2_42700}, // 0x1c6
    {2, PsRead_01C7, (PsHandler)fn_2_42750}, // 0x1c7
    {2, PsRead_01C8, (PsHandler)fn_2_427DC}, // 0x1c8
    {2, PsRead_01C9, (PsHandler)fn_2_42828}, // 0x1c9
    {2, PsRead_01CA, (PsHandler)fn_2_4284C}, // 0x1ca
    {2, PsRead_01CB, (PsHandler)fn_2_4297C}, // 0x1cb
    {2, PsRead_01CC, (PsHandler)fn_2_42AAC}, // 0x1cc
    {2, PsRead_01CD, (PsHandler)fn_2_42ADC}, // 0x1cd
    {2, PsRead_01CE, (PsHandler)fn_2_42B08}, // 0x1ce
    {2, PsRead_01CF, (PsHandler)fn_2_42B18}, // 0x1cf
    {2, PsRead_01D0, (PsHandler)fn_2_42B44}, // 0x1d0
    {2, PsRead_01D1, (PsHandler)fn_2_42B70}, // 0x1d1
    {2, PsRead_01D2, (PsHandler)fn_2_42B9C}, // 0x1d2
    {2, PsRead_01D3, (PsHandler)fn_2_42BEC}, // 0x1d3
    {2, PsRead_01D4, (PsHandler)fn_2_42C84}, // 0x1d4
    {2, PsRead_01D5, (PsHandler)fn_2_42CB0}, // 0x1d5
    {2, PsRead_01D6, (PsHandler)fn_2_42CDC}, // 0x1d6
    {2, PsRead_01D7, (PsHandler)fn_2_42E1C}, // 0x1d7
    {2, PsRead_01D8, (PsHandler)fn_2_42F18}, // 0x1d8
    {2, 0, (PsHandler)fn_2_43044}, // 0x1d9
    {2, PsRead_01DA, (PsHandler)fn_2_4324C}, // 0x1da
    {2, PsRead_01DB, (PsHandler)fn_2_432E0}, // 0x1db
    {2, PsRead_01DC, (PsHandler)fn_2_43314}, // 0x1dc
    {2, PsRead_01DD, (PsHandler)fn_2_433E8}, // 0x1dd
    {2, PsRead_01DE, (PsHandler)fn_2_43424}, // 0x1de
    {2, PsRead_01DF, (PsHandler)fn_2_43460}, // 0x1df
    {2, PsRead_01E0, (PsHandler)fn_2_434F8}, // 0x1e0
    {2, PsRead_01E1, (PsHandler)fn_2_43528}, // 0x1e1
    {2, PsRead_01E2, (PsHandler)fn_2_43548}, // 0x1e2
    {2, PsRead_01E3, (PsHandler)fn_2_435C8}, // 0x1e3
    {2, PsRead_01E4, (PsHandler)fn_2_435F0}, // 0x1e4
    {2, PsRead_01E5, (PsHandler)fn_2_43614}, // 0x1e5
    {2, PsRead_01E6, (PsHandler)fn_2_43640}, // 0x1e6
    {2, PsRead_01E7, (PsHandler)fn_2_4368C}, // 0x1e7
    {2, PsRead_01E8, (PsHandler)fn_2_43870}, // 0x1e8
    {2, PsRead_01E9, (PsHandler)fn_2_4397C}, // 0x1e9
    {2, PsRead_01EA, (PsHandler)fn_2_437B0}, // 0x1ea
    {2, PsRead_01EB, (PsHandler)fn_2_4380C}, // 0x1eb
    {2, PsRead_01EC, (PsHandler)fn_2_43A08}, // 0x1ec
    {2, PsRead_01ED, (PsHandler)fn_2_43A3C}, // 0x1ed
    {2, PsRead_01EE, (PsHandler)fn_2_43A70}, // 0x1ee
    {2, PsRead_01EF, (PsHandler)fn_2_43A90}, // 0x1ef
    {2, PsRead_01F0, (PsHandler)fn_2_43B0C}, // 0x1f0
    {2, PsRead_01F1, (PsHandler)fn_2_43B78}, // 0x1f1
    {2, PsRead_01F2, (PsHandler)fn_2_43B9C}, // 0x1f2
    {2, PsRead_01F3, (PsHandler)fn_2_43BC0}, // 0x1f3
    {2, PsRead_01F4, (PsHandler)fn_2_43C08}, // 0x1f4
    {2, PsRead_01F5, (PsHandler)fn_2_43C18}, // 0x1f5
    {2, PsRead_01F6, (PsHandler)fn_2_43CA4}, // 0x1f6
    {2, PsRead_01F7, (PsHandler)fn_2_43CDC}, // 0x1f7
    {2, PsRead_01F8, (PsHandler)fn_2_43D10}, // 0x1f8
    {2, PsRead_01F9, (PsHandler)fn_2_43D88}, // 0x1f9
    {3, PsRead_01FA, (PsHandler)fn_2_4E7B0}, // 0x1fa
    {3, PsRead_01FB, (PsHandler)fn_2_4E7D4}, // 0x1fb
    {3, PsRead_01FC, (PsHandler)fn_2_4E800}, // 0x1fc
    {3, PsRead_01FD, (PsHandler)fn_2_4E888}, // 0x1fd
    {3, PsRead_01FE, (PsHandler)fn_2_4E894}, // 0x1fe
    {3, PsRead_01FF, (PsHandler)fn_2_4E8E4}, // 0x1ff
    {3, PsRead_0200, (PsHandler)fn_2_4E908}, // 0x200
    {3, PsRead_0201, (PsHandler)fn_2_4E92C}, // 0x201
    {3, PsRead_0202, (PsHandler)fn_2_4E988}, // 0x202
    {4, PsRead_0203, (PsHandler)fn_2_50B74}, // 0x203
    {4, PsRead_0204, (PsHandler)fn_2_50C78}, // 0x204
    {4, PsRead_0205, (PsHandler)fn_2_50DC0}, // 0x205
    {4, PsRead_0206, (PsHandler)fn_2_5126C}, // 0x206
    {4, 0, (PsHandler)fn_2_512F4}, // 0x207
    {4, PsRead_0208, (PsHandler)fn_2_514E8}, // 0x208
    {4, PsRead_0209, (PsHandler)fn_2_51540}, // 0x209
    {4, PsRead_020A, (PsHandler)fn_2_5156C}, // 0x20a
    {4, PsRead_020B, (PsHandler)fn_2_515E8}, // 0x20b
    {4, PsRead_020C, (PsHandler)fn_2_51B04}, // 0x20c
    {4, PsRead_020D, (PsHandler)fn_2_519B4}, // 0x20d
    {4, PsRead_020E, (PsHandler)fn_2_51AB8}, // 0x20e
    {4, PsRead_020F, (PsHandler)fn_2_51B2C}, // 0x20f
    {4, PsRead_0210, (PsHandler)fn_2_51B5C}, // 0x210
    {4, PsRead_0211, (PsHandler)fn_2_50F24}, // 0x211
    {4, PsRead_0212, (PsHandler)fn_2_51F08}, // 0x212
    {4, PsRead_0213, (PsHandler)fn_2_52020}, // 0x213
    {4, PsRead_0214, (PsHandler)fn_2_51B8C}, // 0x214
    {4, PsRead_0215, (PsHandler)fn_2_51C18}, // 0x215
    {4, PsRead_0216, (PsHandler)fn_2_51C80}, // 0x216
    {4, PsRead_0217, (PsHandler)fn_2_521FC}, // 0x217
    {4, PsRead_0218, (PsHandler)fn_2_51D0C}, // 0x218
    {4, PsRead_0219, (PsHandler)fn_2_52094}, // 0x219
    {4, PsRead_021A, (PsHandler)fn_2_52128}, // 0x21a
    {4, PsRead_021B, (PsHandler)fn_2_52190}, // 0x21b
    {5, PsRead_021C, (PsHandler)fn_2_48078}, // 0x21c
    {5, PsRead_021D, (PsHandler)fn_2_4812C}, // 0x21d
    {5, PsRead_021E, (PsHandler)fn_2_4C044}, // 0x21e
    {5, PsRead_021F, (PsHandler)fn_2_4BE30}, // 0x21f
    {5, PsRead_0220, (PsHandler)fn_2_4BF8C}, // 0x220
    {5, PsRead_0221, (PsHandler)fn_2_4BFDC}, // 0x221
    {5, 0, (PsHandler)fn_2_4C070}, // 0x222
    {5, 0, (PsHandler)fn_2_4C204}, // 0x223
    {5, PsRead_0224, (PsHandler)fn_2_4D6D0}, // 0x224
    {5, PsRead_0225, (PsHandler)fn_2_4C494}, // 0x225
    {5, PsRead_0226, (PsHandler)fn_2_4C568}, // 0x226
    {5, PsRead_0227, (PsHandler)fn_2_4C474}, // 0x227
    {5, PsRead_0228, (PsHandler)fn_2_4C610}, // 0x228
    {5, PsRead_0229, (PsHandler)fn_2_4C6AC}, // 0x229
    {5, PsRead_022A, (PsHandler)fn_2_4C714}, // 0x22a
    {5, PsRead_022B, (PsHandler)fn_2_4C9A0}, // 0x22b
    {5, PsRead_022C, (PsHandler)fn_2_4C824}, // 0x22c
    {5, PsRead_022D, (PsHandler)fn_2_4CA74}, // 0x22d
    {5, PsRead_022E, (PsHandler)fn_2_4CAA8}, // 0x22e
    {5, PsRead_022F, (PsHandler)fn_2_4CACC}, // 0x22f
    {5, PsRead_0230, (PsHandler)fn_2_4CBF8}, // 0x230
    {5, PsRead_0231, (PsHandler)fn_2_4CC8C}, // 0x231
    {5, PsRead_0232, (PsHandler)fn_2_4CCCC}, // 0x232
    {5, PsRead_0233, (PsHandler)fn_2_4CD28}, // 0x233
    {5, PsRead_0234, (PsHandler)fn_2_4CD6C}, // 0x234
    {5, PsRead_0235, (PsHandler)fn_2_4CDB0}, // 0x235
    {5, PsRead_0236, (PsHandler)fn_2_4CDF4}, // 0x236
    {5, PsRead_0237, (PsHandler)fn_2_4CE24}, // 0x237
    {5, PsRead_0238, (PsHandler)fn_2_4CEA8}, // 0x238
    {5, PsRead_0239, (PsHandler)fn_2_4CF34}, // 0x239
    {5, PsRead_023A, (PsHandler)fn_2_4CF80}, // 0x23a
    {5, PsRead_023B, (PsHandler)fn_2_4D150}, // 0x23b
    {5, PsRead_023C, (PsHandler)fn_2_4D164}, // 0x23c
    {5, 0, (PsHandler)fn_2_4D55C}, // 0x23d
    {5, 0, (PsHandler)fn_2_4D58C}, // 0x23e
    {5, 0, (PsHandler)fn_2_4D590}, // 0x23f
    {5, PsRead_0240, (PsHandler)fn_2_4CFA4}, // 0x240
    {5, PsRead_0241, (PsHandler)fn_2_4D058}, // 0x241
    {5, PsRead_0242, (PsHandler)fn_2_4D078}, // 0x242
    {5, PsRead_0243, (PsHandler)fn_2_4D0E4}, // 0x243
    {5, 0, (PsHandler)fn_2_4D170}, // 0x244
    {5, PsRead_0245, (PsHandler)fn_2_4D204}, // 0x245
    {5, PsRead_0246, (PsHandler)fn_2_4D2B0}, // 0x246
    {5, PsRead_0247, (PsHandler)fn_2_4D36C}, // 0x247
    {5, PsRead_0248, (PsHandler)fn_2_4D468}, // 0x248
    {5, PsRead_0249, (PsHandler)fn_2_4D53C}, // 0x249
    {5, PsRead_024A, (PsHandler)fn_2_4D42C}, // 0x24a
    {5, PsRead_024B, (PsHandler)fn_2_4D44C}, // 0x24b
    {5, PsRead_024C, (PsHandler)fn_2_48190}, // 0x24c
    {5, PsRead_024D, (PsHandler)fn_2_481C8}, // 0x24d
    {5, PsRead_024E, (PsHandler)fn_2_48234}, // 0x24e
    {5, PsRead_024F, (PsHandler)fn_2_482E8}, // 0x24f
    {5, PsRead_0250, (PsHandler)fn_2_48324}, // 0x250
    {5, PsRead_0251, (PsHandler)fn_2_48360}, // 0x251
    {5, PsRead_0252, (PsHandler)fn_2_4839C}, // 0x252
    {5, PsRead_0253, (PsHandler)fn_2_483D8}, // 0x253
    {5, PsRead_0254, (PsHandler)fn_2_48414}, // 0x254
    {5, PsRead_0255, (PsHandler)fn_2_48454}, // 0x255
    {5, PsRead_0256, (PsHandler)fn_2_4D670}, // 0x256
    {5, PsRead_0257, (PsHandler)fn_2_4D674}, // 0x257
    {5, PsRead_0258, (PsHandler)fn_2_4D678}, // 0x258
    {5, PsRead_0259, (PsHandler)fn_2_4D67C}, // 0x259
    {5, PsRead_025A, (PsHandler)fn_2_4D680}, // 0x25a
    {5, PsRead_025B, (PsHandler)fn_2_4D684}, // 0x25b
    {5, PsRead_025C, (PsHandler)fn_2_4D688}, // 0x25c
    {5, PsRead_025D, (PsHandler)fn_2_48484}, // 0x25d
    {6, PsRead_025E, (PsHandler)fn_2_3A2E4}, // 0x25e
    {6, PsRead_025F, (PsHandler)fn_2_3A30C}, // 0x25f
    {6, PsRead_0260, (PsHandler)fn_2_3A3E0}, // 0x260
    {6, PsRead_0261, (PsHandler)fn_2_3A6B8}, // 0x261
    {6, PsRead_0262, (PsHandler)fn_2_3A498}, // 0x262
    {6, PsRead_0263, (PsHandler)fn_2_3A5E0}, // 0x263
    {6, PsRead_0264, (PsHandler)fn_2_3A3EC}, // 0x264
    {6, PsRead_0265, (PsHandler)fn_2_3A720}, // 0x265
    {6, PsRead_0266, (PsHandler)fn_2_3A744}, // 0x266
    {6, PsRead_0267, (PsHandler)fn_2_3A870}, // 0x267
    {6, PsRead_0268, (PsHandler)fn_2_3A8C0}, // 0x268
    {7, PsRead_0269, (PsHandler)fn_2_527A8}, // 0x269
    {8, PsRead_026A, (PsHandler)fn_2_46EA8}, // 0x26a
    {8, PsRead_026B, (PsHandler)fn_2_46FC0}, // 0x26b
    {8, PsRead_026C, (PsHandler)fn_2_46FE0}, // 0x26c
    {8, PsRead_026D, (PsHandler)fn_2_4702C}, // 0x26d
    {8, 0, (PsHandler)fn_2_47078}, // 0x26e
    {8, PsRead_026F, (PsHandler)fn_2_471F0}, // 0x26f
    {9, PsRead_0270, (PsHandler)fn_2_35594}, // 0x270
    {9, PsRead_0271, (PsHandler)fn_2_355F4}, // 0x271
    {9, PsRead_0272, (PsHandler)fn_2_35640}, // 0x272
    {9, PsRead_0273, (PsHandler)fn_2_357BC}, // 0x273
    {9, PsRead_0274, (PsHandler)fn_2_35864}, // 0x274
    {9, 0, (PsHandler)fn_2_358F8}, // 0x275
    {9, PsRead_0276, (PsHandler)fn_2_35CCC}, // 0x276
    {9, PsRead_0277, (PsHandler)fn_2_35DDC}, // 0x277
    {10, PsRead_0278, (PsHandler)fn_2_361E4}, // 0x278
    {11, PsRead_0279, (PsHandler)fn_2_9C1A0}, // 0x279
    {11, PsRead_027A, (PsHandler)fn_2_9C1B0}, // 0x27a
    {11, PsRead_027B, (PsHandler)fn_2_9C288}, // 0x27b
    {11, PsRead_027C, (PsHandler)fn_2_9C378}, // 0x27c
    {11, PsRead_027D, (PsHandler)fn_2_9C400}, // 0x27d
    {11, PsRead_027E, (PsHandler)fn_2_9C4A8}, // 0x27e
    {11, PsRead_027F, (PsHandler)fn_2_9C4F0}, // 0x27f
    {11, PsRead_0280, (PsHandler)fn_2_9C534}, // 0x280
    {11, PsRead_0281, (PsHandler)fn_2_9C5B4}, // 0x281
    {11, PsRead_0282, (PsHandler)fn_2_9C5E0}, // 0x282
    {11, PsRead_0283, (PsHandler)fn_2_9C624}, // 0x283
    {11, PsRead_0284, (PsHandler)fn_2_9C64C}, // 0x284
    {11, PsRead_0285, (PsHandler)fn_2_9C66C}, // 0x285
    {11, PsRead_0286, (PsHandler)fn_2_9C6A8}, // 0x286
    {11, PsRead_0287, (PsHandler)fn_2_9C6CC}, // 0x287
    {11, PsRead_0288, (PsHandler)fn_2_9C768}, // 0x288
    {11, PsRead_0289, (PsHandler)fn_2_9C7C0}, // 0x289
    {11, PsRead_028A, (PsHandler)fn_2_9C818}, // 0x28a
    {11, PsRead_028B, (PsHandler)fn_2_9C8A0}, // 0x28b
    {11, PsRead_028C, (PsHandler)fn_2_9C968}, // 0x28c
    {11, PsRead_028D, (PsHandler)fn_2_9CA24}, // 0x28d
    {11, PsRead_028E, (PsHandler)fn_2_9CA60}, // 0x28e
    {11, PsRead_028F, (PsHandler)fn_2_9CA9C}, // 0x28f
    {11, PsRead_0290, (PsHandler)fn_2_9CAD8}, // 0x290
    {11, PsRead_0291, (PsHandler)fn_2_9CD48}, // 0x291
    {11, PsRead_0292, (PsHandler)fn_2_9CB14}, // 0x292
    {11, PsRead_0293, (PsHandler)fn_2_9CB44}, // 0x293
    {11, PsRead_0294, (PsHandler)fn_2_9CBE4}, // 0x294
    {11, PsRead_0295, (PsHandler)fn_2_9C6F8}, // 0x295
    {11, PsRead_0296, (PsHandler)fn_2_9CCE4}, // 0x296
    {11, PsRead_0297, (PsHandler)fn_2_9CD1C}, // 0x297
    {11, PsRead_0298, (PsHandler)fn_2_9CD84}, // 0x298
    {11, PsRead_0299, (PsHandler)fn_2_9CDB4}, // 0x299
    {11, PsRead_029A, (PsHandler)fn_2_9CE10}, // 0x29a
    {11, PsRead_029B, (PsHandler)fn_2_9CE8C}, // 0x29b
    {11, PsRead_029C, (PsHandler)fn_2_9CEAC}, // 0x29c
    {11, PsRead_029D, (PsHandler)fn_2_9CEEC}, // 0x29d
    {11, PsRead_029E, (PsHandler)fn_2_9CF04}, // 0x29e
    {11, PsRead_029F, (PsHandler)fn_2_9CF48}, // 0x29f
    {11, PsRead_02A0, (PsHandler)fn_2_9CF6C}, // 0x2a0
    {11, PsRead_02A1, (PsHandler)fn_2_9CF7C}, // 0x2a1
    {11, PsRead_02A2, (PsHandler)fn_2_9CF98}, // 0x2a2
    {11, 0, (PsHandler)fn_2_9CFEC}, // 0x2a3
    {11, PsRead_02A4, (PsHandler)fn_2_9CE6C}, // 0x2a4
    {11, PsRead_02A5, (PsHandler)fn_2_9D03C}, // 0x2a5
    {11, PsRead_02A6, (PsHandler)fn_2_9D06C}, // 0x2a6
    {11, PsRead_02A7, (PsHandler)fn_2_9D0A0}, // 0x2a7
    {11, PsRead_02A8, (PsHandler)fn_2_9D138}, // 0x2a8
    {11, PsRead_02A9, (PsHandler)fn_2_9D16C}, // 0x2a9
    {11, PsRead_02AA, (PsHandler)fn_2_9D204}, // 0x2aa
    {11, PsRead_02AB, (PsHandler)fn_2_9D270}, // 0x2ab
    {11, PsRead_02AC, (PsHandler)fn_2_9D2C8}, // 0x2ac
    {11, PsRead_02AD, (PsHandler)fn_2_9D320}, // 0x2ad
    {11, PsRead_02AE, (PsHandler)fn_2_9D3C4}, // 0x2ae
    {11, PsRead_02AF, (PsHandler)fn_2_9D468}, // 0x2af
    {11, PsRead_02B0, (PsHandler)fn_2_9D530}, // 0x2b0
    {11, PsRead_02B1, (PsHandler)fn_2_9D5F8}, // 0x2b1
    {11, PsRead_02B2, (PsHandler)fn_2_9D61C}, // 0x2b2
    {11, PsRead_02B3, (PsHandler)fn_2_9D62C}, // 0x2b3
    {11, PsRead_02B4, (PsHandler)fn_2_9D650}, // 0x2b4
    {11, PsRead_02B5, (PsHandler)fn_2_9D674}, // 0x2b5
    {11, PsRead_02B6, (PsHandler)fn_2_9D698}, // 0x2b6
    {11, PsRead_02B7, (PsHandler)fn_2_9D6B4}, // 0x2b7
    {11, PsRead_02B8, (PsHandler)fn_2_9D6E8}, // 0x2b8
    {11, PsRead_02B9, (PsHandler)fn_2_9D8B8}, // 0x2b9
    {11, PsRead_02BA, (PsHandler)fn_2_9DA88}, // 0x2ba
    {11, PsRead_02BB, (PsHandler)fn_2_9DB9C}, // 0x2bb
    {11, PsRead_02BC, (PsHandler)fn_2_9DD1C}, // 0x2bc
    {11, PsRead_02BD, (PsHandler)fn_2_9DDCC}, // 0x2bd
    {11, PsRead_02BE, (PsHandler)fn_2_9DE60}, // 0x2be
    {11, PsRead_02BF, (PsHandler)fn_2_9DE80}, // 0x2bf
    {11, PsRead_02C0, (PsHandler)fn_2_9DEA0}, // 0x2c0
    {11, PsRead_02C1, (PsHandler)fn_2_9DEB0}, // 0x2c1
    {12, PsRead_02C2, (PsHandler)fn_2_9E4FC}, // 0x2c2
    {12, PsRead_02C3, (PsHandler)fn_2_9E534}, // 0x2c3
    {12, PsRead_02C4, (PsHandler)fn_2_9E5AC}, // 0x2c4
    {12, PsRead_02C5, (PsHandler)fn_2_9E648}, // 0x2c5
    {12, PsRead_02C6, (PsHandler)fn_2_9E744}, // 0x2c6
    {12, PsRead_02C7, (PsHandler)fn_2_9E8E4}, // 0x2c7
    {12, PsRead_02C8, (PsHandler)fn_2_9E95C}, // 0x2c8
    {12, PsRead_02C9, (PsHandler)fn_2_9EAAC}, // 0x2c9
    {12, PsRead_02CA, (PsHandler)fn_2_9EBC8}, // 0x2ca
    {12, PsRead_02CB, (PsHandler)fn_2_9EBD8}, // 0x2cb
    {12, PsRead_02CC, (PsHandler)fn_2_9EC64}, // 0x2cc
    {12, PsRead_02CD, (PsHandler)fn_2_9ECE0}, // 0x2cd
    {12, PsRead_02CE, (PsHandler)fn_2_9ED60}, // 0x2ce
    {13, PsRead_02CF, (PsHandler)fn_2_9F4F4}, // 0x2cf
    {13, PsRead_02D0, (PsHandler)fn_2_9F3C4}, // 0x2d0
    {13, PsRead_02D1, (PsHandler)fn_2_9F404}, // 0x2d1
    {13, PsRead_02D2, (PsHandler)fn_2_9F444}, // 0x2d2
    {13, PsRead_02D3, (PsHandler)fn_2_9F484}, // 0x2d3
    {13, PsRead_02D4, (PsHandler)fn_2_9F4A8}, // 0x2d4
    {13, PsRead_02D5, (PsHandler)fn_2_9F5D0}, // 0x2d5
    {13, PsRead_02D6, (PsHandler)fn_2_9F638}, // 0x2d6
    {13, PsRead_02D7, (PsHandler)fn_2_9F6AC}, // 0x2d7
    {13, PsRead_02D8, (PsHandler)fn_2_9F6D8}, // 0x2d8
    {13, PsRead_02D9, (PsHandler)fn_2_9F708}, // 0x2d9
    {13, PsRead_02DA, (PsHandler)fn_2_9F734}, // 0x2da
    {13, PsRead_02DB, (PsHandler)fn_2_9F870}, // 0x2db
    {13, PsRead_02DC, (PsHandler)fn_2_9F89C}, // 0x2dc
    {13, PsRead_02DD, (PsHandler)fn_2_9FDB8}, // 0x2dd
    {13, PsRead_02DE, (PsHandler)fn_2_9FE00}, // 0x2de
    {13, PsRead_02DF, (PsHandler)fn_2_9FE24}, // 0x2df
    {13, PsRead_02E0, (PsHandler)fn_2_9FE44}, // 0x2e0
    {13, PsRead_02E1, (PsHandler)fn_2_9FE7C}, // 0x2e1
    {13, PsRead_02E2, (PsHandler)fn_2_9FEA8}, // 0x2e2
    {13, PsRead_02E3, (PsHandler)fn_2_9FED8}, // 0x2e3
    {13, PsRead_02E4, (PsHandler)fn_2_9FEE8}, // 0x2e4
    {13, PsRead_02E5, (PsHandler)fn_2_9FF60}, // 0x2e5
    {14, 0, 0}, // 0x2e6
    {14, 0, 0}, // 0x2e7
    {14, 0, 0}, // 0x2e8
    {14, 0, 0}, // 0x2e9
    {15, 0, 0}, // 0x2ea
};

#include "shared/CSocketPS.inc"

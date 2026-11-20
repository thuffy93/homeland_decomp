// Host-side script API on the current account player (alone unk_13CB64, server unk_0D1578).
// Generated from the assembly: simple call chains only; the callees are
// reached through game/ScriptBuiltinCallees.h by their alone address.
// Function names are placeholders (their alone address).
// NONMATCHING: the other functions of this unit are not written yet.
#include "types.h"
#define SBD_DECLARE
#include "game/ScriptBuiltinCallees.h"

struct VT54 {
    u8 unk0[0x54];
    virtual int v8();
    virtual int vC();
    virtual int v10();
    virtual int v14();
    virtual int v18();
    virtual int v1C();
    virtual int v20();
    virtual int v24();
    virtual int v28();
    virtual int v2C();
    virtual int v30();
    virtual int v34();
    virtual int v38();
    virtual int v3C();
    virtual int v40();
    virtual int v44();
    virtual int v48();
    virtual int v4C();
    virtual int v50();
    virtual int v54();
    virtual int v58();
    virtual int v5C();
    virtual int v60();
    virtual int v64();
    virtual int v68();
    virtual int v6C();
    virtual int v70();
    virtual int v74();
    virtual int v78();
    virtual int v7C();
    virtual int v80();
    virtual int v84();
    virtual int v88();
    virtual int v8C();
    virtual int v90();
    virtual int v94();
    virtual int v98();
    virtual int v9C();
    virtual int vA0();
    virtual int vA4();
    virtual int vA8();
    virtual int vAC();
    virtual int vB0();
    virtual int vB4();
    virtual int vB8();
    virtual int vBC();
    virtual int vC0();
    virtual int vC4();
    virtual int vC8();
    virtual int vCC();
    virtual int vD0();
    virtual int vD4();
    virtual int vD8();
    virtual int vDC();
    virtual int vE0();
    virtual int vE4();
    virtual int vE8();
    virtual int vEC();
    virtual int vF0();
    virtual int vF4();
    virtual int vF8();
    virtual int vFC();
    virtual int v100();
};

struct VT0 {
    virtual int v8();
    virtual int vC();
    virtual int v10(int);
    virtual int v14();
    virtual int v18(f32);
    virtual int v1C();
    virtual int v20();
    virtual int v24(int);
    virtual int v28(int);
};

int Host13CBC8(int p0) {
    return SBC_2304((int)((u8*)((VT54*)SBC_C388C(SBC_11AA24()))->v100() + 0x4C), p0);
}

int Host13CC14() {
    return *(u8*)((u8*)((VT54*)SBC_C388C(SBC_11AA24()))->v100() + 0x51);
}

int Host13CC4C() {
    return *(u8*)((u8*)((VT54*)SBC_C388C(SBC_11AA24()))->v100() + 0x50);
}

int Host13CCB8(int p0) {
    return SBC_110710(((VT54*)SBC_C388C(SBC_11AA24()))->v100(), p0);
}

int Host13CD64(int p0) {
    return SBC_110A94(((VT54*)SBC_C388C(SBC_11AA24()))->v100(), p0);
}

int Host13CDAC(int p0) {
    return SBC_110A54(((VT54*)SBC_C388C(SBC_11AA24()))->v100(), (u16)p0);
}

int Host13CE58() {
    return SBC_110B48(((VT54*)SBC_C388C(SBC_11AA24()))->v100(), 1);
}

int Host13CE94() {
    return SBC_B5D04(SBC_BD92C(SBC_11AA24()));
}

int Host13CEBC(int p0) {
    return SBC_110710(((VT54*)SBC_C388C(SBC_11AA24()))->v100(), p0);
}

int Host13D348(int p0) {
    return SBC_BF244(SBC_C388C(SBC_11AA24()), p0, 1);
}

int Host13D384(int p0) {
    return SBC_BF2E0(SBC_C388C(SBC_11AA24()), p0, 1);
}

int Host13D3C0() {
    return SBC_BF238(SBC_C388C(SBC_11AA24()));
}

int Host13D3E8(int p0) {
    int t1 = SBC_C388C(SBC_11AA24());
    return SBC_BF37C(t1, p0, *(s16*)((u8*)t1 + 0x5C4));
}

int Host13D464() {
    return *(int*)((u8*)SBC_C388C(SBC_11AA24()) + 0x5C0);
}

int Host13D48C() {
    return *(s16*)((u8*)SBC_C388C(SBC_11AA24()) + 0x5C4);
}

int Host13D4B4(int p0) {
    int t1 = SBC_C388C(SBC_11AA24());
    return SBC_BF37C(t1, *(int*)((u8*)t1 + 0x5C0), (s16)p0);
}

int Host13D540() {
    return SBC_BF46C(SBC_C388C(SBC_11AA24()));
}

int Host13D5F4() {
    return (u8)(*(int*)((u8*)SBC_C388C(SBC_11AA24()) + 0x4EC) != 0);
}

int Host13D638(int p0) {
    return SBC_80006A3C(p0);
}

void Host13D658(int p0, int p1) {
    SBC_13D67C(p0, p1, 0);
}

void Host13D75C(int p0, int p1) {
    SBC_13D780(p0, p1, 0);
}

int Host13D9BC() {
    return *(s16*)((u8*)SBC_C388C(SBC_11AA24()) + 0x620);
}

int Host13D9E4(int p0) {
    int t1 = SBC_BD92C(SBC_11AA24());
    int t3 = SBC_BD92C(SBC_11EA74(p0));
    return (u8)(SBC_B96B0(t1, t3));
}

bool Host13DA3C() {
    return (u8)SBC_B97A4(SBC_BD92C(SBC_11AA24())) != 0;
}

int Host13DA70(int p0) {
    int t1 = SBC_BD92C(SBC_11AA24());
    int t3 = SBC_BD92C(SBC_11EA74(p0));
    return SBC_B97BC(t1, t3);
}

int Host13DAF8(int p0) {
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_14A310(p0);
    return SBC_BB884(t1, t2);
}

bool Host13DB48(int p0) {
    int t1 = SBC_BD92C(SBC_11AA24());
    int t3 = SBC_BD92C(SBC_11EA74(p0));
    return (u8)(SBC_B9D24(t1, t3)) != 0;
}

int Host13DBA8(int p0, int p1, int p2) {
    return SBC_C0148(SBC_C388C(SBC_11AA24()), p0, (u16)p1, p2, 1);
}

void Host13DBFC(int p0, int p1, int p2) {
    int t1 = SBC_C388C(SBC_11AA24());
    if ((u8)SBC_2088C(t1)) {
        SBC_C0148(t1, p0, (u16)p1, p2, 0);
    }
}

int Host13DC64() {
    return *(s16*)((u8*)SBC_C388C(SBC_11AA24()) + 0x5C8);
}

int Host13DE1C(int p0, int p1) {
    int t0 = SBC_149DB0(p0);
    return SBC_C0C10(SBC_C388C(SBC_11AA24()), t0, p1);
}

int Host13DE68() {
    return SBC_C0CC0(SBC_C388C(SBC_11AA24()));
}

int Host13DE90(int p0) {
    return SBC_BEB6C(SBC_C388C(SBC_11AA24()), (u8)(p0 != 0));
}

int Host13DED0(int p0) {
    return SBC_C09BC(SBC_C388C(SBC_11AA24()), p0);
}

int Host13DF1C(int p0, int p1) {
#ifdef MODULE_SERVER
    return SBC_1477A8((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1);
#else
    return SBC_1477A8((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1);
#endif
}

int Host13DF68(int p0, int p1) {
#ifdef MODULE_SERVER
    return SBC_147840((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1);
#else
    return SBC_147840((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1);
#endif
}

int Host13DFB4(int p0, int p1) {
#ifdef MODULE_SERVER
    return SBC_147914((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1);
#else
    return SBC_147914((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1);
#endif
}

int Host13E000(int p0, int p1) {
#ifdef MODULE_SERVER
    return SBC_1479D8((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1);
#else
    return SBC_1479D8((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1);
#endif
}

int Host13E164(int p0, int p1) {
#ifdef MODULE_SERVER
    return SBC_147F1C((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1);
#else
    return SBC_147F1C((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1);
#endif
}

void Host13E1B0() {
    SBC_C388C(SBC_11AA24());
}

int Host13E1D8(int p0, int p1) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_149DB0(p1);
    int t3 = SBC_149DB0(p0);
    return SBC_147FDC((int)((u8*)t1 + 0x6A8), t3, t2);
#else
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_149DB0(p1);
    int t3 = SBC_149DB0(p0);
    return SBC_147FDC((int)((u8*)t1 + 0x688), t3, t2);
#endif
}

int Host13E23C(int p0) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_149DB0(p0);
    return SBC_148144((int)((u8*)t1 + 0x6A8), t2);
#else
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_149DB0(p0);
    return SBC_148144((int)((u8*)t1 + 0x688), t2);
#endif
}

int Host13E28C(int p0) {
    int t1 = SBC_C388C(SBC_11AA24());
    int t3 = SBC_BD92C(SBC_11EA74(p0));
    return SBC_C0D48(t1, t3);
}

int Host13E2DC(int p0) {
#ifdef MODULE_SERVER
    return SBC_148A34((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0);
#else
    return SBC_148A34((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0);
#endif
}

int Host13E318(int p0, int p1, int p2) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_149DB0(p2);
    return SBC_148ADC((int)((u8*)t1 + 0x6A8), p0, p1, 0, t2);
#else
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_149DB0(p2);
    return SBC_148ADC((int)((u8*)t1 + 0x688), p0, p1, 0, t2);
#endif
}

int Host13E37C(int p0, int p1, int p2, int p3, int p4, int p5) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_149DB0(p5);
    return SBC_148B78((int)((u8*)t1 + 0x6A8), p0, p1, p2, p3, p4, 0, t2);
#else
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_149DB0(p5);
    return SBC_148B78((int)((u8*)t1 + 0x688), p0, p1, p2, p3, p4, 0, t2);
#endif
}

int Host13E3F8(int p0, int p1, int p2, int p3) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_149DB0(p3);
    return SBC_148ADC((int)((u8*)t1 + 0x6A8), p0, p1, p2, t2);
#else
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_149DB0(p3);
    return SBC_148ADC((int)((u8*)t1 + 0x688), p0, p1, p2, t2);
#endif
}

int Host13E460(int p0, int p1, int p2, int p3, int p4, int p5, int p6) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_149DB0(p6);
    return SBC_148B78((int)((u8*)t1 + 0x6A8), p0, p1, p2, p3, p4, p5, t2);
#else
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_149DB0(p6);
    return SBC_148B78((int)((u8*)t1 + 0x688), p0, p1, p2, p3, p4, p5, t2);
#endif
}

int Host13E600() {
#ifdef MODULE_SERVER
    return SBC_1484F4((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8));
#else
    return SBC_1484F4((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688));
#endif
}

int Host13E62C() {
#ifdef MODULE_SERVER
    return SBC_148584((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8));
#else
    return SBC_148584((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688));
#endif
}

int Host13E6BC() {
    return SBC_A049C();
}

int Host13E6DC() {
    return SBC_A047C();
}

void Host13E7C0() {
#ifdef MODULE_SERVER
    SBC_1486A4((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8));
#else
    SBC_1486A4((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688));
#endif
}

int Host13E7F0() {
#ifdef MODULE_SERVER
    return SBC_148700((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8));
#else
    return SBC_148700((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688));
#endif
}

int Host13E81C() {
#ifdef MODULE_SERVER
    return SBC_148790((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8));
#else
    return SBC_148790((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688));
#endif
}

int Host13E854(int p0, int p1, int p2) {
#ifdef MODULE_SERVER
    return SBC_148840((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1, p2);
#else
    return SBC_148840((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1, p2);
#endif
}

int Host13E8A8(int p0, int p1, int p2) {
#ifdef MODULE_SERVER
    return SBC_148CF4((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1, p2);
#else
    return SBC_148CF4((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1, p2);
#endif
}

int Host13E8FC() {
#ifdef MODULE_SERVER
    return SBC_148E10((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8));
#else
    return SBC_148E10((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688));
#endif
}

int Host13E928(int p0, int p1, int p2) {
#ifdef MODULE_SERVER
    return SBC_148E9C((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1, p2);
#else
    return SBC_148E9C((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1, p2);
#endif
}

int Host13E97C(int p0, int p1) {
#ifdef MODULE_SERVER
    return SBC_148F98((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1);
#else
    return SBC_148F98((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1);
#endif
}

int Host13E9C8() {
    return SBC_C1154(SBC_C388C(SBC_11AA24()));
}

int Host13E9F0() {
    return SBC_C15D8(SBC_C388C(SBC_11AA24()));
}

int Host13EA78(int p0) {
    return SBC_C0D6C(SBC_C388C(SBC_11AA24()), p0, 1);
}

bool Host13EAB4(int p0) {
    return (u8)(SBC_C0DE8(SBC_C388C(SBC_11AA24()), p0)) != 0;
}

int Host13EAF8(int p0) {
    return SBC_C0D6C(SBC_C388C(SBC_11AA24()), p0, 0);
}

int Host13EB34(int p0) {
    return SBC_C0E20(p0);
}

int Host13ECF8(int p0, int p1, int p2, int p3, int p4, f32 fp0) {
#ifdef MODULE_SERVER
    return SBC_1481DC((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1, p2, p3, p4, 0, fp0);
#else
    return SBC_1481DC((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1, p2, p3, p4, 0, fp0);
#endif
}

int Host13EDE4(int p0, int p1, int p2, int p3, int p4) {
#ifdef MODULE_SERVER
    return SBC_1483B8((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1, p2, p3, p4);
#else
    return SBC_1483B8((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1, p2, p3, p4);
#endif
}

void Host13EF70() {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(587)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        SBC_A3668();
    }
#else
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(587)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_A3668();
    }
#endif
}

void Host13EFD0(int p0, int p1, f32 fp0, f32 fp1, f32 fp2) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(588)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v18(fp0);
        ((VT0*)SBD_4ACB8)->v18(fp1);
        ((VT0*)SBD_4ACB8)->v18(fp2);
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v28(p1);
        SBC_A3668();
    }
#else
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(588)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018B2C(SBD_4ACB8, fp0);
        SBC_80018B2C(SBD_4ACB8, fp1);
        SBC_80018B2C(SBD_4ACB8, fp2);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_A3668();
    }
#endif
}

void Host13F0C0(int p0, int p1, f32 fp0, f32 fp1, f32 fp2) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(589)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v18(fp0);
        ((VT0*)SBD_4ACB8)->v18(fp1);
        ((VT0*)SBD_4ACB8)->v18(fp2);
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v28(p1);
        SBC_A3668();
    }
#else
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(589)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018B2C(SBD_4ACB8, fp0);
        SBC_80018B2C(SBD_4ACB8, fp1);
        SBC_80018B2C(SBD_4ACB8, fp2);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_A3668();
    }
#endif
}

void Host13F30C(int p0, int p1, int p2) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_11EA74(p0);
    SBC_A31D0(t1);
    u16 l1 = *(u16*)((u8*)t2 + 0x0);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(590)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v10(l1);
        ((VT0*)SBD_4ACB8)->v28(p1);
        ((VT0*)SBD_4ACB8)->v28(p2);
        SBC_A3668();
    }
#else
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_11EA74(p0);
    SBC_A31D0(t1);
    u16 l1 = *(u16*)((u8*)t2 + 0x0);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(590)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018A94(SBD_4ACB8, (s16)l1);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_80018ACC(SBD_4ACB8, p2);
        SBC_A3668();
    }
#endif
}

void Host13F3D4(int p0, int p1) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(590)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v28(p1);
        SBC_A3668();
    }
#else
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(590)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_A3668();
    }
#endif
}

void Host13F480(int p0, int p1, f32 fp0) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(591)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v18(fp0);
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v28(p1);
        SBC_A3668();
    }
#else
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(591)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018B2C(SBD_4ACB8, fp0);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_A3668();
    }
#endif
}

void Host13F538(int p0, int p1) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(592)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v28(p1);
        SBC_A3668();
    }
#else
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(592)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_A3668();
    }
#endif
}

void Host13F5D0(int p0, int p1, f32 fp0) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(593)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v18(fp0);
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v28(p1);
        SBC_A3668();
    }
#else
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(593)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018B2C(SBD_4ACB8, fp0);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_A3668();
    }
#endif
}

void Host13F688(int p0, int p1) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(594)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v28(p1);
        SBC_A3668();
    }
#else
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(594)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_A3668();
    }
#endif
}

void Host13F720(int p0, int p1, f32 fp0) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(595)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v18(fp0);
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v28(p1);
        SBC_A3668();
    }
#else
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(595)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018B2C(SBD_4ACB8, fp0);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_A3668();
    }
#endif
}

void Host13F7D8(int p0, int p1) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(596)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v28(p1);
        SBC_A3668();
    }
#else
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(596)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_A3668();
    }
#endif
}

void Host13F870(f32 fp0) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(597)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v18(fp0);
        SBC_A3668();
    }
#else
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(597)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018B2C(SBD_4ACB8, fp0);
        SBC_A3668();
    }
#endif
}

void Host13F974(int p0) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(605)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v24((s16)p0);
        SBC_A3668();
    }
#else
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    u16 l0 = *(u16*)((u8*)t1 + 0x0);
    if ((u8)SBC_A35EC(605)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018A94(SBD_4ACB8, (s16)p0);
        SBC_A3668();
    }
#endif
}

#include "shared/HostApi13CB64.m2c.inc"

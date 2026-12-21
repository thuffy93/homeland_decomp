// Host-side script API on creatures and the world (alone unk_13689C, server unk_0CAEA0).
// Generated from the assembly: simple call chains only; the callees are
// reached through game/ScriptBuiltinCallees.h by their alone address.
// Function names are placeholders (their alone address).
// NONMATCHING: the other functions of this unit are not written yet.
// Open functions (2026-12-21):
// - World13AE38: the original returns (linked != 0) with subfe straight into
//   r3 and the r30/r31 restores interleaved. `return linked;` (bool) adds a
//   clrlwi; `return linked != 0;` drops it but schedules the restores after.
//   int/u32 returns, a bool local, CreatureLinked() (CCreature.h) with and
//   without != 0 / ?: did not give both.
// - World13B2E0: the original stores cls to 0x8(r1) (never reloaded) in the
//   no-target branch and keeps id in r31 (ours r28). A const int& / int*
//   class inline, a function-scope cls, a NeedsTarget-style inline and moving
//   tid did not give the store.
// - World138134: the count loop as an inline returning n (FillList) gets
//   98-99%; the original sets i before loading mCount and n with its own li,
//   and the Make temporary sits at 0x10 (ours 0x14). Declaration orders of
//   i/n, n++ in the call, a named ScriptValue and a by-value list did not.
#include "types.h"
#define SBD_DECLARE
// The technique tables are typed arrays (WorldApi13689C.hand2.inc); keep the
// callee header's plain int declarations out of their way.
#define gTechniqueInfo gTechniqueInfo_sbd
#define gTechniqueClass gTechniqueClass_sbd
#include "game/ScriptBuiltinCallees.h"
#undef gTechniqueInfo
#undef gTechniqueClass
#ifdef MODULE_SERVER
#define fn_800087E0 fn_800087E0_h
#define gModelInfo gModelInfo_h
#define gCitizenNames gCitizenNames_h
#define fn_8001A938 fn_8001A938_h
#include "game/GodState.h"
#undef fn_800087E0
#undef gModelInfo
#undef gCitizenNames
#undef fn_8001A938
#endif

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
    virtual int v64(int);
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
    virtual int v104();
    virtual int v108();
    virtual int v10C();
    virtual int v110();
    virtual int v114();
    virtual int v118();
    virtual int v11C();
    virtual int v120();
    virtual int v124();
    virtual int v128();
    virtual int v12C();
    virtual int v130();
    virtual int v134();
    virtual int v138();
    virtual int v13C();
    virtual int v140();
    virtual int v144(int, int);
    virtual int v148();
};

struct VT0 {
    virtual int v8();
    virtual int vC(int);
    virtual int v10(int);
    virtual int v14(int);
    virtual int v18(f32);
    virtual int v1C();
    virtual int v20();
    virtual int v24(int);
    virtual int v28(int);
};

int World136978() {
    return *(u16*)((u8*)SBC_11AA24() + 0x0);
}

bool World13699C() {
    return *(u8*)((u8*)SBC_11AA24() + 0x48) != 0;
}

int World1369C8() {
    return ((VT54*)SBC_11AA24())->v98();
}

int World1369F8() {
    return ((VT54*)SBC_11AA24())->v10();
}

int World136A28() {
    return *(u16*)((u8*)SBC_11AA24() + 0x2);
}

int World136BB0() {
    return *(s16*)((u8*)SBC_11AA24() + 0xE);
}

int World136BD4() {
    return (s16)SBC_1D714(SBC_11AA24());
}

int World136D34() {
    return *(s16*)((u8*)SBC_11AA24() + 0x1A);
}

int World136D58() {
    return (s16)SBC_1E2B4(SBC_11AA24());
}

void World136DC0(int p0) {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_1E344(t0, p0);
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    s16 l1 = *(s16*)((u8*)t0 + 0x1A);
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(411)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v24(l1);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_1E344(t0, p0);
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    s16 l1 = *(s16*)((u8*)t0 + 0x1A);
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(411)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018A94(SBD_4ACB8, l1);
        SBC_A3668();
    }
#endif
}

int World136E4C(f32 fp0) {
    return SBC_AF2E8(SBC_11AA24(), fp0);
}

int World136FA4() {
    return *(u8*)((u8*)SBC_11AA24() + 0x14);
}

int World137028() {
    return *(int*)((u8*)SBC_11AA24() + 0x10);
}

int World13709C() {
    return (u8)SBC_1D990(SBC_11AA24());
}

int World1370C4() {
    return (u8)SBC_1DA50(SBC_11AA24());
}

int World1370EC() {
    return (u8)SBC_1DAF4(SBC_11AA24());
}

int World137114() {
    return (s16)(SBC_1DD48(SBC_11AA24(), 1));
}

int World137140() {
    return (s16)SBC_1DF88(SBC_11AA24());
}

f32 World137168() {
    return *(f32*)((u8*)SBC_11AA24() + 0x8);
}

int World1372D8() {
    int t0 = SBC_11AA24();
    SBC_CB3CC((int)((u8*)t0 + 0x16C));
    return SBC_CC1C0((int)((u8*)t0 + 0x16C));
}

int World1373A0() {
    return (s8)(*(u8*)((u8*)SBC_11AA24() + 0x18E));
}

int World1373C8() {
    return (s8)(*(u8*)((u8*)SBC_11AA24() + 0x18F));
}

int World1373F0() {
    return (s8)(*(u8*)((u8*)SBC_11AA24() + 0x190));
}

int World137458() {
    return *(u8*)((u8*)SBC_11AA24() + 0x40);
}

bool World1375F8() {
    return (u8)((VT54*)SBC_11AA24())->v6C() != 0;
}

bool World137788() {
    return (u8)((VT54*)SBC_11AA24())->v70() != 0;
}

int World137834(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    return SBC_1E3F4(t0, t1);
}

int World137880(int p0) {
    return (u8)(SBC_ADBB8(SBC_11AA24(), (u16)p0));
}

int World1378B8() {
    int t0 = SBC_11AA24();
    return SBC_14506C(*(f32*)((u8*)t0 + 0x28), *(f32*)((u8*)t0 + 0x2C));
}

int World13793C() {
    return (u8)SBC_1E4B0(SBC_11AA24());
}

f32 World137ABC() {
    return *(f32*)((u8*)SBC_11AA24() + 0x50);
}

int World137B38(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    return SBC_AE01C(t0, t1);
}

int World137C2C() {
    return SBC_ADE28(SBC_11AA24());
}

int World13831C(int p0) {
    int t0 = SBC_11AA24();
    return SBC_138134(p0, t0, 0);
}

int World13835C(int p0) {
    int t0 = SBC_11AA24();
    return SBC_138134(p0, t0, 1);
}

int World13839C(int p0, f32 fp0) {
    int t0 = SBC_14A310(p0);
    return SBC_B1ECC(SBC_11AA24(), t0, (void*)SBC_B211C, fp0);
}

int World1383EC(int p0, f32 fp0) {
    int t0 = SBC_14A310(p0);
    return SBC_B1ECC(SBC_11AA24(), t0, (void*)SBC_B213C, fp0);
}

int World13843C(int p0, f32 fp0) {
    int t0 = SBC_14A310(p0);
    return SBC_B1ECC(SBC_11AA24(), t0, (void*)SBC_B2168, fp0);
}

int World13848C(int p0, int p1, f32 fp0) {
    int t0 = SBC_14A310(p0);
    return SBC_BB650(SBC_BD92C(SBC_11AA24()), t0, (u8)(p1 != 0), fp0);
}

int World138550(int p0, int p1) {
    int t0 = SBC_14A310(p0);
    return SBC_BB79C(SBC_BD92C(SBC_11AA24()), t0, (u8)(p1 != 0));
}

bool World1385A4(f32 fp0) {
    bool r = (u8)(SBC_B2194(SBC_11AA24(), fp0)) != 0; return r;
}

int World138618(int p0) {
    return SBC_B0E5C(SBC_11AA24(), p0, 0);
}

int World138650(int p0) {
    return SBC_B0E5C(SBC_11AA24(), p0, 1);
}

int World138688(int p0) {
    return SBC_B0F10(SBC_11AA24(), p0);
}

int World1386BC() {
    return SBC_B0FC8(SBC_11AA24());
}

void World1386E0() {
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(430)) {
#ifdef MODULE_SERVER
        ((VT0*)SBD_4ACB8)->v10(l0);
#else
        SBC_80018A94(SBD_4ACB8, (s16)l0);
#endif
        SBC_A3668();
    }
#ifdef MODULE_SERVER
    gActingList.Remove(*(u16*)((u8*)t0 + 0x0));
#endif
}

void World138740() {
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(429)) {
#ifdef MODULE_SERVER
        ((VT0*)SBD_4ACB8)->v10(l0);
#else
        SBC_80018A94(SBD_4ACB8, (s16)l0);
#endif
        SBC_A3668();
    }
#ifdef MODULE_SERVER
    gActingList.CreatureCall9(*(u16*)((u8*)t0 + 0x0));
#endif
}

int World1387A0(int p0, int p1) {
    return SBC_B1478(SBC_11AA24(), (u8)(p0 != 0), (u8)(p1 != 0));
}

int World138864() {
#ifdef MODULE_SERVER
    return *(int*)((u8*)*(int*)((u8*)SBC_11AA24() + 0x110) + 0x104);
#else
    return *(int*)((u8*)*(int*)((u8*)SBC_11AA24() + 0x110) + 0xC0);
#endif
}

int World13888C(int p0) {
    return SBC_B0C68(SBC_11AA24(), (u8)(p0 != 0));
}

int World1388C8() {
    return ((VT54*)SBC_11AA24())->v144(SBD_A8FBC, 10);
}

int World138908() {
    return ((VT54*)SBC_11AA24())->v144(SBD_A8FBC, 5);
}

int World138948() {
    return ((VT54*)SBC_11AA24())->v144(SBD_A8FBC, 20);
}

int World138988() {
    return ((VT54*)SBC_11AA24())->v148();
}

int World138A38() {
    return SBC_B1908(SBC_11AA24());
}

int World138A5C(int p0) {
    int t0 = SBC_11AA24();
    int t2 = SBC_C388C(SBC_11EA74(p0));
    return SBC_B1BA4(t0, SBD_A8FBC, t2);
}

void World138B34(f32 fp0, f32 fp1, f32 fp2) {
    SBC_AF380(SBC_11AA24(), fp2);
    SBC_138AB8(fp0, fp1);
}

void World138C30(int p0, f32 fp0) {
    SBC_AF380(SBC_11AA24(), fp0);
    SBC_138B84(p0);
}

void World138EEC(f32 fp0, f32 fp1) {
    SBC_AF380(SBC_11AA24(), fp1);
    SBC_138E84(fp0);
}

void World138FB4(f32 fp0, f32 fp1, f32 fp2, f32 fp3) {
    SBC_AF380(SBC_11AA24(), fp3);
    SBC_138F34(fp0, fp1, fp2);
}

void World139068(f32 fp0) {
    SBC_AF380(SBC_11AA24(), fp0);
    SBC_13900C();
}

int World139AE0(int p0) {
    return SBC_AA438(SBC_11AA24(), (u8)(p0 != 0));
}

int World139B44(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    return (u8)(SBC_1EB00(t0, (int)((u8*)t1 + 0x28)));
}

int World139E98(int p0) {
    return SBC_B22B8(SBC_11AA24(), (u8)(p0 != 0));
}

void World139ED4() {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(486)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(486)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_A3668();
    }
#endif
}

int World13A0A8() {
    return SBC_AFCFC(SBC_11AA24(), 1);
}

int World13A0D0() {
    return SBC_AFCFC(SBC_11AA24(), 0);
}

int World13A0F8() {
    return SBC_AFD9C(SBC_11AA24());
}

int World13A194(int p0) {
    return SBC_AFE04(SBC_11AA24(), (u8)(p0 != 0));
}

int World13A1D0(int p0) {
    return SBC_AFEA4(SBC_11AA24(), (u8)(p0 != 0));
}

int World13A20C(int p0) {
    return SBC_AFF44(SBC_11AA24(), (u8)(p0 != 0));
}

int World13A248(int p0) {
    return SBC_AFFE4(SBC_11AA24(), (u8)(p0 != 0));
}

int World13A284(int p0) {
    return SBC_B0084(SBC_11AA24(), (u8)(p0 != 0), 0);
}

int World13A2EC(int p0, f32 fp0) {
    int t0 = SBC_11AA24();
    return SBC_AEF70(t0, (int)((u8*)t0 + 0x28), (s16)p0, 0, fp0);
}

void World13A5C4() {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(495)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(495)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_A3668();
    }
#endif
}

void World13A624(int p0, f32 fp0, f32 fp1, f32 fp2) {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(496)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v14(p0);
        ((VT0*)SBD_4ACB8)->v18(fp0);
        ((VT0*)SBD_4ACB8)->v18(fp1);
        ((VT0*)SBD_4ACB8)->v18(fp2);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(496)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018B2C(SBD_4ACB8, fp0);
        SBC_80018B2C(SBD_4ACB8, fp1);
        SBC_80018B2C(SBD_4ACB8, fp2);
        SBC_A3668();
    }
#endif
}

int World13A7E4(f32 fp0, f32 fp1, f32 fp2) {
    return SBC_AF12C(SBC_11AA24(), -1, 0, 0, fp0, fp1, fp2);
}

void World13AAD4(f32 fp0) {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(490)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v18(fp0);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(490)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018B2C(SBD_4ACB8, fp0);
        SBC_A3668();
    }
#endif
}

void World13AB54(int p0, f32 fp0, f32 fp1) {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(491)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v18(fp0);
        ((VT0*)SBD_4ACB8)->v18(fp1);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(491)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018B2C(SBD_4ACB8, fp0);
        SBC_80018B2C(SBD_4ACB8, fp1);
        SBC_A3668();
    }
#endif
}

void World13AC14(int p0, int p1, int p2) {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(499)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->vC((u8)p1);
        ((VT0*)SBD_4ACB8)->v24((s16)p2);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(499)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018A7C(SBD_4ACB8, (u8)p1);
        SBC_80018A94(SBD_4ACB8, (s16)p2);
        SBC_A3668();
    }
#endif
}

int World13ADE4() {
    return SBC_A90B0(SBC_11AA24(), 1, 0);
}

int World13AE10() {
    return SBC_A94FC(SBC_11AA24(), 0);
}

bool World13AEF0(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    bool r = (u8)(SBC_20714(t0, t1)) != 0; return r;
}

int World13AF48() {
    return (int)((u8*)SBC_206C0(SBC_11AA24()) + 0x60);
}

int World13AF70() {
    return (s8)SBC_A9784(SBC_11AA24());
}

int World13AFFC(int p0, int p1) {
    return SBC_A9DA0(SBC_11AA24(), (u16)p0, (u8)(p1 != 0));
}

int World13B120(int p0) {
    return SBC_B0FEC(SBC_11AA24(), p0);
}

int World13B154(int p0) {
    return SBC_B1028(SBC_11AA24(), p0);
}

int World13B1E8(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    SBC_13689C(t0);
    return SBC_AA698(t0, t1);
}

int World13B248() {
    return SBC_AA9CC(SBC_11AA24());
}

int World13B26C(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    return SBC_AA710(t0, *(u16*)((u8*)t1 + 0x0));
}

int World13B5D8(int p0) {
    return SBC_AAD98(SBC_11AA24(), p0);
}

bool World13B60C(int p0) {
    int t0 = SBC_11AA24();
    int t2 = SBC_11EA74(SBC_11EAB0(p0));
    bool r = (u8)(SBC_AAE54(t0, t2)) != 0; return r;
}

int World13B668() {
    return SBC_AAF98(SBC_11AA24());
}

bool World13B68C(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    bool r = (u8)((VT54*)t0)->v64(t1) != 0; return r;
}

bool World13BBF4(int p0, int p1) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p1);
    bool r = (u8)(SBC_F3B0C(t0, t1, p0)) != 0; return r;
}

bool World13BC5C(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    bool r = (u8)(SBC_F4BEC(t0, t1)) != 0; return r;
}

bool World13BCE4() {
    return (u8)SBC_2088C(SBC_11AA24()) != 0;
}

int World13C010() {
    return SBC_14A7E4(&SBD_AC0C4, ((VT54*)SBC_11AA24())->v10());
}

int World13C050(int p0) {
    return SBC_13B8C0(p0);
}

#include "shared/WorldApi13689C.hand.inc"

#include "shared/WorldApi13689C.m2c.inc"
#include "shared/WorldApi13689C.hand2.inc"

// Script builtins on the current account player (alone Host13C3CC, server
// Host13C3CC): its partner, binders, escapes, techniques and messages to
// the client. Callees without a shared name are reached through
// game/ScriptBuiltinCallees.h by their alone address. Function names are
// placeholders (their alone address).
#include "types.h"
#include "game/ScriptBuiltinCallees.h"
#include "game/HostMsg.h"

#define HANG() while (true) {}

struct ScriptValue {
    ScriptValue() {}

    int mRaw;

    static ScriptValue Make(int raw);
};
struct ScriptObject;
class SPlayer {
public:
    void CollectTroubled(ScriptObject* list);
};
struct SBag;
ScriptObject* CheckScriptZero(ScriptValue* v);
void SetScriptSlot(ScriptObject* obj, int index, ScriptValue value);
void SetScriptElement(ScriptObject* obj, int index, ScriptValue value);
u32 BagHasRoom(SBag* bag);

// The fields of the account player these builtins read.
struct HostPlayer {
    /* 0x000 */ u16 mId;
    /* 0x002 */ u8 unk2[2];
    /* 0x004 */ u16 mType;
    /* 0x006 */ u8 unk6[0x1A - 0x6];
    /* 0x01A */ s16 mPower;
    /* 0x01C */ u8 unk1C[0x54 - 0x1C];
    /* 0x054 */ void* mVtable;
    /* 0x058 */ u8 unk58[0x110 - 0x58];
    /* 0x110 */ int mZone;
    /* 0x114 */ u8 unk114[0x490 - 0x114];
    /* 0x490 */ u8 mTechniques[0x500 - 0x490];
    /* 0x500 */ HostPlayer* mPartner;
};

struct TechniqueInfoRow {
    u8 unk0[4];
    f32 mRate;
    u8 unk8[0x14 - 8];
};
extern "C++" const TechniqueInfoRow gTechniqueInfo[];

// The bag of an account player (virtual slot 0x100).
struct BagOwner {
    u8 unk0[0x54];
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84();
    virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94();
    virtual void v98(); virtual void v9C(); virtual void vA0(); virtual void vA4();
    virtual void vA8(); virtual void vAC(); virtual void vB0(); virtual void vB4();
    virtual void vB8(); virtual void vBC(); virtual void vC0(); virtual void vC4();
    virtual void vC8(); virtual void vCC(); virtual void vD0(); virtual void vD4();
    virtual void vD8(); virtual void vDC(); virtual void vE0(); virtual void vE4();
    virtual void vE8(); virtual void vEC(); virtual void vF0(); virtual void vF4();
    virtual void vF8(); virtual void vFC();
    virtual SBag* GetBag();
};

static inline HostPlayer* Me() {
    return (HostPlayer*)SBC_BD92C(SBC_11AA24());
}

static inline HostPlayer* Lookup(int id) {
    return (HostPlayer*)SBC_BD92C(SBC_11EA74(id));
}

u8 Host13C3CC() {
    return Me()->mPartner != 0;
}

u8 Host13C400(int id) {
    HostPlayer* me = Me();
    HostPlayer* other = Lookup(id);
    return me->mPartner == other;
}

void* Host13C458() {
    HostPlayer* partner = Me()->mPartner;
    return partner ? (u8*)partner + 0x60 : 0;
}

int Host13C494(int id) {
    HostPlayer* me = Me();
    HostPlayer* other = Lookup(id);
    return (u8)SBC_BA0AC((int)me, (int)other) ? 1 : 0;
}

void Host13C4F4(ScriptValue* list) {
    ScriptObject* obj = CheckScriptZero(list);
    ((SPlayer*)Me())->CollectTroubled(obj);
}

void Host13C530(int flag) {
    HostPlayer* me = Me();
    SBC_A341C(me->mZone);
    u16 id = me->mId;
    if (BeginHostMsg(0x20C)) {
        HostWriteU16(id);
        HostWriteU8(flag);
        EndHostMsg();
    }
}

void Host13C5B4(int x, int z, u32 key, int a, int b, int c, int d, int e, f32 angle) {
    HostPlayer* me = (HostPlayer*)SBC_11AA24();
    if (x < 0) HANG();
    if (z < 0) HANG();
    SBC_A341C(me->mZone);
    u16 id = me->mId;
    if (BeginHostMsg(0x20D)) {
        HostWriteU16(id);
        HostWriteU32(key);
        HostWriteS16(x);
        HostWriteS16(z);
        HostWriteFloat(angle);
        HostWriteU8(b);
        HostWriteU8(c);
        HostWriteU8(d);
        HostWriteU8(a);
        HostWriteS8(e);
        HostWriteS8(0);
        EndHostMsg();
    }
}

void Host13C728(int kind) {
    HostPlayer* me = Me();
    SBC_A31D0((int)me);
    u16 id = me->mId;
    if (BeginHostMsg(0x267)) {
        HostWriteU16(id);
        HostWriteS8(kind);
        EndHostMsg();
    }
}

static inline void SetSlotRaw(ScriptObject* obj, int i, int raw) {
    SetScriptSlot(obj, i, ScriptValue::Make(raw));
}

void Host13C7A8(int list) {
    HostPlayer* me = Me();
    ScriptObject* obj = (ScriptObject*)SBC_149DB0(list);
    SetSlotRaw(obj, 0, 1);
    u8 ids[0x30];
    int n = SBC_22884(me->mTechniques, ids);
    if (n > 0x28) HANG();
    for (int i = 0; i < n; i++) {
        ScriptValue v = ScriptValue::Make((ids[i] << 2) | 1);
        SetScriptElement(obj, i, v);
    }
}

u16 Host13C880(int slot) {
    void* item = SBC_AAD48((void*)Me(), slot);
    if (item) {
        return *(u16*)((u8*)item + 2);
    }
    return 0;
}

int Host13C8CC() {
    HostPlayer* me = Me();
    BagOwner* acc = me->mType == 0x8011 ? (BagOwner*)me : 0;
    if (acc && BagHasRoom(acc->GetBag())) {
        return 1;
    }
    return 0;
}

static inline s16 Cost(HostPlayer* me, int tech) {
    return SBC_C21C((int)me, tech);
}

int Host13C934(int tech) {
    HostPlayer* me = Me();
    if (me->mPartner && me->mPower >= Cost(me, tech)) {
        if (tech < 1 || tech >= 0xFB) HANG();
        f32 rate = gTechniqueInfo[tech].mRate;
        if (0.0f == rate) {
            return 1;
        }
        if (Cost(me, tech) == 0) {
            return 1;
        }
        int mine = me->mPower * 100 / (s16)SBC_1E2B4((int)me);
        HostPlayer* partner = me->mPartner;
        int theirs = partner->mPower * 100 / (s16)SBC_1E2B4((int)partner);
        if (theirs < mine / rate) {
            return 1;
        }
    }
    return 0;
}

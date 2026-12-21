// SAbioBox (server and alone; type 0x8081): a box players ask to open, the
// base of SAbioBoxStable/SAbioBoxUnstable. Its kind decides who may open
// it (once each, by force, or not at all: it runs away), and once open the
// script's answer (WorldStateQuery13C) gives the opener an item, score, a
// spawned creature, healing, a condition or an elemental hit, each told to
// the clients and passed on to the subclass. MonsterItem picks a monster's
// drop by weight. Placeholder names.
// NONMATCHING: what is left.
// - Configure/TryOpen: the original switches on the kind with no extsb.
//   mKind is a u8 (TryOpen reads it with a plain lbz) and the kind
//   parameter an int (Configure compares r4 as passed in; Setup,
//   SAbioBoxStable's constructor and MakeBoxStable pass it on unextended):
//   header changes, not made here.
// - V90: m162 goes to HostWriteS8 unextended (an s8 field with an s8 local
//   would do that; a header change). The server copy loads kind and id
//   right after m44 (id in its own register), alone loads id last (in
//   this's register): written in alone's order (the server's order gives
//   alone 96.5, server 98.1).
// - TryOpen: the 0x188 block written as an inline gets the original's
//   stack slots (facing below AngleTo's angle) but swaps the FPRs of away
//   and step (alone 99.17, server 98.37); with id read first in it, server
//   99.30, alone 97.27.
// - MonsterItem: the second loop's At recomputes (u8)i where ours reuses
//   the loop test's, and the roll sits in r6 (r3). At(u8), At(u16), a
//   reference to the choice, one i for both loops, a while loop or the roll
//   declared first: no better.
// - alone AbioBoxGiveItem/AddScore/Spawn: who and id in swapped saved
//   registers. Declaring id before who makes each alone copy exact but
//   drops its server copy (99.80, 99.67, 99.68), which is exact this way.
// - WorldStateQuery13C: the jump target lands in r7 (the original r0); the
//   default inside the switch or other case orders: no better.
#ifdef MODULE_ALONE
#define lbl_4_rodata_17A58 lbl_2_rodata_50650 // link-all: the alone name (tools/linkall/map_nowhere.py)
#endif
#include "types.h"
#include "game/SCreature.h"
#include "game/StateS.h"
#include "game/HostMsg.h"
#include "game/Phenomenon.h"
#include "game/ManualMsgSender.h"
#include "game/Random.h"
#include "game/STechnique.h"
#include "game/main/mpsStream.h"

#ifdef MODULE_ALONE
#define fn_4_118C fn_2_173C
#endif

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance); // moves a point along an angle
void ResetBoxStates();        // clears the stable boxes' opened table (SAbioBoxStable.cpp)
u8 fn_4_118C(int item);   // the item can drop (Item.cpp, placeholder)
}
f32 NormalizeAngle(f32 angle);
void AngleBetween(f32* angle, CCreature* from, CCreature* to);
u8 BagDuplicate(SBag* bag, int id);
int MonsterStat28(int monster);
extern u8 gItemFlags[]; // per item from 0x77 (SItemManager.cpp)
// The host's message sender (as STechnique.cpp declares it).
class SManualMsgSender : public ManualMsgSender {
public:
    virtual u8 BeginMsg(u16 id);
    virtual void EndMsg();
    virtual void WriteU16(u16 value);
    virtual void WriteU32(u32 value);
    virtual void WriteData(void* data, u32 size);
};
extern SManualMsgSender gSManualMsgSender;

// The facing, copied as a word.
struct Facing {
    f32 v;
};

static f32 sRunAngles[5] = {0.0f, 0.39269909f, -0.39269909f, 0.78539819f, -0.78539819f};

static const u16 sStunnedFlag[1] = {0x4000};

SAbioBox::SAbioBox(int a) : SAbio(a, 0x8081) {
    Init();
}

// Tells the clients about it (its state, and whether it is stunned). The
// locals are declared first, in the order that gives the original's
// registers.
void SAbioBox::V90(int noWarp) {
    u16 kind;
    u32 lookWord;
    u8 m44;
    s8 d;
    u8 c;
    u16 m3E;
    u16 state;
    f32 a;
    f32 b;
    f32 x;
    f32 y;
    u16 id;
    state = (mState & 0xF) | 0x8000;
    if (mParams.mSlots[3] == 5) {
        const u16* flag = sStunnedFlag;
        state |= *flag;
    }
    u32 look = 0;
    memcpy(&look, &unk21, 3);
    m44 = this->m44;
    Facing facing = *(const Facing*)&mFacing;
    m3E = this->m3EU;
    b = m5C;
    a = m58;
    c = m162;
    d = m161;
    lookWord = look;
    kind = unk2;
    x = mPos.x;
    y = mPos.y;
    id = mId;
    if (BeginHostMsg(0x182)) {
        HostWriteU16(id);
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(facing.v);
        HostWriteU16(kind);
        HostWriteU32(lookWord);
        HostWriteU8(m44);
        HostWriteS8(d);
        HostWriteS8(c);
        HostWriteFloat(a);
        HostWriteFloat(b);
        HostWriteU8(noWarp);
        HostWriteU16(m3E);
        HostWriteU16(state);
        EndHostMsg();
    }
}

// A new game: no stable box is open.
extern "C" void AbioBoxNewGame() {
    ResetBoxStates();
}

void SAbioBox::Init() {
    mActionStates.Change(0);
    mState = 0;
    m44 = 2;
    m30 = 1.0f;
}

void SAbioBox::Setup(int kind, u16 count) {
    Configure(kind, count, count);
}

void SAbioBox::Configure(int kind, u16 lo, u16 hi) {
    mKind = kind;
    switch (kind) {
    case 1:
        mParams.Add05(0x7FFF);
        break;
    case 2:
        if ((u8)lo > 4 || (u8)hi > 4) {
            HANG();
        }
        if (lo > hi) {
            HANG();
        }
        mLeft = RandomRangeU8(&lbl_801ACAA4, lo, hi);
        for (int i = 0; i < 4; i++) {
            mOpeners[i] = 0xFFFF;
        }
        break;
    case 3:
        if (lo > hi) {
            HANG();
        }
        *(u8*)mOpeners = RandomRangeU16(&lbl_801ACAA4, lo, hi);
        break;
    case 4:
    case 0:
        break;
    default:
        HANG();
    }
}

// Asked to open: shut boxes say so (0x271), the others open if TryOpen lets them.
void SAbioBox::OnAsk(SCreature* asker) {
    if (!mState) {
        HostSendEscaped((SPlayer*)asker);
        u16 id = mId;
        if (BeginHostMsg(0x271)) {
            HostWriteU16(id);
            EndHostMsg();
        }
    } else if (TryOpen(asker)) {
        OnOpen(asker);
    }
}

// The angle from one creature to another (as MoveAlgorithmRunAway.cpp has it).
static inline f32 AngleTo(SCreature* from, SCreature* to) {
    f32 a;
    AngleBetween(&a, from->Base(), to->Base());
    return a;
}

// Whether it may open for the asker (kind 2: a new opener while any are
// left; kind 3: enough force; kind 4: it runs away instead).
u8 SAbioBox::TryOpen(SCreature* asker) {
    int i;
    mZone->Touch();
    switch (mKind) {
    case 2: {
        if (!HasOpened(asker) && mLeft) {
            mLeft--;
            for (i = 0; i < 4; i++) {
                if (mOpeners[i] == 0xFFFF) {
                    mOpeners[i] = asker->mId;
                    break;
                }
            }
        }
        u8 left = mLeft;
        if (left) {
            u16 who = asker->mId;
            u16 id = mId;
            if (BeginHostMsg(0x276)) {
                HostWriteU16(id);
                HostWriteU16(who);
                HostWriteU8(0);
                HostWriteU8(left);
                EndHostMsg();
            }
            return 0;
        }
        break;
    }
    case 3:
        if ((u8)asker->Base()->GetForce() < *(u8*)mOpeners) {
            u16 who = asker->mId;
            u16 id = mId;
            if (BeginHostMsg(0x276)) {
                HostWriteU16(id);
                HostWriteU16(who);
                HostWriteU8(1);
                HostWriteU8(0);
                EndHostMsg();
            }
            return 0;
        }
        break;
    case 4: {
        f32 away = AngleTo(asker, this);
        int frames = mZone->mFrames;
        f32 step = Base()->WalkSpeed(0) * (f32)frames;
        for (i = 0; i < 5; i++) {
            Angle dir;
            dir.value = NormalizeAngle(away + NormalizeAngle(sRunAngles[i]));
            Vec2 to;
            to.x = mPos.x;
            to.y = mPos.y;
            StepAlongAnglePtr(&to, &dir.value, step);
            if (FindEscapePos(&dir, &to)) {
                mPos.x = to.x;
                mPos.y = to.y;
                if (!(mFlags23 & 0x10)) {
                    mFacing = dir.value;
                }
                mActionPending = 0;
                Facing facing = *(const Facing*)&mFacing;
                f32 y;
                f32 x = mPos.x;
                y = mPos.y;
                u16 id = mId;
                if (BeginHostMsg(0x188)) {
                    HostWriteU16(id);
                    HostWriteU8(0);
                    HostWriteFloat(x);
                    HostWriteFloat(y);
                    HostWriteFloat(facing.v);
                    EndHostMsg();
                }
                return 0;
            }
        }
        break;
    }
    }
    return 1;
}

u8 SAbioBox::HasOpened(SCreature* asker) {
    for (int i = 0; i < 4; i++) {
        if (mOpeners[i] == asker->mId) {
            return 1;
        }
    }
    return 0;
}

// The script's answer to an opening (kinds 0-11).
u8 WorldStateQuery13C(void* obj, void* by, int kind, u16 a, s16 b);
extern "C" {
bool AbioBoxGiveItem(SAbioBox* box, SCreature* by, int item);
u8 AbioBoxSpawn(SAbioBox* box, SCreature* by);
void AbioBoxAddScore(SAbioBox* box, SAccountPlayer* by, u16 score);
u8 AbioBoxHealHp(SAbioBox* box, SCreature* by, u16 amount);
u8 AbioBoxHealPower(SAbioBox* box, SCreature* by, u16 amount);
u8 AbioBoxGiveCondition(SAbioBox* box, SCreature* by, int condition, int code);
u8 AbioBoxApplyPhenomenon(SAbioBox* box, SCreature* by, Phenomenon* p, int code);
u8 AbioBoxElementHit(SAbioBox* box, SCreature* by, int kind, u16 amount, s16 power);
}

#pragma push
#pragma optimization_level 1
u8 WorldStateQuery13C(void* obj, void* by, int kind, u16 a, s16 b) {
    SAbioBox* box = (SAbioBox*)obj;
    SCreature* c = (SCreature*)by;
    if (kind >= 7 && kind <= 11) {
        return AbioBoxElementHit(box, c, kind, a, b);
    }
    switch (kind) {
    case 0:
        return ((u8 (*)(SAbioBox*, SCreature*, int))AbioBoxGiveItem)(box, c, a); // (read as a u8 here)
    case 2:
        return AbioBoxSpawn(box, c);
    case 1:
        AbioBoxAddScore(box, (SAccountPlayer*)c, a);
        return 1;
    case 3:
        return AbioBoxHealHp(box, c, a);
    case 4:
        return AbioBoxHealPower(box, c, a);
    case 5:
        return AbioBoxGiveCondition(box, c, 0xB, kind);
    case 6:
        return AbioBoxGiveCondition(box, c, 0x1D, kind);
    }
    HANG(); // an unknown kind
}
#pragma pop

// Gives the opener an item: 0 given, 1 bag full, 2 not allowed, 4 none (0x272).
extern "C" bool AbioBoxGiveItem(SAbioBox* box, SCreature* by, int item) {
    int result = 4;
    if (item == 0) {
        result = 0;
    } else {
        SBag* bag = by->GetBag();
        if (bag->mFree == bag->mCount) {
            result = 1;
        } else {
            u8 banned = 0;
            if (item >= 0x77 && item <= 0x171 && !(gItemFlags[item - 0x77] & 1)) {
                banned = 1;
            }
            if (banned) {
                result = 2;
            } else if (BagDuplicate(bag, item)) {
                result = 0;
            }
        }
    }
    box->mZone->Touch();
    u16 who = by->mId;
    u16 id = box->mId;
    if (BeginHostMsg(0x272)) {
        HostWriteU16(id);
        HostWriteU16(who);
        HostWriteU16(item);
        HostWriteU8(result);
        EndHostMsg();
    }
    box->OnItem(by, item, result);
    return result == 0;
}

// The player's bag (SPlayer's override; the original defines it here).
SBag* SPlayer::GetBag() {
    return (SBag*)m4C8;
}

// Spawns a creature near it for the opener (0x273).
extern "C" u8 AbioBoxSpawn(SAbioBox* box, SCreature* by) {
    u16 who;
    u16 id;
    SCreature* spawned = by->mZone->SpawnRandom(&box->mPos, 9);
    box->mZone->Touch();
    who = by->mId;
    id = box->mId;
    if (BeginHostMsg(0x273)) {
        HostWriteU16(id);
        HostWriteU16(who);
        HostWriteS8(spawned != 0);
        EndHostMsg();
    }
    box->OnSpawn(by, spawned);
    return 1;
}

// Adds to the opener's score (0x274).
extern "C" void AbioBoxAddScore(SAbioBox* box, SAccountPlayer* by, u16 score) {
    by->SetScore(by->m5C0 + score, by->m5C4);
    box->mZone->Touch();
    u16 who = by->mId;
    u16 id = box->mId;
    if (BeginHostMsg(0x274)) {
        HostWriteU16(id);
        HostWriteU16(who);
        HostWriteU16(score);
        EndHostMsg();
    }
    box->OnScore(by, score);
}

extern "C" u8 AbioBoxHealHp(SAbioBox* box, SCreature* by, u16 amount) {
    Phenomenon* p = new PhenomenonHealHp(amount, VariantB(0xC1, by->unk2));
    u8 done = AbioBoxApplyPhenomenon(box, by, p, 3);
    if (p) {
        delete p;
    }
    return done;
}

extern "C" u8 AbioBoxHealPower(SAbioBox* box, SCreature* by, u16 amount) {
    Phenomenon* p = new PhenomenonHealPow(amount);
    u8 done = AbioBoxApplyPhenomenon(box, by, p, 4);
    if (p) {
        delete p;
    }
    return done;
}

extern "C" u8 AbioBoxGiveCondition(SAbioBox* box, SCreature* by, int condition, int code) {
    Phenomenon* p = new PhenomenonCondition(condition, 3);
    u8 done = AbioBoxApplyPhenomenon(box, by, p, code);
    if (p) {
        delete p;
    }
    return done;
}

// Applies a phenomenon to the opener and sends the result (0x275).
extern "C" u8 AbioBoxApplyPhenomenon(SAbioBox* box, SCreature* by, Phenomenon* p, int code) {
    u8 done = 0;
    TechniqueMsg msg;
    if (p) {
        PhenomenonResult result;
        result.mFlags = 0;
        result.mDamageResult = 0;
        done = 1;
        by->Receive(p, &result, box);
        msg.Add(&result);
    }
    box->mZone->Touch();
    mpsStream* out = (mpsStream*)gSManualMsgSender.Begin(0x275);
    out->WriteS16(box->mId);
    out->WriteU8(code);
    out->WriteU32(msg.mWriter.Size());
    out->WriteData(msg.mWriter.Begin(), msg.mWriter.Size());
    gSManualMsgSender.Send();
    box->OnPhenomenon(by, code, done);
    return done;
}

// An elemental hit on the opener (kinds 7-11: normal, fire, wind, cold, lightning).
extern "C" u8 AbioBoxElementHit(SAbioBox* box, SCreature* by, int kind, u16 amount, s16 power) {
    Phenomenon* p;
    switch (kind) {
    case 7:
        p = new PhenomenonDamageNormal(3, amount, 0x1E);
        break;
    case 8:
        p = new PhenomenonFire(3, amount, 0x1E);
        break;
    case 9:
        p = new PhenomenonWind(3, amount, 0x1E, 1, power, AttackInfo(0x96, 1, 0xF0, 1, 0x14A, 1));
        break;
    case 10:
        p = new PhenomenonCold(3, amount, 0x1E, power, AttackInfo(0x96, 1, 0xF0, 1, 0x14A, 1));
        break;
    case 11:
        p = new PhenomenonLightning(3, amount, 0x1E, power, AttackInfo(0x96, 1, 0xF0, 1, 0x14A, 1));
        break;
    default:
        HANG();
    }
    u8 done = AbioBoxApplyPhenomenon(box, by, p, kind);
    if (p) {
        delete p;
    }
    return done;
}

// A monster's drop: one of its items that can drop, by weight.
struct DropChoice {
    u16 mItem;
    u8 mUpTo;
    u8 unk3;
};

struct MonsterDrops {
    /* 0x0 */ u8 unk0[3];
    /* 0x3 */ u8 mCount;
    /* 0x4 */ u8 unk4[6];
    /* 0xA */ struct {
        s16 mWeight;
        u8 mSkip;
        u8 unk3;
        u16 mItem;
        u8 unk6[2];
    } mDrops[8];
};
// The drops that can fall, with their running weights.
struct DropList {
    void Add(const DropChoice& c) {
        DropChoice* d = &mChoices[mCount++];
        d->mItem = c.mItem;
        d->mUpTo = c.mUpTo;
        if (mCount > 8) {
            HANG();
        }
    }

    DropChoice& At(int i) {
        if (i >= mCount) {
            HANG();
        }
        return mChoices[i];
    }

    int mCount;
    DropChoice mChoices[8];
};
extern const u8 lbl_4_rodata_17A58[]; // the monster table (0x4A bytes each)

u16 MonsterItem(int monster) {
    const MonsterDrops* m = (const MonsterDrops*)(lbl_4_rodata_17A58 + (s16)MonsterStat28(monster) * 0x4A);
    DropList list;
    list.mCount = 0;
    u8 prev = 0;
    u8 total = 0;
    for (u8 i = 0; i < m->mCount; i++) {
        if (m->mDrops[i].mSkip) {
            break;
        }
        int item = m->mDrops[i].mItem;
        if (fn_4_118C(item)) {
            DropChoice c = {0};
            c.mItem = item;
            c.mUpTo = total + m->mDrops[i].mWeight - prev;
            list.Add(c);
            total = c.mUpTo;
        }
        prev = (u8)m->mDrops[i].mWeight;
    }
    if (list.mCount == 0) {
        return 0;
    }
    int roll = RandomRangeU8(&lbl_801ACAA4, 0, total - 1);
    for (u8 i = 0; i < list.mCount; i++) {
        if (roll < list.At(i).mUpTo) {
            return list.At(i).mItem;
        }
    }
    HANG(); // (as the original: the roll is always below the last running weight)
}

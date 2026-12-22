// SThoughtBeing (server and alone; type 0x8100): a creature that only runs
// its states and script: it is announced like any creature (message
// 0x181), and a player touching it (message 0x162) starts its onTouch.
// Placeholder names.
// NONMATCHING (link only): every function is exact, but our object emits weak
// SCreature virtuals that the original's lacks, and its .data is larger; both
// RELs fail their SHA-1 with the unit flipped (as SCitizen).
#include "types.h"
#include "game/Angle.h"
#include "game/SCreature.h"
#include "game/StateS.h"
#include "game/HostMsg.h"

extern "C" void* memcpy(void* dst, const void* src, u32 n);

struct ScriptValue {
    ScriptValue() {}
    int mRaw;
    static ScriptValue Make(int raw);
};
int ScriptRawOf(void* p);

SThoughtBeing::SThoughtBeing(int a) : SCreature(0x8100, a) {
    mActionStates.Change(0);
}

SThoughtBeing::~SThoughtBeing() {
    mActionStates.Change(0);
}

// What the message sender is given, as in SCreature.cpp: by-value getters give
// both modules' load order from one source. KindOf returns a reference, as in
// SSubPlayer.cpp. Placeholder names.
static inline Vec2 PosOf(const SCreature* c) { return c->mPos; }
static inline Angle FacingOf(const SCreature* c) { return *(const Angle*)&c->mFacing; }
static inline const u16& KindOf(const SCreature* c) { return c->unk2; }

// Message 0x181: a thought being appears.
static inline void SendThoughtBeing(u16 id, const Vec2& pos, const Angle& facing, u16 kind, u32 look, u8 m44, s8 m161,
                                    s8 m162, f32 m58, f32 m5C, u8 noWarp) {
    if (BeginHostMsg(0x181)) {
        HostWriteU16(id);
        HostWriteFloat(pos.x);
        HostWriteFloat(pos.y);
        HostWriteFloat(facing.value);
        HostWriteU16(kind);
        HostWriteU32(look);
        HostWriteU8(m44);
        HostWriteS8(m161);
        HostWriteS8(m162);
        HostWriteFloat(m58);
        HostWriteFloat(m5C);
        HostWriteU8(noWarp);
        EndHostMsg();
    }
}

// Tells the clients about it. m162 is read as an s8: the original sends the
// lbz with no extsb.
void SThoughtBeing::V90(int noWarp) {
    u32 look = 0;
    memcpy(&look, &unk21, 3);
    SendThoughtBeing(Base()->GetId(), PosOf(this), FacingOf(this), KindOf(this), look, m44, m161, *(s8*)&m162, m58,
                     m5C, noWarp);
}

// A frame.
void SThoughtBeing::V94() {
    if (mActionStates.mCurrent) {
        mActionStates.mCurrent->Update(mActionStates.mOwner);
    }
    mEventLink.Update();
    TickTimers();
}

// Back to standing.
void SThoughtBeing::Escape() {
    SetAction(new (this) StateSCreatureNormal);
}

// Starts its onTouch with the toucher.
extern "C" void ThoughtBeingOnTouch(SCreature* being, void* toucher) {
    ScriptValue arg = ScriptValue::Make(ScriptRawOf((u8*)toucher + 0x60));
    being->StartOwnScript("onTouch", 1, &arg);
}

// Message 0x162: a player touched it.
extern "C" void Recv162(SCreature* player, const u16* msg) {
    SCreature* being = player->mZone->Find(msg[1]);
    if (being) {
        ThoughtBeingOnTouch(player, WorldKeyB(being));
    }
}

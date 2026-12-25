// SFellow (alone; type 0x8014): an NPC named from gCitizenNames who
// travels with the player (SPlayer::mLeader: the player it follows, 0 when
// free). It is announced with whether it is following (message 0x1FA/0x1FD),
// never dies while following, and is sent back to the home zone (map 0x12B)
// when it falls. Also the host's named helpers on the player (PlayerSetName,
// PlayerCallC4ADC) and the fellow casts (WorldAccountPlayer, FellowOf).
// Placeholder names.
#include "types.h"
#ifdef MODULE_SERVER
#include "server/SFellow.h"
#endif
#include "game/SCreature.h"
#include "game/StateS.h"
#include "game/HostMsg.h"
#include "game/common.h"

extern "C" {
char* strcpy(char* dst, const char* src);
void SyncTechniquesToLevel(void* obj, SCreature* owner, int a); // the object at SPlayer+0x490 (placeholder)
void StopFollowingLeader(SPlayer* p);                          // (SPlayer.cpp; placeholder)
SZone* FindZoneOfMap(int map);                          // the zone of a map (placeholder)
extern int gNotFirstPlay;
}
extern const char* gCitizenNames[0x26C];
f32 GetDirAngle(s8 dir);
void StartList4(SZone* zone, int obj, int kind, int d);
void CommitList();
void AddToListHere(SCreature* c, u16 v, f32 f);
void AddToListAt(SCreature* c, const f32* pos, const f32* dir);
void PutInZone(SCreature* c, SZone* zone, const f32* pos, const f32* dir);

// A citizen name (checked).
static inline const char* CitizenName(int name) {
    if (name == 0) {
        HANG();
    }
    if (name >= 0x26C) {
        HANG();
    }
    return gCitizenNames[name];
}

static inline int ZoneMap(SZone* zone) {
    return *(int*)((u8*)zone + 0xC0);
}

#ifndef MODULE_SERVER // (the server keeps only the helpers)
SFellow::SFellow(int name) : SPlayer(0x8014, name, CitizenName(name)) {
    if (gNotFirstPlay != 0) {
        HANG();
    }
    SyncTechniquesToLevel(mTechniques, this, 0);
}

SFellow::~SFellow() {
    mActionStates.Change(0);
}

// Tells the clients about it and whether it is following.
void SFellow::V90(int noWarp) {
    SPlayer::V90(noWarp);
    u16 id = mId;
    s8 following = mLeader != 0;
    if (BeginHostMsg(0x1FD)) {
        HostWriteS16(id);
        HostWriteS8(following);
        EndHostMsg();
    }
}

// Fallen: back to the home zone.
void SFellow::V98() {
    if ((mActionStates.Cur() ? mActionStates.Cur()->GetId() : 0) != 2) {
        V144(0, 1);
    }
    mAnimOverride = 0xFF;
    StopFollowingLeader(this);
    StartList4(mZone, 0x12B, 0, 0);
    f32 facing = GetDirAngle(0);
    AddToListAt(this, (const f32*)&VEC2_ZERO, &facing);
    CommitList();
}

void SFellow::V94() {
    SPlayer::V94();
}
#endif

// Renames the player and tells the clients.
void PlayerSetName(SAccountPlayer* player, const char* name) {
    SPlayer* p = (SPlayer*)player;
    strcpy(p->mName, name);
    if (p->mZone) {
        p->mZone->Touch();
        u16 id = p->mId;
        if (BeginHostMsg(0x1FA)) {
            HostWriteU16(id);
            HostWriteData(p->mName, 0xD);
            EndHostMsg();
        }
    }
}

#ifndef MODULE_SERVER // (the server keeps only the helpers)
void SFellow::UpdateMove() {
    SCreature::UpdateMove();
}

bool SFellow::V10C() const {
    if (mLeader) {
        return SPlayer::V10C();
    }
    return 0;
}

// It cannot fall while following.
void SFellow::OnHpZero() {
    if (!mLeader) {
        HANG();
    }
    SPlayer::OnHpZero();
}

void SFellow::OnDying() {
    while (true) {
    }
}

u8 SFellow::VAC(int* reason) const {
    *reason = 0;
    bool busy = 0;
    if (V74() && V78()) {
        busy = 1;
    }
    if (busy) {
        *reason = 2;
        return 0;
    }
    return 1;
}

#endif
#ifndef MODULE_SERVER
// Entering a zone with a warp list: revived if it arrives fallen through a
// revival (kind 2), and healed in the home zone.
void SFellow::V164(List10C* list) {
    SPlayer::V164(list);
    int kind = *(int*)((u8*)list + 0x18);
    if (mHp <= 0 && kind == 2) {
        OnRevive(1);
    }
    if (ZoneMap(mZone) == 0x12B) {
        SetHp(Base()->GetMaxHp());
        Base()->SetPower(Base()->GetMaxPower());
    }
}

#endif

// Puts it in a zone at a point, or just turns it there if it is already in it.
extern "C" void PlaceFellowInZone(SFellow* f, SZone* zone, const f32* dir, const f32* pos) {
    if (!f->mZone || (f->mAbsentFlags & 1)) {
        HANG();
    }
    if (f->mZone != zone) {
        PutInZone(f, zone, pos, dir);
    } else {
        f->SetHeading((const Vec2*)pos, (int)dir);
    }
}

void SFellow::ReturnHome() {
    if (!mZone) {
        HANG();
    }
    SZone* home = FindZoneOfMap(0x12B);
    f32 facing = GetDirAngle(0);
    PutInZone(this, home, (const f32*)&VEC2_ZERO, &facing);
}

// Takes the player into the home zone.
void PlayerCallC4ADC(SAccountPlayer* player, int a) {
    SCreature* p = (SCreature*)player;
    StartList4(p->mZone, 0x12B, 0, a);
    AddToListHere(p, 0, 0.5f);
    CommitList();
}

#ifndef MODULE_SERVER // (the server keeps only the helpers)
void SFellow::V174(mpsStream* stream) {
    SPlayer::V174(stream);
}

void SFellow::V178(mpsStream* stream) {
    SPlayer::V178(stream);
}
#endif

// The fellow behind a creature.
SCreature* WorldAccountPlayer(void* c) {
    if (((SCreature*)c)->mType != 0x8014) {
        HANG();
    }
    return (SCreature*)c;
}


SFellow* FellowOf(SCreature* c) {
    if (c->mType == 0x8014) {
        return (SFellow*)c;
    }
    return 0;
}

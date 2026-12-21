// A zone's state for a player who joins it (alone SerLoader_3, server
// unk_05E8AC; no RTTI, placeholder names): the camera (0x288), the cells
// (0x280), the field's switches (0x282), the colours (0x2B8, 0x2B9), the
// fog (0x2AA), the map's jump kind (0x279), the zone flags (0x2B6, 0x2B7,
// 0x2B1, 0x2B2) and the slots, then each creature's state and links
// (0x183-0x185 in chunked messages), the sounds and the script's
// _onAfterClientSoundInit. Other units call these by their address names
// (server; alone/SerLoader_3.h maps them).
// NONMATCHING: ZoneSendLinks (99.4%) differs only in registers: the
// original gives filter r31 and s and n r30/r29 in all three blocks; ours
// gives the later blocks' s and n r31/r30 and the first block's r24/r25.
// Scoped s/n per block, other declaration orders, the filter test as an
// inline and the blocks as inlines (96-97%) didn't help. ZoneSendState
// (99.4-99.6%) schedules the jump-kind table's lbzx after li r3,0x279, where
// the original has it before; an s8 table, a named kind or map local, an
// inline lookup and other index forms didn't move it. Alone's .data also
// holds weak SerLoader RTTI this source does not emit.
#include "game/MaxPlayers.h"
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/SerLoader_3.h"
#endif
#include "game/common.h"
#include "game/SCreature.h"
#include "game/Camera.h"
#include "game/BindList.h"
#include "game/HostMsg.h"
#include "game/ManualMsgSender.h"
#include "game/main/mpsStream.h"

#define HANG() while (true) {}

// A script value (as in ScriptValue1204A8.cpp).
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
};

// The host's chunked sender (SManualMsgSender.cpp).
class SManualMsgSender : public ManualMsgSender {
public:
    virtual u8 BeginMsg(u16 id);
    virtual void EndMsg();
    virtual void WriteU16(u16 value);
    virtual void WriteU32(u32 value);
    virtual void WriteData(void* data, u32 size);
};
extern SManualMsgSender gSManualMsgSender;

class WorldObject;

// The objects of an area (ObjectIters00B71C.cpp).
struct ObjectRange {
    ObjectRange(Camera* area);
    void Next();

    WorldObject** mBegin;
    WorldObject** mEnd;
    WorldObject** mCur;
};

// The objects of an area a filter lets through (FilteredRange10CD50.cpp).
class FilteredRange {
public:
    FilteredRange(void* filter, void* table);
    u8 IsDone();
    void* Get();
    void Next();

    /* 0x0 */ void* mFilter;
    /* 0x4 */ ObjectRange mRange;
};

// A walk along a list of creatures (ListIter10CC00.cpp).
struct List10C;
class ListIter10C {
public:
    ListIter10C(List10C* list);
    void Next();
    bool IsDone();

    List10C* mList;
    SCreature** mCur;
};

void HostSendEscaped(SPlayer* player);
void CollectPlayers(void* list, void* zone, WorldObject** out, int* count);
void HostAddressPlayers(SPlayer** players, int count);
u8 RangeFilterRejects(void* filter, void* obj);
SPlayer* WorldKeyB(void* creature);
extern const u32 gMapJumpKind[82];
#define SendWorldFlags fn_4_58750 // SZoneManager.cpp
extern "C" void SendWorldFlags();
// SZone's (by symbol: declared there as ReleaseScript): has the method.
extern "C" u8 ReleaseScript__5SZoneFv(SZone* zone, const char* name);

// (Other units call these by their address names.)
#define ZoneJoinNop fn_4_5E8AC
#define ZoneSendJoin fn_4_5E8B0
#define ZoneSendJoinEvent fn_4_5E8D4
#define ZoneSendHolders fn_4_5E91C
#define ZoneSendTo fn_4_5EA34
#define ZoneSendState fn_4_5EAC0
#define ZoneSendCreatures fn_4_5F220
#define ZoneSendLinks fn_4_5F33C
#define ZoneSendSound fn_4_5F74C
extern "C" {
void ZoneJoinNop();
void ZoneSendJoin(SZone* zone, SAccountPlayer* player);
void ZoneSendJoinEvent(SZone* zone, void* event);
void ZoneSendHolders(SZone* zone, List10C* list);
void ZoneSendTo(SZone* zone, SAccountPlayer* player, void* filter);
void ZoneSendState(SZone* zone);
void ZoneSendCreatures(SZone* zone, SAccountPlayer* player, void* filter);
void ZoneSendLinks(SZone* zone, SAccountPlayer* player, void* filter);
void ZoneSendSound(SZone* zone, SAccountPlayer* player, void* filter);
}

// A join event: the object joining and its filter.
struct JoinEvent {
    /* 0x00 */ WorldObject* mObject;
    /* 0x04 */ u8 unk4[0x1C];
    /* 0x20 */ void* mFilter;
};

static inline SCreature* AsCreature(WorldObject* o) {
    return (SCreature*)o;
}

static inline SPlayer* AsPlayer(SCreature* c) {
    return (c->mType & 0x10) ? (SPlayer*)c : 0;
}

void ZoneJoinNop() {}

void ZoneSendJoin(SZone* zone, SAccountPlayer* player) {
    ZoneSendTo(zone, player, NULL);
}

void ZoneSendJoinEvent(SZone* zone, void* event) {
    JoinEvent* e = (JoinEvent*)event;
    SAccountPlayer* player = AsAccountPlayer((SCreature*)e->mObject);
    if (player != NULL) {
        ZoneSendTo(zone, player, e->mFilter);
    }
}

// Tells the players in the list's area who holds the listed creatures.
void ZoneSendHolders(SZone* zone, List10C* list) {
    if (list != NULL) {
        mpsStream* s = (mpsStream*)gSManualMsgSender.Begin(0x183);
        SCreature* c;
        ListIter10C it = ListIter10C(list);
        int n = 0;
        for (; !it.IsDone(); it.Next()) {
            c = *it.mCur;
            u16 id = c->LinkId(1);
            if (id != 0xFFFF) {
                s->WriteS16(c->mId);
                s->WriteS16(id);
                n++;
            }
        }
        if (n > 0) {
            s->WriteS16(-1);
            WorldObject* players[MAX_PLAYERS];
            int count;
            CollectPlayers(list, zone, players, &count);
            HostAddressPlayers((SPlayer**)players, count);
        }
        gSManualMsgSender.Send();
    }
}

void ZoneSendTo(SZone* zone, SAccountPlayer* player, void* filter) {
    if (zone == NULL) {
        HANG();
    }
    if (player->m4EC) {
        HostSendEscaped(player);
        ZoneSendState(zone);
        ZoneSendCreatures(zone, player, filter);
        ZoneSendLinks(zone, player, filter);
        ZoneSendSound(zone, player, filter);
    }
}

static inline void SendColors(u16 id, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1, u8 b1, int time) {
    if (BeginHostMsg(id)) {
        HostWriteU8(r0);
        HostWriteU8(g0);
        HostWriteU8(b0);
        HostWriteU8(r1);
        HostWriteU8(g1);
        HostWriteU8(b1);
        HostWriteS16(time);
        EndHostMsg();
    }
}

static inline void SendFog(s16 time, u8 r, u8 g, u8 b, u8 a, u8 x) {
    if (BeginHostMsg(0x2AA)) {
        HostWriteS16(time);
        HostWriteU8(r);
        HostWriteU8(g);
        HostWriteU8(b);
        HostWriteU8(a);
        HostWriteU8(x);
        EndHostMsg();
    }
}

static inline void SendFlag(u16 id, s8 on) {
    if (BeginHostMsg(id)) {
        HostWriteS8(on);
        EndHostMsg();
    }
}

// The cell and route node messages are inlines like the ones above: the
// original allocates their values as inline temporaries (before the named
// locals), and reads the arguments right to left.
static inline void SendCell(u16 id, f32 a, f32 b) {
    if (BeginHostMsg(0x280)) {
        HostWriteU16(id);
        HostWriteFloat(a);
        HostWriteFloat(b);
        EndHostMsg();
    }
}

static inline void SendNode(u16 id, u8 used, u8 kind) {
    if (BeginHostMsg(0x282)) {
        HostWriteU16(id);
        HostWriteU8(used);
        HostWriteU8(kind);
        EndHostMsg();
    }
}

void ZoneSendState(SZone* zone) {
    CameraState* cam = &zone->mLoader.mHead.mFollow.mCur;
    if (cam->mMode == 2) {
        // (f declared first: the original colours it right after bx.)
        f32 f, bx, by, bz, ax, ay, az;
        bx = cam->mTarget.x;
        by = cam->mTarget.y;
        bz = cam->mTarget.z;
        ax = cam->mFocus.x;
        ay = cam->mFocus.y;
        az = cam->mFocus.z;
        f = cam->mFov;
        if (BeginHostMsg(0x288)) {
            HostWriteFloat(f);
            HostWriteFloat(ax);
            HostWriteFloat(ay);
            HostWriteFloat(az);
            HostWriteFloat(bx);
            HostWriteFloat(by);
            HostWriteFloat(bz);
            EndHostMsg();
        }
    }
    for (int i = 0; i < zone->m4CC; i++) {
        SendCell(zone->mCells[i].mC, zone->mCells[i].m4, zone->mCells[i].m10);
    }
    CameraField* field = ((Camera*)zone)->GetField();
    for (u32 i = 0; i < field->mRoute.mPointCount + field->mRoute.mMarkerCount + field->mRoute.mAreaCount + field->mRoute.mSpotCount; i++) {
        RouteNode* node = &field->mRoute.mNodes[(u16)i];
        SendNode(i, node->mUsed, node->mKind);
    }
    SendColors(0x2B8, zone->mColor0.r, zone->mColor0.g, zone->mColor0.b, zone->mColor1.r, zone->mColor1.g, zone->mColor1.b, 0);
    SendColors(0x2B9, zone->mColor2.r, zone->mColor2.g, zone->mColor2.b, zone->mColor3.r, zone->mColor3.g, zone->mColor3.b, 0);
    SendFog(0, zone->mColor8.r, zone->mColor8.g, zone->mColor8.b, zone->mColor8.a, zone->m53C);
    SendFlag(0x279, ((const s8*)gMapJumpKind)[zone->MapId()]);
    SendFlag(0x2B6, zone->m2D190);
    SendFlag(0x2B7, zone->m2D191);
    SendFlag(0x2B1, *(s8*)&zone->m53A);
    SendFlag(0x2B2, *(s8*)&zone->m53B);
    zone->SendSlots();
}

// Tells the creatures to resend their state (to the player, or to the
// filter's players).
void ZoneSendCreatures(SZone* zone, SAccountPlayer* player, void* filter) {
    if (filter == NULL) {
        player->SendAppear();
        SendWorldFlags();
    }
    if (filter == NULL) {
        for (ObjectRange r = ObjectRange((Camera*)zone); r.mCur < r.mEnd; r.Next()) {
            SCreature* c = AsCreature(*r.mCur);
            if (c != (SCreature*)player) {
                c->V90(0);
            }
        }
        return;
    }
    for (FilteredRange r = FilteredRange(filter, zone); !r.IsDone(); r.Next()) {
        ((SCreature*)r.Get())->V90(0);
    }
}

void ZoneSendLinks(SZone* zone, SAccountPlayer* player, void* filter) {
    mpsStream* s = (mpsStream*)gSManualMsgSender.Begin(0x183);
    int n = 0;
    for (ObjectRange r = ObjectRange((Camera*)zone); r.mCur < r.mEnd; r.Next()) {
        SCreature* c = (SCreature*)*r.mCur;
        if (filter == NULL || !(c->mType & 0x10) || !RangeFilterRejects(filter, WorldKeyB(c))) {
            u16 id = c->LinkId(1);
            if (id != 0xFFFF) {
                s->WriteS16(c->mId);
                s->WriteS16(id);
                n++;
            }
        }
    }
    if (n > 0) {
        s->WriteS16(-1);
    }
    gSManualMsgSender.Send();

    s = (mpsStream*)gSManualMsgSender.Begin(0x184);
    n = 0;
    for (ObjectRange r = ObjectRange((Camera*)zone); r.mCur < r.mEnd; r.Next()) {
        SPlayer* p = AsPlayer(AsCreature(*r.mCur));
        if (p != NULL && (filter == NULL || !RangeFilterRejects(filter, p))) {
            BindIter it(&p->mBinders);
            if (!it.IsEnd()) {
                s->WriteS16(((SCreature*)p)->mId);
                for (; !it.IsEnd(); ++it) {
                    BindEntry e = *it;
                    if (e.mKind != 2) {
                        BindEntry f = *it;
                        s->WriteS16(f.mId);
                    }
                }
                s->WriteS16(-1);
                n++;
            }
        }
    }
    if (n > 0) {
        s->WriteS16(-1);
    }
    gSManualMsgSender.Send();

    s = (mpsStream*)gSManualMsgSender.Begin(0x185);
    n = 0;
    for (ObjectRange r = ObjectRange((Camera*)zone); r.mCur < r.mEnd; r.Next()) {
        SPlayer* p = AsPlayer(AsCreature(*r.mCur));
        if (p != NULL && (filter == NULL || !RangeFilterRejects(filter, p))) {
            BindIter it(&p->mBinders);
            if (!it.IsEnd()) {
                s->WriteS16(((SCreature*)p)->mId);
                for (; !it.IsEnd(); ++it) {
                    BindEntry e = *it;
                    if (e.mKind == 2) {
                        BindEntry f = *it;
                        s->WriteS16(f.mId);
                    }
                }
                s->WriteS16(-1);
                n++;
            }
        }
    }
    if (n > 0) {
        s->WriteS16(-1);
    }
    gSManualMsgSender.Send();
}

void ZoneSendSound(SZone* zone, SAccountPlayer* player, void* filter) {
    zone->mSound.SendAll();
    if (ReleaseScript__5SZoneFv(zone, "_onAfterClientSoundInit")) {
        zone->CallMethod("_onAfterClientSoundInit", 0, 0);
    }
}

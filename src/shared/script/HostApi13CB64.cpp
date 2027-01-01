// Host-side script API on the current account player (alone HostApi13CB64, server HostApi13CB64).
// Generated from the assembly: simple call chains only; the callees are
// reached through game/ScriptBuiltinCallees.h by their alone address.
// Function names are placeholders (their alone address).
// Both modules match. Server Host13F3D4 copies the id into a second register:
// an int copy of a u16 read through a u64 cast and masked (decomp-permuter).
// Tricks that worked here: an s32 copy of the parameter that must win the
// higher register (Host13CD00, Host13DC8C, Host13EB54), declaring locals at
// the top and assigning them later (Host13F1B0), masking loaded ids with
// & 0xFFFF to renumber registers (alone Host13F30C, found by decomp-permuter).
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

// m2c drafts for this unit (tools/codegen/m2cdrive.py); only functions
// that match are kept. Placeholder names (alone address).
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#endif
#ifndef M2C_BITWISE
#define M2C_BITWISE(type, expr) ((type)(expr))
#endif
#ifndef M2C_UNK
#define M2C_UNK int
#endif
#ifndef NULL
#define NULL 0
#endif

struct M2CV_0_14__int {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual int f();
};

struct M2CV_54_100__int {
    u8 pad[0x54];
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void d74();
    virtual void d78();
    virtual void d7C();
    virtual void d80();
    virtual void d84();
    virtual void d88();
    virtual void d8C();
    virtual void d90();
    virtual void d94();
    virtual void d98();
    virtual void d9C();
    virtual void dA0();
    virtual void dA4();
    virtual void dA8();
    virtual void dAC();
    virtual void dB0();
    virtual void dB4();
    virtual void dB8();
    virtual void dBC();
    virtual void dC0();
    virtual void dC4();
    virtual void dC8();
    virtual void dCC();
    virtual void dD0();
    virtual void dD4();
    virtual void dD8();
    virtual void dDC();
    virtual void dE0();
    virtual void dE4();
    virtual void dE8();
    virtual void dEC();
    virtual void dF0();
    virtual void dF4();
    virtual void dF8();
    virtual void dFC();
    virtual int f();
};

#ifdef MODULE_SERVER

extern "C" void ServerAskDD7EC__FP7Request(int); // server only (Req147768.cpp)

#endif
#ifdef MODULE_SERVER

// the server's message stream (virtual writes)
struct Stream13F8F0 {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void WriteU32(u32 v);
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void WriteS16(s16 v);
};

#endif
#ifdef MODULE_SERVER

extern "C" int ServerAskDCE9C__FP7Request(int); // server only (Req147768.cpp)

#endif

// Hand-written part of HostApi13CB64.cpp (functions the generator can't
// do). Names are placeholders (alone address).

#include "game/MaxPlayers.h"
#define HANG() for (;;)

struct ScriptValue {
    ScriptValue() {}

    int mRaw;

    static ScriptValue Make(int raw);
};

struct ScriptObject;

struct SItem;

struct SBag;

struct CameraField;

struct Vec2;

struct Request;

ScriptObject* CheckScriptZero(ScriptValue* v);
void SetScriptSlot(ScriptObject* obj, int index, ScriptValue value);
void SetScriptElement(ScriptObject* obj, int index, ScriptValue value);
int ScriptRawOf(void* p);
int ItemSubtype(int id);
SItem* ItemAt(const struct ItemList* list, int i);
u8 PlayerIsActive(void* player, int how);
u8 RoutePoint(CameraField* field, u16 point, Vec2* pos);
u8 RouteSpot(CameraField* field, u16 point, Vec2* pos, f32* angle);
void SendChoice(Request* req, u32 a, u32 b, const char* text, u32 c, u32 d, u32 e, const char** choices);
int HostA047C(int music);
int HostA049C(int music);

class Camera {
public:
    CameraField* GetField();
};

// A host creature (SCreature).
struct HCreature {
    /* 0x000 */ u16 mId;
    /* 0x002 */ u8 unk2[2];
    /* 0x004 */ u16 mType;
};

// The account player (SAccountPlayer.cpp; vtable at +0x54).
class SAccountPlayer : public HCreature {
public:
    void Equip(SItem* item, int how);
    void Unequip(SItem* item, int how);
    void SetScore(int score, s16 rate);
    u8 SetHandsPartner(SAccountPlayer* other, int show);
    u8 CanMoveParty(int* reason);
    void WarpHere(int map, int a, int b, u16 point, f32 f);
    void SetHome(int map, u16 point, const char* name, u8 check);
    void SetName(const char* name);
};

#ifdef MODULE_SERVER

struct HStream {
    virtual void v08();
    virtual void WriteU8(u8 v);
    virtual void WriteU16(u16 v);
    virtual void WriteU32(u32 v);
    virtual void WriteFloat(f32 v);
    virtual void v1C();
    virtual void WriteS8(s8 v);
    virtual void WriteS16(s16 v);
    virtual void WriteSize(u32 v);
};

#define H_STREAM ((HStream*)SBD_4ACB8)
#define SEND_SIZE(x) H_STREAM->WriteSize(x)
#define SEND_U16(x) H_STREAM->WriteU16(x)
#define SEND_U32(x) H_STREAM->WriteU32(x)
#define SEND_F32(x) H_STREAM->WriteFloat(x)
#define ACC_REQUEST 0x6A8
#else
#define SEND_U16(x) SBC_80018A94(SBD_4ACB8, x)
#define SEND_U32(x) SBC_80018ACC(SBD_4ACB8, x)
#define SEND_SIZE(x) SBC_80018ACC(SBD_4ACB8, x)
#define SEND_F32(x) SBC_80018B2C(SBD_4ACB8, x)
#define ACC_REQUEST 0x688
#endif
#define ACC() ((SAccountPlayer*)SBC_C388C(SBC_11AA24()))
int HostBD80(void* p);

static inline SAccountPlayer* Acc() {
    return (SAccountPlayer*)SBC_C388C(SBC_11AA24());
}

static inline int KeyOf(int p) {
    return SBC_BD92C(SBC_11EA74(p));
}

static inline int MeKey() {
    return SBC_BD92C(SBC_11AA24());
}

static inline int ObjOf(int p) {
    return SBC_149DB0(p);
}

static inline int Bag() {
    return ((VT54*)Acc())->v100();
}

static inline SAccountPlayer* AsAccount(HCreature* c) {
    return c->mType == 0x8011 ? (SAccountPlayer*)c : 0;
}

// Tells the client about a hand-in-hand request (msg 0x25A..0x25C).
#ifdef MODULE_SERVER
// (written out in place on the server: its registers follow the caller's)
#define SendPair(me, other, msg) \
    { \
        SBC_A31D0((int)(me)); \
        u16 oid = (other)->mId; \
        u16 mid = (me)->mId; \
        if (SBC_A35EC(msg)) { \
            SEND_U16(mid); \
            SEND_U16(oid); \
            SBC_A3668(); \
        } \
    }
#else
static inline void SendPair(SAccountPlayer* me, SAccountPlayer* other, u16 msg) {
    SBC_A31D0((int)me);
    u16 oid = other->mId;
    u16 mid = me->mId;
    if (SBC_A35EC(msg)) {
        SEND_U16(mid);
        SEND_U16(oid);
        SBC_A3668();
    }
}
#endif

int Host13D2C0(int slot, int how);

extern "C" int gClearPoints;

// A state's ID (virtual slot 0x14).
struct HState {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual int GetId();
};

static inline void SendCantMove(SAccountPlayer* me, int* reason) {
    SBC_A31D0((int)me);
    u16 id = me->mId;
    if (SBC_A35EC(0x21D)) {
        SEND_U16(id);
        SBC_A3668();
    }
    u32 why = *reason;
    if (SBC_A35EC(0x172)) {
        SEND_SIZE(why);
        SBC_A3668();
    }
}

struct PoolView {
    u8 mFlags[4];
    u8* mCells;
    u8 mUsed[4];
    int mCellSize;
};

// The net objects of one kind (CellIters00C77C.cpp).
struct PoolIter {
    PoolIter(void* array, int start, int count, int kind);
    void Next();
    u8* Get() { return mArray->mCells + mIndex * mArray->mCellSize; }

    PoolView* mArray;
    int mKind;
    int mStart;
    int mEnd;
    int mIndex;
};

struct CellIter {
    CellIter(void* array, int start, int count);
    void Next();
    u8* Get() { return mArray->mCells + mIndex * mArray->mCellSize; }

    PoolView* mArray;
    int mStart;
    int mEnd;
    int mIndex;
};

#define gNetObjectsView (*(PoolView*)&SBD_52A68)

struct JumpPoint {
    s16 mPoint;
    s16 mEntry;
};
#define sJumpPoints ((JumpPoint*)&SBD_5EF10)

struct NameRow16 {
    const char* mName;
    u8 unk4[0xC];
};

struct NameRow12 {
    const char* mName;
    u8 unk4[8];
};

#define sFieldNames ((NameRow16*)&SBD_3AE8)
#define sZoneNames ((NameRow12*)&SBD_420C)

static char sFieldName[0x18];

static char sZoneName[0x18];

static inline void SetCount(ScriptObject* obj, int n) {
    SetScriptSlot(obj, 0, ScriptValue::Make((n << 2) | 1));
}

extern "C" s8 gPlayerNameChanged;

// Free functions defined below.
int Host13CBC8(int p0);
int Host13CC14();
int Host13CC4C();
int Host13CCB8(int p0);
int Host13CD64(int p0);
int Host13CDAC(int p0);
int Host13CE58();
int Host13CE94();
int Host13CEBC(int p0);
int Host13D348(int p0);
int Host13D384(int p0);
int Host13D3C0();
int Host13D3E8(int p0);
int Host13D464();
int Host13D48C();
int Host13D4B4(int p0);
int Host13D540();
int Host13D5F4();
int Host13D638(int p0);
void Host13D658(int p0, int p1);
void Host13D75C(int p0, int p1);
int Host13D9BC();
int Host13D9E4(int p0);
bool Host13DA3C();
int Host13DA70(int p0);
int Host13DAF8(int p0);
int Host13DB48(int p0);
int Host13DBA8(int p0, int p1, int p2);
void Host13DBFC(int p0, int p1, int p2);
int Host13DC64();
int Host13DE1C(int p0, int p1);
int Host13DE68();
int Host13DE90(int p0);
int Host13DED0(int p0);
int Host13DF1C(int p0, int p1);
int Host13DF68(int p0, int p1);
int Host13DFB4(int p0, int p1);
int Host13E000(int p0, int p1);
int Host13E164(int p0, int p1);
int Host13E1B0();
int Host13E1D8(int p0, int p1);
int Host13E23C(int p0);
int Host13E28C(int p0);
int Host13E2DC(int p0);
int Host13E318(int p0, int p1, int p2);
int Host13E37C(int p0, int p1, int p2, int p3, int p4, int p5);
int Host13E3F8(int p0, int p1, int p2, int p3);
int Host13E460(int p0, int p1, int p2, int p3, int p4, int p5, int p6);
int Host13E600();
int Host13E62C();
int Host13E6BC();
int Host13E6DC();
int Host13E7C0();
int Host13E7F0();
int Host13E81C();
int Host13E854(int p0, int p1, int p2);
int Host13E8A8(int p0, int p1, int p2);
int Host13E8FC();
int Host13E928(int p0, int p1, int p2);
int Host13E97C(int p0, int p1);
int Host13E9C8();
int Host13E9F0();
int Host13EA78(int p0);
int Host13EAB4(int p0);
int Host13EAF8(int p0);
int Host13EB34(int p0);
int Host13ECF8(int p0, int p1, int p2, int p3, int p4, f32 fp0);
int Host13EDE4(int p0, int p1, int p2, int p3, int p4);
void Host13EF70();
void Host13EFD0(int p0, int p1, f32 fp0, f32 fp1, f32 fp2);
void Host13F0C0(int p0, int p1, f32 fp0, f32 fp1, f32 fp2);
void Host13F30C(int p0, int p1, int p2);
void Host13F3D4(int p0, int p1);
void Host13F480(int p0, int p1, f32 fp0);
void Host13F538(int p0, int p1);
void Host13F5D0(int p0, int p1, f32 fp0);
void Host13F688(int p0, int p1);
void Host13F720(int p0, int p1, f32 fp0);
void Host13F7D8(int p0, int p1);
void Host13F870(f32 fp0);
void Host13F974(int p0);
int Host13CC84();
void Host13DE18();
void Host13E0FC(int arg0, int arg1, int arg2, int arg_sp0);
int Host13E4E0();
int Host13E570();
int Host13E658();
void Host13E848();
void Host13EC84(int arg0, int arg1, int arg2, int arg3, int arg4, int arg_sp0);
void Host13ED70(int arg0, int arg1, int arg2, int arg3, int arg4, int arg_sp0);
void Host13F8F0(int arg0, u32 arg1);
void Host13D67C(int arg0, u16 arg1, u32 arg2, int arg_sp0);
int Host13DAC4();
int Host13E84C();
bool Host13CB64(int arg0);
void Host13CD00(int id, int n);
void Host13CDF4(int id, int n);
void Host13CF04(int id);
void Host13CFB8(int id);
void Host13D06C(int id);
int Host13D120(int kind);
int Host13D1F8(int id, int how);
int Host13D2C0(int slot, int how);
void Host13D424(int add);
void Host13D4F0(int add);
bool Host13D568(int id, int show);
int Host13D628();
void Host13D780(int map, int point, u32 side);
bool Host13D8D8();
int Host13D910();
void Host13DC8C(int world, int map, int point, const char* name);
void Host13DD64(const char* name);
int Host13DF08(int i);
void Host13E04C(u32 a, u32 b, const char* text, u32 c, u32 d, u32 e, const char* c0, const char* c1, const char* c2, const char* c3, const char* c4, const char* c5, const char* c6, const char* c7);
const char* Host13E6FC(int music);
const char* Host13E75C(int music);
u16 Host13EA18();
void Host13EB54(ScriptValue* list, int how);
void Host13EE48(ScriptValue* list);
void Host13EF1C(const char* name);
u8 Host13EF54();
void Host13F1B0(int point, u32 a, u32 b, f32 angle);

bool Host13CB64(int arg0) {
    return (u8) ((SBC_2268((int)(((M2CV_54_100__int*)(((void*)SBC_C388C((int)(((void*)SBC_11AA24()))))))->f() + 0x4C), (int)(arg0), (int)(0)) >> 0x1FU) ^ 1) != 0;
}

int Host13CBC8(int p0) {
    return SBC_2304((int)((u8*)((VT54*)SBC_C388C(SBC_11AA24()))->v100() + 0x4C), p0);
}

int Host13CC14() {
    return *(u8*)((u8*)((VT54*)SBC_C388C(SBC_11AA24()))->v100() + 0x51);
}

int Host13CC4C() {
    return *(u8*)((u8*)((VT54*)SBC_C388C(SBC_11AA24()))->v100() + 0x50);
}

int Host13CC84() {
    int temp_r31;

    temp_r31 = SBC_13CC4C();
    return temp_r31 - SBC_13CC14();
}

int Host13CCB8(int p0) {
    return SBC_110710(((VT54*)SBC_C388C(SBC_11AA24()))->v100(), p0);
}

void Host13CD00(int id, int n) {
    s32 k = id;
    while (n-- != 0) {
        SBC_110710(Bag(), k);
    }
}

int Host13CD64(int p0) {
    return SBC_110A94(((VT54*)SBC_C388C(SBC_11AA24()))->v100(), p0);
}

int Host13CDAC(int p0) {
    return SBC_110A54(((VT54*)SBC_C388C(SBC_11AA24()))->v100(), (u16)p0);
}

void Host13CDF4(int id, int n) {
    s32 k = id;
    while (n-- != 0) {
        SBC_110A94(Bag(), k);
    }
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

void Host13CF04(int id) {
    SAccountPlayer* me = ACC();
    SAccountPlayer* other = AsAccount((HCreature*)SBC_11EA74(id));
    if (other) {
        SendPair(me, other, 0x25A);
    }
}

void Host13CFB8(int id) {
    SAccountPlayer* me = ACC();
    SAccountPlayer* other = AsAccount((HCreature*)SBC_11EA74(id));
    if (other) {
        SendPair(me, other, 0x25B);
    }
}

void Host13D06C(int id) {
    SAccountPlayer* me = ACC();
    SAccountPlayer* other = AsAccount((HCreature*)SBC_11EA74(id));
    if (other) {
        SendPair(me, other, 0x25C);
    }
}

// Whether the bag holds a tool of this kind.
int Host13D120(int kind) {
    int bag = Bag();
    int iter[5];
    int it[5];
    SBC_7781C(it, *(int*)(bag + 0x4C), *(u8*)(bag + 0x51), 0);
    iter[0] = it[0];
    iter[1] = it[1];
    iter[2] = it[2];
    iter[3] = it[3];
    iter[4] = it[4];
    for (; !SBC_77888(iter); SBC_778B4(iter)) {
        u8* item = (u8*)SBC_25A0(iter);
        if (!item) HANG();
        if ((int)item[4] == 4 && kind == ItemSubtype(*(u16*)(item + 2))) {
            return 1;
        }
    }
    return 0;
}

int Host13D1F8(int id, int how) {
    if (SBC_13CB64(id) != 0) {
        SAccountPlayer* me = ACC();
        Host13D2C0(ItemSubtype(id), 0);
        int bag = ((VT54*)me)->v100();
        SItem* item = ItemAt((struct ItemList*)(bag + 0x4C), SBC_2268(bag + 0x4C, id, 0));
        if (how) {
            me->Equip(item, 2);
        } else {
            me->Equip(item, 1);
        }
        return 1;
    }
    return 0;
}

int Host13D2C0(int slot, int how) {
    SAccountPlayer* me = Acc();
    if (!me) HANG();
    int id = 0;
    SItem* item = (SItem*)SBC_AAD48(me, slot);
    if (item) {
        id = *(u16*)((u8*)item + 2);
        if (how) {
            me->Unequip(item, 2);
        } else {
            me->Unequip(item, 1);
        }
    }
    return id;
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

void Host13D424(int add) {
    SAccountPlayer* me = Acc();
    me->SetScore(*(int*)((u8*)me + 0x5C0) + add, *(s16*)((u8*)me + 0x5C4));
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

void Host13D4F0(int add) {
    SAccountPlayer* me = Acc();
    s16 rate = *(s16*)((u8*)me + 0x5C4);
    if (rate < 50) {
        me->SetScore(*(int*)((u8*)me + 0x5C0), rate + (s16)add);
    }
}

int Host13D540() {
    return SBC_BF46C(SBC_C388C(SBC_11AA24()));
}

bool Host13D568(int id, int show) {
    SAccountPlayer* me = ACC();
    SAccountPlayer* other = AsAccount((HCreature*)SBC_11EA74(id));
    u8 ok = 0;
    if (other) {
        ok = me->SetHandsPartner(other, show ? 1 : 0);
    }
    return ok != 0;
}

int Host13D5F4() {
    return (u8)(*(int*)((u8*)SBC_C388C(SBC_11AA24()) + 0x4EC) != 0);
}

int Host13D628() {
    return gClearPoints;
}

int Host13D638(int p0) {
    return SBC_80006A3C(p0);
}

void Host13D658(int p0, int p1) {
    SBC_13D67C(p0, p1, 0);
}

void Host13D67C(int arg0, u16 arg1, u32 arg2, int arg_sp0) {
#ifdef MODULE_SERVER
    int var_r3;
    void** temp_r3_3;
    void* temp_r3;
    void* temp_r3_2;

    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg2 >= 0xFU) {
loop_3:
        goto loop_3;
    }
    temp_r3 = ((void*)SBC_C388C((int)(((void*)SBC_11AA24()))));
    temp_r3_2 = M2C_FIELD(temp_r3, void**, 0x110);
    if ((temp_r3_2 != NULL) && ((s32) M2C_FIELD(temp_r3_2, int*, 0x524) != 0)) {
loop_6:
        goto loop_6;
    }
    if ((u8) M2C_FIELD(temp_r3, u8*, 0x48) == 0) {
        temp_r3_3 = M2C_FIELD(temp_r3, void***, 0x244);
        if (temp_r3_3 != NULL) {
            var_r3 = ((M2CV_0_14__int*)(temp_r3_3))->f();
        } else {
            var_r3 = 0;
        }
        if (var_r3 == 2) {
            SBC_B1CC8((void*)(temp_r3));
            SBC_B1E6C((void*)(temp_r3));
        }
        SBC_BF5F8((void*)(temp_r3), (int)(arg0), (int)(0), (u32)(arg2), (u16)(arg1), (f32)(0.5f));
    }

#else
    int var_r3;
    void** temp_r3_3;
    void* temp_r3;
    void* temp_r3_2;

    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg2 >= 0xFU) {
loop_3:
        goto loop_3;
    }
    temp_r3 = ((void*)SBC_C388C((int)(((void*)SBC_11AA24()))));
    temp_r3_2 = M2C_FIELD(temp_r3, void**, 0x110);
    if ((temp_r3_2 != NULL) && ((s32) M2C_FIELD(temp_r3_2, int*, 0x4E4) != 0)) {
loop_6:
        goto loop_6;
    }
    if ((u8) M2C_FIELD(temp_r3, u8*, 0x48) == 0) {
        temp_r3_3 = M2C_FIELD(temp_r3, void***, 0x244);
        if (temp_r3_3 != NULL) {
            var_r3 = ((M2CV_0_14__int*)(temp_r3_3))->f();
        } else {
            var_r3 = 0;
        }
        if (var_r3 == 2) {
            SBC_B1CC8((void*)(temp_r3));
            SBC_B1E6C((void*)(temp_r3));
        }
        SBC_BF5F8((void*)(temp_r3), (int)(arg0), (int)(0), (u32)(arg2), (u16)(arg1), (f32)(0.5f));
    }

#endif
}

void Host13D75C(int p0, int p1) {
    SBC_13D780(p0, p1, 0);
}

void Host13D780(int map, int point, u32 side) {
    if (map < 0) HANG();
    if (side >= 0xF) HANG();
    SAccountPlayer* me = Acc();
    u8* zone = *(u8**)((u8*)me + 0x110);
#ifdef MODULE_SERVER
    if (zone && *(int*)(zone + 0x524)) HANG();
#else
    if (zone && *(int*)(zone + 0x4E4)) HANG();
#endif
    if (*((u8*)me + 0x48) != 0) {
        return;
    }
    int reason;
    if (!me->CanMoveParty(&reason)) {
        SendCantMove(me, &reason);
        return;
    }
    HState* state = *(HState**)((u8*)me + 0x244);
    int sid = state ? state->GetId() : 0;
    if (sid == 2) {
        SBC_B1CC8(me);
        SBC_B1E6C(me);
    }
    me->WarpHere(map, 0, side, point, 0.5f);
}

bool Host13D8D8() {
    int reason;
    return Acc()->CanMoveParty(&reason) != 0;
}

int Host13D910() {
    SAccountPlayer* me = Acc();
    int reason;
    if (!me->CanMoveParty(&reason)) {
        SendCantMove(me, &reason);
        return 0;
    }
    return 1;
}

int Host13D9BC() {
    return *(s16*)((u8*)SBC_C388C(SBC_11AA24()) + 0x620);
}

int Host13D9E4(int p0) {
    int t1 = MeKey();
    int t3 = KeyOf(p0);
    return (u8)(SBC_B96B0(t1, t3));
}

bool Host13DA3C() {
    return (u8)SBC_B97A4(SBC_BD92C(SBC_11AA24())) != 0;
}

int Host13DA70(int p0) {
    int t1 = MeKey();
    int t3 = KeyOf(p0);
    return SBC_B97BC(t1, t3);
}

int Host13DAC4() {
    return M2C_FIELD(((void*)SBC_BD92C((int)(((void*)SBC_11AA24())))), s32 *, 0x518) > 0;
}

int Host13DAF8(int p0) {
    int t1 = SBC_C388C(SBC_11AA24());
    int t2 = SBC_14A310(p0);
    return SBC_BB884(t1, t2);
}

int Host13DB48(int p0) {
    int t1 = MeKey();
    int t3 = KeyOf(p0);
    return (u8)SBC_B9D24(t1, t3) ? 1 : 0;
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

void Host13DC8C(int world, int map, int point, const char* name) {
    s32 m = map;
    for (PoolIter it = PoolIter(&gNetObjectsView, 0, MAX_PLAYERS, 0x8011); it.mIndex < it.mEnd; it.Next()) {
        SAccountPlayer* p = (SAccountPlayer*)it.Get();
        if (world == *(s16*)((u8*)p + 0x5C8)) {
            p->SetHome(m, point, name, 1);
        }
    }
}

void Host13DD64(const char* name) {
    for (PoolIter it = PoolIter(&gNetObjectsView, 0, MAX_PLAYERS, 0x8011); it.mIndex < it.mEnd; it.Next()) {
        ((SAccountPlayer*)it.Get())->SetHome(0x102, 0, name, 0);
    }
}

void Host13DE18() {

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

int Host13DF08(int i) {
    return sJumpPoints[i].mPoint;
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

void Host13E04C(u32 a, u32 b, const char* text, u32 c, u32 d, u32 e, const char* c0, const char* c1,
                const char* c2, const char* c3, const char* c4, const char* c5, const char* c6, const char* c7) {
    SAccountPlayer* me = Acc();
    const char* choices[8];
    choices[0] = c0;
    choices[1] = c1;
    choices[2] = c2;
    choices[3] = c3;
    choices[4] = c4;
    choices[5] = c5;
    choices[6] = c6;
    choices[7] = c7;
    SendChoice((Request*)((u8*)me + ACC_REQUEST), a, b, text, c, d, e, choices);
}

void Host13E0FC(int arg0, int arg1, int arg2, int arg_sp0) {
#ifdef MODULE_SERVER
    if (SBC_800D685C((int)(arg2)) >= 0x7AU) {
loop_1:
        goto loop_1;
    }
    SBC_147E20((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x6A8), (int)(arg0), (int)(arg1), (int)(arg2));

#else
    if (SBC_800D685C((int)(arg2)) >= 0x7AU) {
loop_1:
        goto loop_1;
    }
    SBC_147E20((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x688), (int)(arg0), (int)(arg1), (int)(arg2));

#endif
}

int Host13E164(int p0, int p1) {
#ifdef MODULE_SERVER
    return SBC_147F1C((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1);
#else
    return SBC_147F1C((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1);
#endif
}

int Host13E1B0() {
    SBC_C388C(SBC_11AA24());
    return -1;
}

int Host13E1D8(int p0, int p1) {
    int t1 = SBC_C388C(SBC_11AA24());
    return SBC_147FDC((int)((u8*)t1 + ACC_REQUEST), ObjOf(p0), ObjOf(p1));
}

int Host13E23C(int p0) {
    int t1 = SBC_C388C(SBC_11AA24());
    return SBC_148144((int)((u8*)t1 + ACC_REQUEST), ObjOf(p0));
}

int Host13E28C(int p0) {
    int t1 = SBC_C388C(SBC_11AA24());
    return SBC_C0D48(t1, KeyOf(p0));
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

int Host13E4E0() {
    int var_r31;
    int var_r31_2;

    var_r31 = 0;
loop_1:
    if (SBC_80006C40((int)(var_r31)) != 0) {
        var_r31 += 1;
        if (var_r31 < 0x3C) {
            goto loop_1;
        }
    }
    if (var_r31 == 0x3C) {
        return -1;
    }
    var_r31_2 = 0;
loop_6:
    if ((SBC_80006CA8((int)(var_r31_2)) != 0) && (SBC_80006C40((int)(var_r31_2)) == 0)) {
        return 1;
    }
    var_r31_2 += 1;
    if (var_r31_2 >= 0x3C) {
        return 0;
    }
    goto loop_6;
}

int Host13E570() {
    int var_r31;
    int var_r31_2;

    var_r31 = 0;
loop_1:
    if (SBC_80006D30((int)(var_r31)) != 0) {
        var_r31 += 1;
        if (var_r31 < 0xF) {
            goto loop_1;
        }
    }
    if (var_r31 == 0xF) {
        return -1;
    }
    var_r31_2 = 0;
loop_6:
    if ((SBC_80006D98((int)(var_r31_2)) != 0) && (SBC_80006D30((int)(var_r31_2)) == 0)) {
        return 1;
    }
    var_r31_2 += 1;
    if (var_r31_2 >= 0xF) {
        return 0;
    }
    goto loop_6;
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

int Host13E658() {
#ifdef MODULE_SERVER
    u32 var_r31;

    var_r31 = 1U;
loop_1:
    if (SBC_80006E08((u32)(var_r31)) != 0) {
        var_r31 += 1;
        if (var_r31 < 0x16U) {
            goto loop_1;
        }
    }
    if (var_r31 == 0x16U) {
        return -2;
    }
    return SBC_148614((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x6A8));

#else
    u32 var_r31;

    var_r31 = 1U;
loop_1:
    if (SBC_80006E08((u32)(var_r31)) != 0) {
        var_r31 += 1;
        if (var_r31 < 0x16U) {
            goto loop_1;
        }
    }
    if (var_r31 == 0x16U) {
        return -2;
    }
    return SBC_148614((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x688));

#endif
}

int Host13E6BC() {
    return SBC_A049C();
}

int Host13E6DC() {
    return SBC_A047C();
}

const char* Host13E6FC(int music) {
    int field = HostA049C(music);
    if (field != 0xFF) {
        if ((u32)field >= 0x3C) HANG();
        strcpy(sFieldName, sFieldNames[field].mName);
        return sFieldName;
    }
    return 0;
}

const char* Host13E75C(int music) {
    int zone = HostA047C(music);
    if (zone != 0xFF) {
        if ((u8)zone >= 0xF) HANG();
        strcpy(sZoneName, sZoneNames[zone].mName);
        return sZoneName;
    }
    return 0;
}

int Host13E7C0() {
    SBC_1486A4((int)((u8*)SBC_C388C(SBC_11AA24()) + ACC_REQUEST));
    return 0;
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

void Host13E848() {
#ifdef MODULE_SERVER
    ServerAskDD7EC__FP7Request(SBC_C388C(SBC_11AA24()) + 0x6A8);
#endif
}

int Host13E84C() {
#ifdef MODULE_SERVER
    return ServerAskDCE9C__FP7Request(SBC_C388C(SBC_11AA24()) + 0x6A8);
#else
    return 0;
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

// The jump point the player stands on (0: none).
u16 Host13EA18() {
    SAccountPlayer* me = Acc();
    if ((u8)SBC_2088C((int)me)) {
        return HostBD80((void*)((VT54*)me)->v88());
    }
    return 0;
}

int Host13EA78(int p0) {
    return SBC_C0D6C(SBC_C388C(SBC_11AA24()), p0, 1);
}

int Host13EAB4(int p0) {
    return (u8)SBC_C0DE8(SBC_C388C(SBC_11AA24()), p0) ? 1 : 0;
}

int Host13EAF8(int p0) {
    return SBC_C0D6C(SBC_C388C(SBC_11AA24()), p0, 0);
}

int Host13EB34(int p0) {
    return SBC_C0E20(p0);
}

void Host13EB54(ScriptValue* list, int how) {
    ScriptObject* obj = CheckScriptZero(list);
    s32 h = how;
    int n = 0;
    for (CellIter it = CellIter(&gNetObjectsView, 0, MAX_PLAYERS); it.mIndex < it.mEnd; it.Next()) {
        SAccountPlayer* p = AsAccount((HCreature*)it.Get());
        if (p && PlayerIsActive(p, h)) {
            SetScriptElement(obj, n, ScriptValue::Make(ScriptRawOf((u8*)p + 0x60)));
            n++;
        }
    }
    SetCount(obj, n);
}

void Host13EC84(int arg0, int arg1, int arg2, int arg3, int arg4, int arg_sp0) {
#ifdef MODULE_SERVER
    SBC_1481DC((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x6A8), (int)(arg0), (int)(arg1), (int)(arg2), (int)(arg3), (int)(arg4), (int)(0), (f32)(0.0f));

#else
    SBC_1481DC((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x688), (int)(arg0), (int)(arg1), (int)(arg2), (int)(arg3), (int)(arg4), (int)(0), (f32)(0.0f));

#endif
}

int Host13ECF8(int p0, int p1, int p2, int p3, int p4, f32 fp0) {
#ifdef MODULE_SERVER
    return SBC_1481DC((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1, p2, p3, p4, 0, fp0);
#else
    return SBC_1481DC((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1, p2, p3, p4, 0, fp0);
#endif
}

void Host13ED70(int arg0, int arg1, int arg2, int arg3, int arg4, int arg_sp0) {
#ifdef MODULE_SERVER
    SBC_1481DC((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x6A8), (int)(arg0), (int)(arg1), (int)(arg2), (int)(arg3), (int)(arg4), (int)(1), (f32)(0.0f));

#else
    SBC_1481DC((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x688), (int)(arg0), (int)(arg1), (int)(arg2), (int)(arg3), (int)(arg4), (int)(1), (f32)(0.0f));

#endif
}

int Host13EDE4(int p0, int p1, int p2, int p3, int p4) {
#ifdef MODULE_SERVER
    return SBC_1483B8((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x6A8), p0, p1, p2, p3, p4);
#else
    return SBC_1483B8((int)((u8*)SBC_C388C(SBC_11AA24()) + 0x688), p0, p1, p2, p3, p4);
#endif
}

void Host13EE48(ScriptValue* list) {
    SAccountPlayer* me = ACC();
    ScriptObject* obj = CheckScriptZero(list);
    int n = 0;
    for (u8* c = (u8*)SBC_206C0((int)me); c; c = (u8*)SBC_A8BB4(c, 1)) {
        SetScriptElement(obj, n++, ScriptValue::Make(ScriptRawOf(c + 0x60)));
    }
    SetCount(obj, n);
}

void Host13EF1C(const char* name) {
#ifndef MODULE_SERVER
    Acc()->SetName(name);
#endif
}

u8 Host13EF54() {
    return gPlayerNameChanged != 0;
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

#pragma push
#pragma optimization_level 1
void Host13F1B0(int point, u32 a, u32 b, f32 angle) {
    f32 x;
    f32 z;
    u16 id;
    Camera* zone;
    SAccountPlayer* me = Acc();
    zone = *(Camera**)((u8*)me + 0x110);
    f32 pos[2];
    f32 dir;
    u8 ok = RoutePoint(zone->GetField(), point, (Vec2*)pos);
    if (!ok) {
        ok = RouteSpot(zone->GetField(), point, (Vec2*)pos, &dir);
    }
    if (!ok) HANG();
    z = pos[1];
    x = pos[0];
    SBC_A31D0((int)me);
    id = me->mId;
    if (SBC_A35EC(0x24C)) {
        SEND_U16(id);
        SEND_F32(x);
        SEND_F32(angle);
        SEND_F32(z);
        SEND_SIZE(a);
        SEND_SIZE(b);
        SBC_A3668();
    }
}
#pragma pop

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
    u16 l1 = *(u16*)((u8*)t2 + 0x0) & 0xFFFF;
    u16 l0 = *(u16*)((u8*)t1 + 0x0) & 0xFFFF;
    if ((u8)SBC_A35EC(590)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018A94(SBD_4ACB8, (s16)l1);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_80018ACC(SBD_4ACB8, p2);
        SBC_A3668();
    }
#endif
}

#ifndef MODULE_SERVER
// (no common subexpressions in the alone build)
#pragma push
#pragma optimization_level 1
#endif
void Host13F3D4(int p0, int p1) {
#ifdef MODULE_SERVER
    int t1 = SBC_C388C(SBC_11AA24());
    SBC_A31D0(t1);
    // The id is copied into a second register: an int copy of a masked u16
    // read through a u64 cast (found by decomp-permuter).
    u16 l0 = *(u16*)(u64)t1 & 0xFFFF;
    int l1 = l0;
    if ((u8)SBC_A35EC(590)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v10(l1);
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
#ifndef MODULE_SERVER
#pragma pop
#endif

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

void Host13F8F0(int arg0, u32 arg1) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    SBC_A31D0((int)(((void*)SBC_C388C((int)(((void*)SBC_11AA24()))))));
    if (((u8)SBC_A35EC((int)(0x2BD))) != 0) {
#ifdef MODULE_SERVER
        ((Stream13F8F0*)(*(void**)&SBD_4ACB8))->WriteU32(arg1);
        ((Stream13F8F0*)(*(void**)&SBD_4ACB8))->WriteS16((s16)arg0);
#else
        SBC_80018ACC((int)((*(void**)&SBD_4ACB8)), (int)(arg1));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) arg0));
#endif
        SBC_A3668();
    }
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

// alone.rel's copy of the host's game socket (alone GameObject.cpp; see
// server/GameObject.cpp). In local play the messages come through the local
// connection's mpsStream: the same readers (src/shared/PsReaders.inc, minus
// kind 8 and messages 0x168-0x169) and the same dispatch, without the mps
// session's virtuals. Names are placeholders.
#include "types.h"
#include "game/main/mpsStream.h"
#include "game/ManualMsgRecver.h"

typedef void (*PsReader)(u8* msg);
typedef void (*PsHandler)(void* target, void* msg);

// One entry of the incoming-message table (index = id - 0x100).
struct PsMessageEntry {
    u8 kind;          // selects the common header reader (sHostPsKindReaders)
    PsReader reader;  // copies the fields into the receive buffer
    PsHandler handler;
};

// A networked game object as returned by the object lookup.
struct NetObject {
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ u16 mType;
    bool IsA() { return mType == 0x8011; }
    bool NotB() { return !(mType & 0x10); }
};

struct ClientRecord;

// A message of the local connection.
struct LocalMessage {
    /* 0x0 */ u16 mId;
    /* 0x2 */ u16 mClient;
};

// The local stream: mpsStream, whose signed and float reads are its
// unsigned ones.
class PsStream : public mpsStream {
public:
    void ReadS16(s16* out) { ReadU16((u16*)out); }
    void ReadS32(s32* out) { ReadU32((u32*)out); }
    void ReadF32(f32* out) { ReadU32((u32*)out); }
};

// (No virtuals in alone's copy: GameObject's destructor is the only one.)
class mpsGameObject {};

class GameObject : public mpsGameObject {
public:
    GameObject();
    virtual ~GameObject();
    void OnReceive(LocalMessage* msg);
    void Dispatch(LocalMessage* msg);
    void DispatchSmall(u16 id, PsMessageEntry* entry, PsReader* kind, ClientRecord* client);
    void DispatchLarge(u16 id, PsMessageEntry* entry, PsReader* kind, ClientRecord* client);
    void OnManualMessage(u16 id, ClientRecord* client);
    void CallHandler(u16 id, PsMessageEntry* entry, PsReader* kind, ClientRecord* client, int large);
    void Unk10();
    int Unk1C(void* a);
    int Unk20(void* a);
};

class SManualMsgRecver : public ManualMsgRecver {
public:
    virtual void ReadU16(u16* out);
    virtual void ReadU32(u32* out);
    virtual void ReadData(u8* out, u32 size);
};

extern "C" {
extern u8 gClientRecords[]; // client records
extern u8 gNetObjects[];    // game objects
ClientRecord* fn_80019178(void* records, u16 id);
NetObject* fn_8001983C(void* objects, u16 id);
PsStream* fn_2_1B170(LocalMessage* msg);       // the message's stream
u8 fn_2_A3FE8(ClientRecord* client, int id);   // may this client send id now?
void* fn_2_1017EC(s16 id);
void HostA01E8__Fv();
void NewClientOrHang(void* a);
int CloseClient(void* a);
void CurClientSetA();
void CurClientSetB();
void CurClientSetC();
void CloseCurClient();
void ClientManagerNop();
void fn_2_A4260();
void fn_2_A42B0();
void fn_2_A431C();
void fn_2_A4348();
void fn_2_A434C();
void Recv10D__14SAccountPlayerFPCv();
void Recv10E__14SAccountPlayerFPC7MsgGift();
void Recv10F__14SAccountPlayerFPC7MsgGift();
void Flee__14SAccountPlayerFv();
void Recv111__14SAccountPlayerFPC6MsgU16();
void Recv112__14SAccountPlayerFPC6MsgU16();
void Recv113__14SAccountPlayerFPCv();
void Recv114__14SAccountPlayerFPCv();
void Recv115__14SAccountPlayerFPC8MsgEquip();
void Recv116__14SAccountPlayerFPC8MsgRoute();
void Recv117__14SAccountPlayerFPC7MsgWord();
void Recv118__14SAccountPlayerFPC9MsgTarget();
void Recv119__14SAccountPlayerFPC6MsgU16();
void Recv11A__14SAccountPlayerFPC6MsgU16();
void Recv11B__14SAccountPlayerFPCv();
void Recv11C__14SAccountPlayerFPC7MsgTele();
void Recv11D__14SAccountPlayerFPCv();
void Recv11E__14SAccountPlayerFPCv();
void Recv11F__14SAccountPlayerFPC6MsgInt();
void Recv120__14SAccountPlayerFPC7MsgText();
void Recv121__14SAccountPlayerFPCv();
void Recv122__14SAccountPlayerFPC8MsgInt16();
void Recv123__14SAccountPlayerFPC6MsgSay();
void Recv124__14SAccountPlayerFPC7MsgList();
void Recv125__14SAccountPlayerFPC7MsgList();
void Recv126__14SAccountPlayerFPC7MsgByte();
void Recv127__14SAccountPlayerFPC7MsgByte();
void Recv128__14SAccountPlayerFPC6MsgInt();
void Recv129__14SAccountPlayerFPC6MsgInt();
void Recv12A__14SAccountPlayerFPC6MsgU16();
void Recv12B__14SAccountPlayerFPC7MsgDrop();
void Recv12C__14SAccountPlayerFPCv();
void Recv12D__14SAccountPlayerFPC6MsgU16();
void Recv12E__14SAccountPlayerFPCv();
void Recv12F__14SAccountPlayerFPCv();
void Recv130__14SAccountPlayerFPCv();
void Recv131__14SAccountPlayerFPC6MsgInt();
void Recv132__14SAccountPlayerFPC6MsgInt();
void Recv133__14SAccountPlayerFPC6MsgDup();
void Recv134__14SAccountPlayerFPCv();
void Recv135__14SAccountPlayerFPC7MsgByte();
void Recv136__14SAccountPlayerFPCv();
void Recv137__14SAccountPlayerFPCv();
void fn_2_BC31C();
void fn_2_BC464();
void fn_2_BC5F4();
void fn_2_BC73C();
void fn_2_BC8A4();
void fn_2_BC94C();
void fn_2_BC9A4();
void fn_2_BCA20();
void fn_2_BCB50();
void fn_2_BCAB8();
void fn_2_BCBBC();
void fn_2_BCC14();
void fn_2_BCFC4();
void fn_2_BD01C();
void fn_2_BD158();
void fn_2_BD0B8();
void fn_2_BD1B4();
void fn_2_BD24C();
void fn_2_BD2F8();
void fn_2_BD444();
void fn_2_BD3A8();
void fn_2_BD3CC();
void fn_2_BD3EC();
void fn_2_BD518();
void fn_2_BD5B0();
void fn_2_BD5D8();
void fn_2_BD5F8();
void fn_2_BD61C();
void fn_2_BD628();
void fn_2_BD76C();
void fn_2_BD80C();
void fn_2_BD810();
void PsCancelEvent__9SCreatureFPC11CreatureMsg();
void PsEventLeave__9SCreatureFPC11CreatureMsg();
void PsTurnTo__9SCreatureFPC11CreatureMsg();
void OnOutGenConnectHands__9SCreatureFPC11CreatureMsg();
void PsEmote__9SCreatureFPC11CreatureMsg();
void PsSetHp__9SCreatureFPC11CreatureMsg();
void KillByClient__9SCreatureFPC11CreatureMsg();
void PsSetFlag22x4__9SCreatureFPC11CreatureMsg();
void SetScriptClass__9SCreatureFPC11CreatureMsg();
void PsNop__9SCreatureFPC11CreatureMsg();
void fn_2_C8E10();
void fn_2_C9F54();
void fn_2_C9F58();
void fn_2_C9F5C();
void PsDebugScript__5SZoneFPC11CreatureMsg();
void PsOpenDebugMenu__5SZoneFPC11CreatureMsg();
}

// alone CSocketPS.cpp has its own readers by these names
#define PsHandlerStub0 HostPsHandlerStub0
#define PsHandlerStub1 HostPsHandlerStub1
#define PsHandlerStub2 HostPsHandlerStub2
#define PsReadKind00 HostPsReadKind00
#define PsReadKind01 HostPsReadKind01
#define PsReadKind02 HostPsReadKind02
#define PsReadKind03 HostPsReadKind03
#define PsReadKind04 HostPsReadKind04
#define PsReadKind05 HostPsReadKind05
#define PsReadKind06 HostPsReadKind06
#define PsReadKind07 HostPsReadKind07

f32 NormalizeAngle(f32 angle);

extern "C" PsStream* lbl_2_bss_49C0C;
#define sCurMsg lbl_2_bss_49C0C

GameObject gGameObject;
PsStream* lbl_2_bss_49C0C; // the message being dispatched
ClientRecord* gCurClient;  // its sender (read by the handlers)
static SManualMsgRecver sRecver;

#include "shared/PsReaders.inc"

// The kind readers (common headers) and the message table (index = id - 0x100).
PsReader sHostPsKindReaders[10] = {
    PsReadKind00,
    PsReadKind01,
    PsReadKind02,
    PsReadKind03,
    PsReadKind04,
    PsReadKind05,
    PsReadKind06,
    PsReadKind07,
    0,
    0,
};
PsMessageEntry sHostPsMessages[107] = {
    {0, 0, (PsHandler)PsHandlerStub0}, // 0x100
    {0, 0, (PsHandler)PsHandlerStub1}, // 0x101
    {0, 0, (PsHandler)PsHandlerStub2}, // 0x102
    {0, PsRead_0103, (PsHandler)CurClientSetA}, // 0x103
    {0, PsRead_0104, (PsHandler)CurClientSetB}, // 0x104
    {0, PsRead_0105, (PsHandler)CurClientSetC}, // 0x105
    {0, PsRead_0106, (PsHandler)CloseCurClient}, // 0x106
    {0, PsRead_0107, (PsHandler)ClientManagerNop}, // 0x107
    {1, PsRead_0108, (PsHandler)fn_2_A4260}, // 0x108
    {1, PsRead_0109, (PsHandler)fn_2_A42B0}, // 0x109
    {1, PsRead_010A, (PsHandler)fn_2_A431C}, // 0x10a
    {1, PsRead_010B, (PsHandler)fn_2_A4348}, // 0x10b
    {1, PsRead_010C, (PsHandler)fn_2_A434C}, // 0x10c
    {2, PsRead_010D, (PsHandler)Recv10D__14SAccountPlayerFPCv}, // 0x10d
    {2, PsRead_010E, (PsHandler)Recv10E__14SAccountPlayerFPC7MsgGift}, // 0x10e
    {2, PsRead_010F, (PsHandler)Recv10F__14SAccountPlayerFPC7MsgGift}, // 0x10f
    {2, PsRead_0110, (PsHandler)Flee__14SAccountPlayerFv}, // 0x110
    {2, PsRead_0111, (PsHandler)Recv111__14SAccountPlayerFPC6MsgU16}, // 0x111
    {2, PsRead_0112, (PsHandler)Recv112__14SAccountPlayerFPC6MsgU16}, // 0x112
    {2, PsRead_0113, (PsHandler)Recv113__14SAccountPlayerFPCv}, // 0x113
    {2, PsRead_0114, (PsHandler)Recv114__14SAccountPlayerFPCv}, // 0x114
    {2, PsRead_0115, (PsHandler)Recv115__14SAccountPlayerFPC8MsgEquip}, // 0x115
    {2, PsRead_0116, (PsHandler)Recv116__14SAccountPlayerFPC8MsgRoute}, // 0x116
    {2, PsRead_0117, (PsHandler)Recv117__14SAccountPlayerFPC7MsgWord}, // 0x117
    {2, PsRead_0118, (PsHandler)Recv118__14SAccountPlayerFPC9MsgTarget}, // 0x118
    {2, PsRead_0119, (PsHandler)Recv119__14SAccountPlayerFPC6MsgU16}, // 0x119
    {2, PsRead_011A, (PsHandler)Recv11A__14SAccountPlayerFPC6MsgU16}, // 0x11a
    {2, PsRead_011B, (PsHandler)Recv11B__14SAccountPlayerFPCv}, // 0x11b
    {2, PsRead_011C, (PsHandler)Recv11C__14SAccountPlayerFPC7MsgTele}, // 0x11c
    {2, PsRead_011D, (PsHandler)Recv11D__14SAccountPlayerFPCv}, // 0x11d
    {2, PsRead_011E, (PsHandler)Recv11E__14SAccountPlayerFPCv}, // 0x11e
    {2, PsRead_011F, (PsHandler)Recv11F__14SAccountPlayerFPC6MsgInt}, // 0x11f
    {2, PsRead_0120, (PsHandler)Recv120__14SAccountPlayerFPC7MsgText}, // 0x120
    {2, PsRead_0121, (PsHandler)Recv121__14SAccountPlayerFPCv}, // 0x121
    {2, PsRead_0122, (PsHandler)Recv122__14SAccountPlayerFPC8MsgInt16}, // 0x122
    {2, PsRead_0123, (PsHandler)Recv123__14SAccountPlayerFPC6MsgSay}, // 0x123
    {2, PsRead_0124, (PsHandler)Recv124__14SAccountPlayerFPC7MsgList}, // 0x124
    {2, PsRead_0125, (PsHandler)Recv125__14SAccountPlayerFPC7MsgList}, // 0x125
    {2, PsRead_0126, (PsHandler)Recv126__14SAccountPlayerFPC7MsgByte}, // 0x126
    {2, PsRead_0127, (PsHandler)Recv127__14SAccountPlayerFPC7MsgByte}, // 0x127
    {2, PsRead_0128, (PsHandler)Recv128__14SAccountPlayerFPC6MsgInt}, // 0x128
    {2, PsRead_0129, (PsHandler)Recv129__14SAccountPlayerFPC6MsgInt}, // 0x129
    {2, PsRead_012A, (PsHandler)Recv12A__14SAccountPlayerFPC6MsgU16}, // 0x12a
    {2, PsRead_012B, (PsHandler)Recv12B__14SAccountPlayerFPC7MsgDrop}, // 0x12b
    {2, PsRead_012C, (PsHandler)Recv12C__14SAccountPlayerFPCv}, // 0x12c
    {2, PsRead_012D, (PsHandler)Recv12D__14SAccountPlayerFPC6MsgU16}, // 0x12d
    {2, PsRead_012E, (PsHandler)Recv12E__14SAccountPlayerFPCv}, // 0x12e
    {2, PsRead_012F, (PsHandler)Recv12F__14SAccountPlayerFPCv}, // 0x12f
    {2, PsRead_0130, (PsHandler)Recv130__14SAccountPlayerFPCv}, // 0x130
    {2, PsRead_0131, (PsHandler)Recv131__14SAccountPlayerFPC6MsgInt}, // 0x131
    {2, PsRead_0132, (PsHandler)Recv132__14SAccountPlayerFPC6MsgInt}, // 0x132
    {2, PsRead_0133, (PsHandler)Recv133__14SAccountPlayerFPC6MsgDup}, // 0x133
    {2, PsRead_0134, (PsHandler)Recv134__14SAccountPlayerFPCv}, // 0x134
    {2, PsRead_0135, (PsHandler)Recv135__14SAccountPlayerFPC7MsgByte}, // 0x135
    {2, PsRead_0136, (PsHandler)Recv136__14SAccountPlayerFPCv}, // 0x136
    {2, PsRead_0137, (PsHandler)Recv137__14SAccountPlayerFPCv}, // 0x137
    {3, PsRead_0138, (PsHandler)fn_2_BC31C}, // 0x138
    {3, 0, (PsHandler)fn_2_BC464}, // 0x139
    {3, PsRead_013A, (PsHandler)fn_2_BC5F4}, // 0x13a
    {3, 0, (PsHandler)fn_2_BC73C}, // 0x13b
    {3, PsRead_013C, (PsHandler)fn_2_BC8A4}, // 0x13c
    {3, PsRead_013D, (PsHandler)fn_2_BC94C}, // 0x13d
    {3, PsRead_013E, (PsHandler)fn_2_BC9A4}, // 0x13e
    {3, PsRead_013F, (PsHandler)fn_2_BCA20}, // 0x13f
    {3, PsRead_0140, (PsHandler)fn_2_BCB50}, // 0x140
    {3, PsRead_0141, (PsHandler)fn_2_BCAB8}, // 0x141
    {3, PsRead_0142, (PsHandler)fn_2_BCBBC}, // 0x142
    {3, PsRead_0143, (PsHandler)fn_2_BCC14}, // 0x143
    {3, PsRead_0144, (PsHandler)fn_2_BCFC4}, // 0x144
    {3, PsRead_0145, (PsHandler)fn_2_BD01C}, // 0x145
    {3, PsRead_0146, (PsHandler)fn_2_BD158}, // 0x146
    {3, PsRead_0147, (PsHandler)fn_2_BD0B8}, // 0x147
    {3, PsRead_0148, (PsHandler)fn_2_BD1B4}, // 0x148
    {3, PsRead_0149, (PsHandler)fn_2_BD24C}, // 0x149
    {3, PsRead_014A, (PsHandler)fn_2_BD2F8}, // 0x14a
    {3, PsRead_014B, (PsHandler)fn_2_BD444}, // 0x14b
    {3, PsRead_014C, (PsHandler)fn_2_BD3A8}, // 0x14c
    {3, PsRead_014D, (PsHandler)fn_2_BD3CC}, // 0x14d
    {3, PsRead_014E, (PsHandler)fn_2_BD3EC}, // 0x14e
    {3, PsRead_014F, (PsHandler)fn_2_BD518}, // 0x14f
    {3, PsRead_0150, (PsHandler)fn_2_BD5B0}, // 0x150
    {3, PsRead_0151, (PsHandler)fn_2_BD5D8}, // 0x151
    {3, PsRead_0152, (PsHandler)fn_2_BD5F8}, // 0x152
    {3, PsRead_0153, (PsHandler)fn_2_BD61C}, // 0x153
    {3, PsRead_0154, (PsHandler)fn_2_BD628}, // 0x154
    {3, PsRead_0155, (PsHandler)fn_2_BD76C}, // 0x155
    {3, PsRead_0156, (PsHandler)fn_2_BD80C}, // 0x156
    {3, PsRead_0157, (PsHandler)fn_2_BD810}, // 0x157
    {4, PsRead_0158, (PsHandler)PsCancelEvent__9SCreatureFPC11CreatureMsg}, // 0x158
    {4, PsRead_0159, (PsHandler)PsEventLeave__9SCreatureFPC11CreatureMsg}, // 0x159
    {4, PsRead_015A, (PsHandler)PsTurnTo__9SCreatureFPC11CreatureMsg}, // 0x15a
    {4, PsRead_015B, (PsHandler)OnOutGenConnectHands__9SCreatureFPC11CreatureMsg}, // 0x15b
    {4, PsRead_015C, (PsHandler)PsEmote__9SCreatureFPC11CreatureMsg}, // 0x15c
    {4, PsRead_015D, (PsHandler)PsSetHp__9SCreatureFPC11CreatureMsg}, // 0x15d
    {4, PsRead_015E, (PsHandler)KillByClient__9SCreatureFPC11CreatureMsg}, // 0x15e
    {4, PsRead_015F, (PsHandler)PsSetFlag22x4__9SCreatureFPC11CreatureMsg}, // 0x15f
    {4, PsRead_0160, (PsHandler)SetScriptClass__9SCreatureFPC11CreatureMsg}, // 0x160
    {4, PsRead_0161, (PsHandler)PsNop__9SCreatureFPC11CreatureMsg}, // 0x161
    {5, PsRead_0162, (PsHandler)fn_2_C8E10}, // 0x162
    {6, PsRead_0163, (PsHandler)fn_2_C9F54}, // 0x163
    {6, PsRead_0164, (PsHandler)fn_2_C9F58}, // 0x164
    {6, PsRead_0165, (PsHandler)fn_2_C9F5C}, // 0x165
    {7, PsRead_0166, (PsHandler)PsDebugScript__5SZoneFPC11CreatureMsg}, // 0x166
    {7, PsRead_0167, (PsHandler)PsOpenDebugMenu__5SZoneFPC11CreatureMsg}, // 0x167
    {8, 0, 0}, // 0x168
    {8, 0, 0}, // 0x169
    {9, 0, 0}, // 0x16a
};

static void ResetCurrent();

GameObject::GameObject() {
    ResetCurrent();
}

GameObject::~GameObject() {}

static void ResetCurrent() {
    sCurMsg = 0;
    gCurClient = 0;
}

void GameObjectStart() {
    ResetCurrent();
}

void GameObjectStop() {
    ResetCurrent();
}

void GameObject::OnReceive(LocalMessage* msg) {
    gCurClient = fn_80019178(gClientRecords, msg->mClient);
    if (gCurClient) {
        sCurMsg = fn_2_1B170(msg);
        Dispatch(msg);
        gCurClient = 0;
        sCurMsg = 0;
    }
}

void GameObject::Dispatch(LocalMessage* msg) {
    u16 id = msg->mId;
    if (id > 0xFF) {
        if (fn_2_A3FE8(gCurClient, id)) {
            u16 gid = (u16)id;
            if (gid >= 0x100 && gid <= 0x102) {
                OnManualMessage(id, gCurClient);
            } else {
                PsMessageEntry* entry = &sHostPsMessages[(u16)id - 0x100];
                PsReader* kind = &sHostPsKindReaders[entry->kind];
                if (!entry->reader) {
                    DispatchLarge(id, entry, kind, gCurClient);
                } else {
                    DispatchSmall(id, entry, kind, gCurClient);
                }
            }
        }
    }
}

void GameObject::DispatchSmall(u16 id, PsMessageEntry* entry, PsReader* kind, ClientRecord* client) {
    (*kind)(sRecver.mBuffer);
    entry->reader(sRecver.mBuffer);
    CallHandler(id, entry, kind, client, 0);
}

void GameObject::DispatchLarge(u16 id, PsMessageEntry* entry, PsReader* kind, ClientRecord* client) {
    sRecver.ReadSmall();
    CallHandler(id, entry, kind, client, 1);
}

void GameObject::OnManualMessage(u16 id, ClientRecord* client) {
    switch (id) {
    case 0x100:
        sRecver.BeginLarge();
        break;
    case 0x101:
        sRecver.ReadChunk();
        break;
    case 0x102: {
        u16 real = sRecver.GetLargeId();
        PsMessageEntry* entry = &sHostPsMessages[real - 0x100];
        CallHandler(real, entry, &sHostPsKindReaders[entry->kind], client, 2);
        break;
    }
    }
}

void GameObject::CallHandler(u16 id, PsMessageEntry* entry, PsReader* kind, ClientRecord* client, int large) {
    u8* msg = sRecver.mBuffer;
    void* target = 0;
    if (id >= 0x108 && id <= 0x10C) {
        target = client;
    } else if (id >= 0x10D && id <= 0x162) {
        NetObject* obj = fn_8001983C(gNetObjects, *(u16*)msg);
        if (!obj) {
            return;
        }
        bool reject = 0;
        if (id <= 0x137) {
            reject = !obj->IsA();
        } else if (id <= 0x157) {
            reject = obj->NotB();
        }
        if (reject) {
            return;
        }
        target = obj;
    } else if (id >= 0x166 && id <= 0x167) {
        target = fn_2_1017EC(*(s16*)msg);
    }
    MemReader reader(msg, -1);
    void* arg;
    if (large == 0) {
        arg = msg;
    } else {
        reader.mCursor = reader.mBase;
        arg = &reader;
    }
    if (target) {
        entry->handler(target, arg);
    } else {
        entry->handler(arg, arg);
    }
}

void GameObject::Unk10() {
    HostA01E8__Fv();
}

int GameObject::Unk1C(void* a) {
    NewClientOrHang(a);
    return 1;
}

int GameObject::Unk20(void* a) {
    return CloseClient(a);
}

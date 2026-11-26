#ifndef GAME_HOSTCLIENT_H
#define GAME_HOSTCLIENT_H

#include "types.h"
#include "game/TState.h"
#include "game/TStateHandler.h"

// The host's record of one connected client (class names from the RTTI
// strings: Client, Client::StateClientHandler, TState<Client>,
// StateClient*). One per network connection, in the client manager's pool
// (ClientManager.cpp; 18 in alone, 35 in the server). The player's
// account (SPlayer+0x4EC) points at it, which is what the host message
// routing (HostMsg0A3084.cpp) addresses. Its states are the login steps
// (StateClientNone.cpp, StateClientLogin.cpp; the server also has
// StateClientCreateAccount.cpp). Names other than the class names are
// placeholders.

class Client;
class SAccountPlayer;
struct DoubleBuffer;

// The state buffer the client's current state is not using
// (DoubleBuffer.cpp: alone unk_0A4794, server unk_071A74).
u8* OtherBuffer(u32 size, DoubleBuffer* db);

// One step of a client's login.
class StateClient : public TState<Client> {
public:
    // Built in the client's free state buffer.
    static void* operator new(u32 size, Client* client) {
        return OtherBuffer(size, (DoubleBuffer*)client);
    }

    virtual int GetId() = 0;                // slot 0x14: 0 none, 1 new account, 2 login
    virtual void OnClose(Client* client) = 0; // slot 0x18: the connection closed
};

// No login in progress (or done).
class StateClientNone : public StateClient {
public:
    virtual void Update(Client* client);
    virtual void Enter(Client* client);
    virtual void Exit(Client* client);
    virtual int GetId();
    virtual void OnClose(Client* client);
};

// What a client sends to log in (message 0x109's body; placeholders).
struct ClientName {
    ClientName() {}
    char mText[0xD];
};

struct LoginInfo {
    /* 0x00 */ u8 mVersion;
    /* 0x04 */ u32 mAccount;
    /* 0x08 */ ClientName mName;
    /* 0x18 */ int m18;
    /* 0x1C */ u8 m1C;
};

// Per-connection statistics (server only; placeholders).
struct ClientStats {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ int mLateCount;
    /* 0x08 */ s8 mLate;
    /* 0x0C */ int mPing;
    /* 0x10 */ int mMaxPing;
    /* 0x14 */ u32 mQueued;
    /* 0x18 */ u8 mRoom;
    /* 0x19 */ u8 mMinRoom;
    /* 0x1C */ int mTightCount;
};

class Client {
public:
    class StateClientHandler : public TStateHandler<Client, 0x44> {
    public:
        StateClientHandler() {}
        ~StateClientHandler() {}

        void Init(Client* owner) {
            mOwner = owner;
            mState = 0;
        }
        void Start(Client* owner, TState<Client>* state) {
            mOwner = owner;
            mState = 0;
            Change(state);
        }
    };

    static void* operator new(u32 size, int id);
    static void operator delete(void* p);

    Client();
    ~Client();

    u8 Room();
#ifdef MODULE_SERVER
    u32 Elapsed();
    int Ping(u8* late);
#endif
    void Update();
    u8 CheckTimeout();
    u8 CheckGone();
#ifdef MODULE_SERVER
    void UpdateStats();
#endif
    void SetA(int value);
    void SetB(int value);
    void SetC(LoginInfo* info);
    void Close();

    StateClient* State() { return (StateClient*)mHandler.mState; }

    /* 0x00 */ u16 mId; // the connection ID
    /* 0x04 */ SAccountPlayer* mPlayer;
    /* 0x08 */ s8 mGone;
    /* 0x10 */ s64 mTime; // OSGetTime of the last message
    /* 0x18 */ StateClientHandler mHandler;
    /* 0xAC */ u32 mAC;
    /* 0xB0 */ u32 mB0;
    /* 0xB4 */ ClientStats* mStats;
};

// Logging in: the account's player joins the world.
class StateClientLogin : public StateClient {
public:
    StateClientLogin(Client* client, const LoginInfo* info);

    virtual void Update(Client* client);
    virtual void Enter(Client* client);
    virtual void Exit(Client* client);
    virtual int GetId();
    virtual void OnClose(Client* client);

    void Start();
    void Ready();
    void Join();
    void Wait();
    void Fail(int code);
#ifdef MODULE_SERVER
    u8 IsBusy();
#endif

    /* 0x04 */ int mPhase;
    /* 0x08 */ Client* mClient;
    /* 0x0C */ SAccountPlayer* mPlayer;
    /* 0x10 */ u8 mVersion;
    /* 0x14 */ u32 mAccount;
    /* 0x18 */ ClientName mName;
    /* 0x28 */ int m28; // must match the host's (fn_80005F9C)
    /* 0x2C */ u8 m2C;  // the player's look
    /* 0x2D */ u8 unk2D[3];
    /* 0x30 */ s16 mTimer;
    /* 0x32 */ s8 mBusySent;
    /* 0x33 */ s8 mAloneStart;
};

#ifdef MODULE_SERVER
// A new account's password (placeholder).
struct ClientPassword {
    ClientPassword() {}
    char mText[0x11];
};

// What Client::SetA's value points at: the new account (placeholders).
struct CreateAccountInfo {
    /* 0x00 */ u8 mVersion;
    /* 0x04 */ u32 mAccount;
    /* 0x08 */ ClientName mName;
    /* 0x16 */ u16 m16;
    /* 0x18 */ int m18;
    /* 0x1C */ int m1C; // must match the host's (fn_80005F9C)
    /* 0x20 */ ClientPassword mPassword;
};

// Making a new account (server StateClientCreateAccount.cpp; 0x44 bytes).
class StateClientCreateAccount : public StateClient {
public:
    StateClientCreateAccount(Client* client, const CreateAccountInfo* info);

    virtual void Update(Client* client);
    virtual void Enter(Client* client);
    virtual void Exit(Client* client);
    virtual int GetId();
    virtual void OnClose(Client* client);

    void Start();
    void Fail(int code);
    u8 IsBusy(int map);
    void Confirm();

    /* 0x04 */ int mPhase;
    /* 0x08 */ Client* mClient;
    /* 0x0C */ SAccountPlayer* mPlayer;
    /* 0x10 */ u8 mVersion;
    /* 0x14 */ u32 mAccount;
    /* 0x18 */ ClientName mName;
    /* 0x26 */ u16 m26;
    /* 0x28 */ int m28;
    /* 0x2C */ int m2C;
    /* 0x30 */ ClientPassword mPassword;
};
#endif

// The client message handlers (GameObject.cpp's table calls them by their
// address names).
#ifdef MODULE_SERVER
#define ClientQueued fn_4_70CF0
#define ClientMayReceive fn_4_70FDC
#define ClientOnMsg108 fn_4_714B8
#define ClientOnMsg109 fn_4_71508
#define ClientOnMsg10A fn_4_71574
#define ClientOnMsg10B fn_4_715A0
#define ClientOnMsg10C fn_4_715E8
#else
#define ClientQueued fn_2_A3E6C
#define ClientMayReceive fn_2_A3FE8
#define ClientOnMsg108 fn_2_A4260
#define ClientOnMsg109 fn_2_A42B0
#define ClientOnMsg10A fn_2_A431C
#define ClientOnMsg10B fn_2_A4348
#define ClientOnMsg10C fn_2_A434C
#endif

extern "C" {
u32 ClientQueued(Client* client); // bytes waiting to be sent
u8 ClientMayReceive(Client* client, int id);
void ClientOnMsg108(Client* client, void* msg);
void ClientOnMsg109(Client* client, void* msg);
void ClientOnMsg10A(Client* client, void* msg);
void ClientOnMsg10B(Client* client, void* msg);
void ClientOnMsg10C(Client* client, void* msg);
}

#endif

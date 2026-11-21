// Player requests from scripts (alone unk_147768, server unk_0DBC38): message
// boxes, choices and notices sent to a player's client, with the calling
// script thread waiting for the reply (resumed by RequestDone). Callees
// without stable names go through game/ScriptBuiltinCallees.h. Names are
// placeholders.
// NONMATCHING: SendMessageBox (97.8%), SendChoice (97%) and Notice147E20
// (90%: the original passes the player to fn_2_A35EC, declared with one
// parameter); the other functions are not written yet.
#include "types.h"
#include "game/common.h"
#include "game/ManualMsgSender.h"
#include "game/ScriptBuiltinCallees.h"

// main.dol callees and the host stream, declared through their alone
// addresses so renames follow.
extern "C" {
unsigned long strlen(const char* s);
char* strcpy(char* dst, const char* src);
int SBC_80018A94(int stream, s16 v);
int SBC_80018ACC(int stream, int v);
int SBC_80018B8C(void* stream, void* data, u32 size);
}
extern int SBD_4ACB8;

#define HANG() while (true) {}


class mpsStream {
public:
    void WriteU8(u8 v);
    void WriteS16(s16 v);
    void WriteU32(u32 v);
    void WriteFloat(f32 v);
    void WriteData(void* data, u32 size);
};

// The host message stream: direct calls in alone, virtual in the server.
#ifdef MODULE_SERVER
struct HostStream {
    virtual void V8();
    virtual void VC();
    virtual void WriteU16(u16 v);
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void WriteS16(s16 v);
    virtual void WriteU32(u32 v);
};
#define HOST ((HostStream*)SBD_4ACB8)
#define SEND_ID(x) HOST->WriteU16(x)
#define SEND_S16(x) HOST->WriteS16(x)
#define SEND_U32(x) HOST->WriteU32(x)
#define SEND_DATA(p, n) fn_4_EFD3C((void*)SBD_4ACB8, p, n, 0, 2)
extern "C" void fn_4_EFD3C(void* stream, void* data, u32 size, int, int);
#else
#define SEND_ID(x) SBC_80018A94(SBD_4ACB8, (s16)(x))
#define SEND_S16(x) SBC_80018A94(SBD_4ACB8, x)
#define SEND_U32(x) SBC_80018ACC(SBD_4ACB8, x)
#define SEND_DATA(p, n) SBC_80018B8C((void*)SBD_4ACB8, p, n)
#endif

struct ScriptValue {
    ScriptValue() {}
    int mRaw;
    void Make(int raw);
    int ToInt() const;
    f32 ToFloat() const;
};
const char* ScriptValueString(const ScriptValue* v, void* strings);
void ScriptValueFormat(ScriptValue* v, char* out, void* strings);

struct SPlayer {
    u16 mId;
};
void HostSendEscaped(SPlayer* player);

// A script thread (only the string table is used here).
struct ScriptThread {
    u8 unk0[8];
    void* mStrings;
};

// A request on behalf of a player; mWaiter is the script thread waiting for
// the reply.
struct Request {
    SPlayer* mPlayer;
    ScriptThread* mWaiter;
};

extern u8 gSManualMsgSender[]; // an SManualMsgSender (SManualMsgSender.cpp)
#define SENDER ((ManualMsgSender*)gSManualMsgSender)
extern ScriptThread* gScriptManager; // its first word: the running thread

// The texts of a message box's arguments and of a choice's items.
static char sArgTexts[0x7D0];
static char sItemTexts[0x7D4];

int RequestDone(void* player, ScriptThread* waiter);

// Starts a request (-2: one is waiting, -3: the player can't answer).
int BeginRequest(Request* r) {
    if (r->mWaiter != 0) {
        return -2;
    }
    if (*(int*)((u8*)r->mPlayer + 0x4EC) == 0) {
        return -3;
    }
    r->mWaiter = gScriptManager;
    return 0;
}

int SendMessageBox(Request* r, u32 a1, u32 a2, const char* text, u32 a4, u32 a5, u8 a6, int count, f32 wait,
                   ScriptValue* args);

int MessageBox1477A8(Request* r, int argc, ScriptValue* argv) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    int a = argv[0].ToInt();
    int b = argv[1].ToInt();
    return SendMessageBox(r, 0, 0, 0, a, b, 0, argc - 2, 0.0f, &argv[2]);
}

int MessageBox147840(Request* r, int argc, ScriptValue* argv) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    void* strings = r->mWaiter->mStrings;
    int a = argv[0].ToInt();
    int b = argv[1].ToInt();
    const char* text = ScriptValueString(&argv[2], strings);
    int c = argv[3].ToInt();
    int d = argv[4].ToInt();
    return SendMessageBox(r, a, b, text, c, d, 0, argc - 5, 0.0f, &argv[5]);
}

int MessageBox147914(Request* r, int argc, ScriptValue* argv) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    f32 wait = argv[0].ToFloat();
    int c = argv[1].ToInt();
    int d = argv[2].ToInt();
    if (wait > 0.0f) {
        return SendMessageBox(r, 0, 0, 0, c, d, 0, argc - 3, wait, &argv[3]);
    }
    return -2;
}

int MessageBox1479D8(Request* r, int argc, ScriptValue* argv) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    int a = argv[0].ToInt();
    int b = argv[1].ToInt();
    int c = argv[2].ToInt();
    return SendMessageBox(r, 0, 0, 0, a, b, c, argc - 3, 0.0f, &argv[3]);
}

int SendMessageBox(Request* r, u32 a1, u32 a2, const char* text, u32 a4, u32 a5, u8 a6, int count, f32 wait,
                   ScriptValue* args) {
    void* strings = r->mWaiter->mStrings;
    u32 n = 0;
    for (int i = 0; i < count; i++) {
        ScriptValue* v = &args[i];
        if ((u32)v->mRaw == 0xFFFFFFFF) { // nil: an empty text
            if ((int)(n + 1) >= 0x7D0) {
                HANG();
            }
            sArgTexts[n++] = 0;
        } else {
            char buf[0x80];
            ScriptValueFormat(v, buf, strings);
            int len = strlen(buf);
            if ((int)(n + (len + 1)) >= 0x7D0) {
                HANG();
            }
            strcpy(&sArgTexts[n], buf);
            n += len + 1;
        }
    }
    int textLen = 0;
    if (text != 0) {
        textLen = strlen(text) + 1;
    }
    if (textLen > 0x7A) {
        HANG();
    }
    HostSendEscaped(r->mPlayer);
    mpsStream* s = (mpsStream*)SENDER->Begin(0x222);
    s->WriteS16(r->mPlayer->mId);
    s->WriteFloat(wait);
    s->WriteU32(a4);
    s->WriteU32(a5);
    s->WriteU8(a6);
    s->WriteU32(count);
    s->WriteU32(n);
    s->WriteData(sArgTexts, n);
    s->WriteU32(a1);
    s->WriteU32(a2);
    s->WriteU32(textLen);
    if (textLen != 0) {
        s->WriteData((void*)text, textLen);
    }
    SENDER->Send();
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return -3;
}

int SendChoice(Request* r, u32 a1, u32 a2, const char* title, u32 a4, u32 a5, u8 a6, const char** items) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    int titleLen = strlen(title) + 1;
    if (titleLen > 0x7A) {
        HANG();
    }
    u32 n = 0;
    for (u32 i = 0; i < 8; i++) {
        int len = strlen(items[i]) + 1;
        if ((int)(n + len) > 0x7D0) {
            HANG();
        }
        strcpy(&sItemTexts[n], items[i]);
        n += len;
    }
    HostSendEscaped(r->mPlayer);
    mpsStream* s = (mpsStream*)SENDER->Begin(0x223);
    s->WriteS16(r->mPlayer->mId);
    s->WriteU32(a1);
    s->WriteU32(a2);
    s->WriteU8(titleLen);
    s->WriteData((void*)title, titleLen);
    s->WriteU32(a4);
    s->WriteU32(a5);
    s->WriteU8(a6);
    s->WriteU32(n);
    s->WriteData(sItemTexts, n);
    SENDER->Send();
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return -3;
}

int Notice147E20(Request* r, int a, int b, const char* text) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    HostSendEscaped(r->mPlayer);
    SPlayer* p = r->mPlayer;
    u32 len = strlen(text) + 1;
    u16 id = p->mId;
    if ((u8)SBC_A35EC(0x225)) {
        SEND_ID(id);
        SEND_S16((s16)a);
        SEND_S16((s16)b);
        SEND_U32(len);
        SEND_DATA((void*)text, len);
        SBC_A3668();
    }
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return -3;
}

int Notice147F1C(Request* r, int a, int b) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    HostSendEscaped(r->mPlayer);
    SPlayer* p = r->mPlayer;
    u16 id = p->mId;
    if ((u8)SBC_A35EC(0x226)) {
        SEND_ID(id);
        SEND_S16((s16)a);
        SEND_S16((s16)b);
        SBC_A3668();
    }
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return -3;
}

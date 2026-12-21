// Player requests from scripts (alone unk_147768, server unk_0DBC38): message
// boxes, choices and notices sent to a player's client, with the calling
// script thread waiting for the reply (resumed by RequestDone). Callees
// without stable names go through game/ScriptBuiltinCallees.h. Names are
// placeholders.
// NONMATCHING: SendChoice (99.4%: the original narrows the u8 a6 with a
// clrlwi before WriteU8, where SendMessageBox passes its u8 as is; a (u8)
// cast on it gives 100% but is a no-op cast, so it is left out; a u32 a6
// matches too, but Host13E04C's call then gains a clrlwi), AskItems (96%:
// the original computes the gItemFlags address straight into a saved
// register before SBC_A35EC, ours computes it into r0 and copies it with an
// mr; passing gItemFlags straight to SEND_DATA (73%), &gItemFlags, a void*,
// int or const local, an inline accessor, a SendPlayerData-style inline, or
// the local declared before HostSendEscaped or at the top don't fix it;
// declared before p, the server copy is only the mr away but alone swaps
// id and flags), Notice147E20, Notice148E9C and ShowText (99.6%, alone
// only: len and id swap registers; declaring id or p first fixes alone but
// breaks the exact server copy), AskRecord (99%, the same kind of swap),
// AskPairs (99.9%, server 98.7%: id's register; declorder, the arrays
// first, r->mList set later and a running j index don't fix it) and
// AskTeamMembers (98.3%: the original keeps (int)n from the HANG check in
// r25 for the send loop; an int count = n copy gets 99.7% and an explicit
// (int)n in the HANG check 99.3% (then only p and n swap registers), but
// neither has other evidence, so they are left out; n >= 8, a s16 j, j < n
// as n > j and answers[n++] don't help). All functions are written; the
// 8-byte .data and .rodata are not matched yet.
#include "types.h"
#include "game/common.h"
#include "game/ManualMsgSender.h"
#include "game/ScriptBuiltinCallees.h"

// main.dol callees and the host stream, declared through their alone
// addresses so renames follow.
extern "C" {
unsigned long strlen(const char* s);
char* strncpy(char* dst, const char* src, unsigned long n);
char* strcpy(char* dst, const char* src);
int SBC_80018A94(int stream, s16 v);
int SBC_80018A64(void* stream, s8 v);
int SBC_80018B2C(int stream, f32 v);
int SBC_80018A7C(int stream, u8 v);
int SBC_80018ACC(int stream, int v);
int SBC_80018B8C(void* stream, void* data, u32 size);
}
extern int SBD_4ACB8;
extern "C" void* SBC_8001983C(void* objects, int id); // a net object by id (main.dol)

#define HANG() while (true) {}


class mpsStream {
public:
    void WriteU8(u8 v);
    void WriteS16(s16 v);
    void WriteU32(u32 v);
    void WriteFloat(f32 v);
    void WriteData(void* data, u32 size);
    void WriteS8(s8 v);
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
struct HostStream3 {
    virtual void V8();
    virtual void WriteU8(u8 v); // slot 0x0C
    virtual void V10();
    virtual void V14();
    virtual void WriteFloat(f32 v);
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
};
#define SEND_F32(x) ((HostStream3*)SBD_4ACB8)->WriteFloat(x)
// The byte sends go through an int helper (the original masks the value).
static inline void SendU8(int v) { ((HostStream3*)SBD_4ACB8)->WriteU8(v); }
#define SEND_U8(x) SendU8(x)
#define HOST ((HostStream*)SBD_4ACB8)
#define SEND_S8(x) ((HostStream2*)SBD_4ACB8)->WriteS8(x)
struct HostStream2 {
    virtual void V8();
    virtual void VC();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void WriteS8(s8 v);
};
#define SEND_ID(x) HOST->WriteU16(x)
#define SEND_S16(x) HOST->WriteS16(x)
#define SEND_U32(x) HOST->WriteU32(x)
#ifndef fn_4_EFD3C
#define fn_4_EFD3C Write__20mtStreamOutputBufferFPCviii // mtStreamOutputBuffer::Write(data, size, offset, whence), by its symbol name
#endif
#define SEND_DATA(p, n) fn_4_EFD3C((void*)SBD_4ACB8, p, n, 0, 2)
extern "C" void fn_4_EFD3C(void* stream, void* data, u32 size, int, int);
#else
#define SEND_ID(x) SBC_80018A94(SBD_4ACB8, (s16)(x))
#define SEND_S8(x) SBC_80018A64((void*)SBD_4ACB8, x)
#define SEND_F32(x) SBC_80018B2C(SBD_4ACB8, x)
// The byte sends go through an int helper (the original masks the value).
static inline void SendU8(int v) { SBC_80018A7C(SBD_4ACB8, v); }
#define SEND_U8(x) SendU8(x)
#define SEND_S16(x) SBC_80018A94(SBD_4ACB8, x)
#define SEND_U32(x) SBC_80018ACC(SBD_4ACB8, x)
#define SEND_DATA(p, n) SBC_80018B8C((void*)SBD_4ACB8, p, n)
#endif

struct ScriptValue {
    ScriptValue() {}
    int mRaw;
    static ScriptValue Make(int raw);
    int ToInt() const;
    f32 ToFloat() const;
};
const char* ScriptValueString(const ScriptValue* v, void* strings);
void ScriptValueFormat(ScriptValue* v, char* out, void* strings);

struct SPlayer {
    u16 mId;
};
void HostSendEscaped(SPlayer* player);

// The thread's value stack (ScriptStack, ScriptThread11A5D0.cpp).
struct ScriptStack {
    void Push(ScriptValue v) {
        if ((u32)mTop >= 0x60) {
            HANG();
        }
        mStack[mTop++] = v;
    }
    ScriptValue Pop() {
        if (mTop <= 0) {
            HANG();
        }
        return mStack[--mTop];
    }
    ScriptValue mStack[0x60];
    int mTop;
};

// A script thread (ScriptObj): its strings, value stack and state.
struct ScriptObj {
    void AddWait(void* fn, void* arg);
    void RemoveWait(void* fn, void* arg);

    u8 unk0[8];
    void* mStrings;
    ScriptStack mStack;
    u8 unk190[0x244 - 0x190];
    int mState; // 2: waiting
};

// A request on behalf of a player; mWaiter is the script thread waiting for
// the reply.
struct ScriptObject;
void SetScriptElement(ScriptObject* obj, int index, ScriptValue value);
ScriptValue GetScriptSlot(ScriptObject* obj, int index);
ScriptValue GetScriptElement(ScriptObject* obj, int index);

struct Request {
    SPlayer* mPlayer;
    ScriptObj* mWaiter;
    ScriptObject* mList;    // filled by ReplyList
    int mChoice;            // the asked choice (AskChoice); a list for ReplyObjects
    u8 mCount;
    u8 unk11;
    u16 mIds[11];
    int mResult;
    char mText[0x41];       // a text answer
};

extern u8 gNetObjects[];
extern u8 gItemFlags[];
extern u8 gIdObjects[];
extern ScriptValue gScriptNil;
int ScriptRawOf(void* p);
extern u8 gSManualMsgSender[]; // an SManualMsgSender (SManualMsgSender.cpp)
#define SENDER ((ManualMsgSender*)gSManualMsgSender)
extern ScriptObj* gScriptManager; // its first word: the running thread

// The texts of a message box's arguments and of a choice's items.
static char sArgTexts[0x7D0];
static char sItemTexts[0x7D4];

void RequestDone(Request* r);

// Starts a request (-2: one is waiting, -3: the player can't answer).
int BeginRequest(Request* r) {
    ScriptObj* running = gScriptManager;
    if (r->mWaiter != 0) {
        return -2;
    }
    if (*(u32*)((u8*)r->mPlayer + 0x4EC) == 0) {
        return -3;
    }
    r->mWaiter = running;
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
    mpsStream* s;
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
            if ((int)(n + len + 1) >= 0x7D0) {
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
    s = (mpsStream*)SENDER->Begin(0x222);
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
    mpsStream* s;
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
    s = (mpsStream*)SENDER->Begin(0x223);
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
    u32 len = strlen(text) + 1;
    SPlayer* p = r->mPlayer;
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


static inline void SendPlayerNotice(Request* r, int msg) {
    HostSendEscaped(r->mPlayer);
    SPlayer* p = r->mPlayer;
    u16 id = p->mId;
    if ((u8)SBC_A35EC(msg)) {
        SEND_ID(id);
        SBC_A3668();
    }
}

// Asks the player and waits for the answer.
static inline int Ask(Request* r, int msg, int result) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    SendPlayerNotice(r, msg);
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return result;
}

int Ask1484F4(Request* r) {
    return Ask(r, 0x233, -3);
}

int Ask148584(Request* r) {
    return Ask(r, 0x234, -3);
}

int Ask148614(Request* r) {
    return Ask(r, 0x235, -3);
}

int Ask1486A4(Request* r) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    SBC_BAB30((int)r->mPlayer, 1);
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return -3;
}

int Ask148700(Request* r) {
    return Ask(r, 0x245, 0);
}

void CancelRequest(Request* r);

void CancelRequest148DEC(void* thread, Request* r) {
    CancelRequest(r);
}

void CancelRequest(Request* r) {
    SendPlayerNotice(r, 0x22E);
    if (gScriptManager != 0) {
        gScriptManager->RemoveWait((void*)CancelRequest148DEC, r);
    }
}

// Resumes the waiting thread with the answer (replaces its top value). The
// answer is taken by value: the original reads it before the pop's store,
// which mwcc only does for an object it knows nothing else points to.
u8 Reply(Request* r, ScriptValue answer) {
    ScriptObj* t = r->mWaiter;
    if (t == 0) {
        return 0;
    }
    if (t->mState != 2) {
        r->mWaiter = 0;
        return 0;
    }
    t->mStack.Pop();
    ScriptObj* w = r->mWaiter;
    w->mStack.Push(answer);
    SBC_C0B08((int)r->mPlayer, (int)r->mWaiter);
    r->mWaiter = 0;
    return 1;
}

void ReplyInt149110(Request* r, int v) {
    Reply(r, ScriptValue::Make((v << 2) | 1));
}

void ReplyInt149414(Request* r, int v) {
    Reply(r, ScriptValue::Make((v << 2) | 1));
}

void ReplyInt1495C4(Request* r, int v) {
    Reply(r, ScriptValue::Make((v << 2) | 1));
}

void ReplyInt149610(Request* r, int v) {
    Reply(r, ScriptValue::Make((v << 2) | 1));
}

void ReplyU814937C(Request* r, int v) {
    Reply(r, ScriptValue::Make(((v << 2) & 0x3FC) | 1));
}

void ReplyU81493C8(Request* r, int v) {
    Reply(r, ScriptValue::Make(((v << 2) & 0x3FC) | 1));
}

void ReplyU16149460(Request* r, int v) {
    Reply(r, ScriptValue::Make(((v << 2) & 0x3FFFC) | 1));
}

void ReplyU161494AC(Request* r, int v) {
    Reply(r, ScriptValue::Make(((v << 2) & 0x3FFFC) | 1));
}

void RequestDone(Request* r) {
    SendPlayerNotice(r, 0x227);
    Reply(r, ScriptValue::Make(-0xB));
}

int AskChoice(Request* r, int choice) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    r->mChoice = choice;
    SendPlayerNotice(r, 0x229);
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return -3;
}

// Sends the player the item flags and waits.
int AskItems(Request* r) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    HostSendEscaped(r->mPlayer);
    SPlayer* p = r->mPlayer;
    u16 id = p->mId;
    u8* flags = gItemFlags; // the original keeps the address in a saved register across the call
    if ((u8)SBC_A35EC(0x246)) {
        SEND_ID(id);
        SEND_DATA(flags, 0xFB);
        SBC_A3668();
    }
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return 0;
}

// Answers with a text (at most 0x40 characters).
void ReplyText(Request* r, int len, const char* text) {
    if (r->mWaiter != 0) {
        if (len >= 0x41) {
            HANG();
        }
        strncpy(r->mText, text, len);
        r->mText[len] = 0;
        SBC_C0B08((int)r->mPlayer, (int)r->mWaiter);
        r->mWaiter = 0;
    }
}

// Answers with a net object's script value (nil: none).
void ReplyObject(Request* r, int id) {
    void* o = SBC_8001983C(gNetObjects, id);
    if (o != 0) {
        Reply(r, ScriptValue::Make(ScriptRawOf((u8*)o + 0x60)));
        return;
    }
    Reply(r, gScriptNil);
}

void ReplyOne(Request* r) {
    Reply(r, ScriptValue::Make(1));
}

void TextDone(Request* r) {
    SendPlayerNotice(r, 0x227);
    ReplyText(r, 0, "");
}

void RequestDropped(Request* r) {
    SendPlayerNotice(r, 0x227);
    r->mWaiter = 0;
}

int Notice148E9C(Request* r, int a, int b, const char* text) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    HostSendEscaped(r->mPlayer);
    u32 len = strlen(text) + 1;
    SPlayer* p = r->mPlayer;
    u16 id = p->mId;
    if ((u8)SBC_A35EC(0x22F)) {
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

int Notice148F98(Request* r, int a, int b) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    HostSendEscaped(r->mPlayer);
    SPlayer* p = r->mPlayer;
    u16 id = p->mId;
    if ((u8)SBC_A35EC(0x230)) {
        SEND_ID(id);
        SEND_S16((s16)a);
        SEND_S16((s16)b);
        SBC_A3668();
    }
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return -3;
}

int Notice148A34(Request* r, int v) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    HostSendEscaped(r->mPlayer);
    SPlayer* p = r->mPlayer;
    u16 id = p->mId;
    if ((u8)SBC_A35EC(0x247)) {
        SEND_ID(id);
        SEND_S8((s8)v);
        SBC_A3668();
    }
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return 0;
}

// Answers with a result and a list of ids.
void ReplyList(Request* r, u8 count, u16* ids, int result) {
    if (Reply(r, ScriptValue::Make((result << 2) | 1))) {
        for (int i = 0; i < count; i++) {
            SetScriptElement(r->mList, i, ScriptValue::Make((ids[i] << 2) | 1));
        }
    }
}

// Answers with a result and objects (kept in the request).
void ReplyObjects(Request* r, u8 count, u16* ids, int result) {
    if (Reply(r, ScriptValue::Make((result << 2) | 1))) {
        r->mCount = count;
        r->mResult = result;
        for (int i = 0; i < count; i++) {
            r->mIds[i] = ids[i];
        }
        for (int j = 0; j < count; j++) {
            u8* o = (u8*)SBC_8001983C(gIdObjects, ids[j]);
            SetScriptElement((ScriptObject*)r->mChoice, j, ScriptValue::Make((*(u16*)(o + 2) << 2) | 1));
        }
    }
}

// The length of a script list (slot 0), as in TechniqueQueries14558C.cpp.
static inline int ScriptCount(ScriptObject* obj) {
    return GetScriptSlot(obj, 0).ToInt();
}

// A message box whose arguments are a script list (count in slot 0, the
// values from +0x1C).
int MessageBoxList(Request* r, u32 a4, u32 a5, int a6, ScriptObject* list) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    return SendMessageBox(r, 0, 0, 0, a4, a5, a6, ScriptCount(list), 0.0f, (ScriptValue*)((u8*)list + 0x1C));
}

int MessageBoxListText(Request* r, u32 a1, u32 a2, const char* text, u32 a4, u32 a5, int a6, ScriptObject* list) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    return SendMessageBox(r, a1, a2, text, a4, a5, a6, ScriptCount(list), 0.0f, (ScriptValue*)((u8*)list + 0x1C));
}

// Sends an object's 0x30-byte record and waits.
int AskRecord(Request* r, void* obj) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    u32 len = *(u32*)((u8*)obj + 0x4C0);
    u8 buf[0x30];
    SBC_22884((u8*)obj + 0x490, buf);
    HostSendEscaped(r->mPlayer);
    SPlayer* p = r->mPlayer;
    u16 id = p->mId;
    if ((u8)SBC_A35EC(0x22A)) {
        SEND_ID(id);
        SEND_U32(len);
        SEND_DATA(buf, len);
        SBC_A3668();
    }
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return -3;
}

// Shows a text without waiting for an answer (cancelled with the thread).
void ShowText(Request* r, int a, int b, const char* text) {
    if (gScriptManager != 0) {
        gScriptManager->AddWait((void*)CancelRequest148DEC, r);
        HostSendEscaped(r->mPlayer);
        u32 len = strlen(text) + 1;
        SPlayer* p = r->mPlayer;
        u16 id = p->mId;
        if ((u8)SBC_A35EC(0x22D)) {
            SEND_ID(id);
            SEND_S16((s16)a);
            SEND_S16((s16)b);
            SEND_U32(len);
            SEND_DATA((void*)text, len);
            SBC_A3668();
        }
    }
}

// Asks with up to 15 (id, value) pairs from a script list; the answers go
// to out.
int AskPairs(Request* r, ScriptObject* list, ScriptObject* out) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    r->mList = out;
    s8 n = ScriptCount(list) / 2;
    s16 ids[15];
    int values[15];
    for (int i = 0; i < n; i++) {
        ids[i] = GetScriptElement(list, i * 2).ToInt();
        values[i] = GetScriptElement(list, i * 2 + 1).ToInt();
    }
    HostSendEscaped(r->mPlayer);
    SPlayer* p = r->mPlayer;
    u16 id = p->mId;
    if ((u8)SBC_A35EC(0x228)) {
        SEND_ID(id);
        SEND_S8(n);
        SEND_DATA(ids, n * 2);
        SEND_DATA(values, n * 4);
        SBC_A3668();
    }
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return -3;
}

#pragma push
#ifdef MODULE_SERVER
#pragma optimization_level 1
#endif
int AskPosition(Request* r, int a, int b, u32 c, u32 d, u32 e) {
    ScriptObj* running = gScriptManager;
    if (r->mWaiter != 0) {
        return 0xFA0A1EFE;
    }
    if (*(u32*)((u8*)r->mPlayer + 0x4EC) == 0) {
        return 0xFA0A1EFE;
    }
    r->mWaiter = running;
    HostSendEscaped(r->mPlayer);
    SPlayer* p = r->mPlayer;
    u16 id = p->mId;
    if ((u8)SBC_A35EC(0x22C)) {
        SEND_ID(id);
        SEND_S16((s16)a);
        SEND_S16((s16)b);
        SEND_U32(c);
        SEND_U32(d);
        SEND_U32(e);
        SBC_A3668();
    }
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return 0xFA0A1EFD;
}
#pragma pop

void TextDone(Request* r);

// Asks for a text (shown with two strings); returns the answer buffer.
char* AskText(Request* r, int a, int b, u32 c, const char* text1, const char* text2, u8 d, f32 wait) {
    r->mText[0] = 0;
    if (!(wait >= 0.0f)) {
        return r->mText;
    }
    ScriptObj* running = gScriptManager;
    if (r->mWaiter != 0) {
        return r->mText;
    }
    if (*(u32*)((u8*)r->mPlayer + 0x4EC) == 0) {
        return r->mText;
    }
    r->mWaiter = running;
    HostSendEscaped(r->mPlayer);
    u32 len1;
    u32 len2 = strlen(text2) + 1;
    len1 = strlen(text1) + 1;
    SPlayer* p = r->mPlayer;
    u16 id = p->mId;
    if ((u8)SBC_A35EC(0x22B)) {
        SEND_ID(id);
        SEND_F32(wait);
        SEND_S16((s16)a);
        SEND_S16((s16)b);
        SEND_U32(c);
        SEND_U32(len1);
        SEND_DATA((void*)text1, len1);
        SEND_U32(len2);
        SEND_DATA((void*)text2, len2);
        SEND_U8(d);
        SBC_A3668();
    }
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)TextDone);
    return r->mText;
}

struct PoolView {
    u8 unk0[4];
    u8* mCells;
    u8 unk8[4];
    int mCellSize;
};

struct PoolIter {
    PoolIter(void* array, int start, int count, int kind);
    void Next();
    void* Get() { return mArray->mCells + mIndex * mArray->mCellSize; }

    PoolView* mArray;
    int unk4;
    int unk8;
    int mEnd;
    int mIndex;
};

#ifdef MODULE_SERVER
#define PLAYER_MAX 0x23
#else
#define PLAYER_MAX 0x12
#endif

// A player as seen here: its team, its name (a virtual; vtable at +0x54) and
// whether it can answer.
struct TeamPlayerBase {
    u8 unk0[0x4C];
    s8 mTeam;
    u8 unk4D[0x54 - 0x4D];
};
// The creature's own vtable follows the base's data, at +0x54.
struct TeamPlayer : TeamPlayerBase {
    virtual void V8();
    virtual void VC();
    virtual const char* Name(); // slot 0x10
    u8 unk58[0x4EC - 0x58];
    int mCanAnswer;
};

// Sends the names of a team's players (at most 7).
int AskTeamMembers(Request* r, int team, int b, int c) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    u8 answers[7];
    char names[7][0xD];
    PoolIter it = PoolIter(gNetObjects, 0, PLAYER_MAX, 0x8011);
    s16 n = 0;
    for (; it.mIndex < it.mEnd; it.Next()) {
        TeamPlayer* p = (TeamPlayer*)it.Get();
        if (team == p->mTeam) {
            strcpy(names[n], p->Name());
            answers[n] = p->mCanAnswer != 0;
            n++;
        }
    }
    if (n > 7) {
        HANG();
    }
    HostSendEscaped(r->mPlayer);
    mpsStream* s = (mpsStream*)SENDER->Begin(0x23F);
    s->WriteS16(r->mPlayer->mId);
    s->WriteS16(n);
    s->WriteS16(c);
    s->WriteS8(b);
    s->WriteS8(team);
    for (int j = 0; j < n; j++) {
        s->WriteData(names[j], 0xD);
        s->WriteS8(answers[j]);
    }
    SENDER->Send();
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return 0;
}

#ifdef MODULE_SERVER
// Server-only requests (the account-player API calls them).
class SCreature;
void* ToAccountPlayer(SCreature* c);
void ShowChase(u8 send, SPlayer* to); // unk_09E528
// Sends the god's log to a player (unk_09D27C).
class SAccountPlayer;
struct GodLogSender {
    void Start(SAccountPlayer* player);
    void Tick();
    u8 unk0[8];
};
extern GodLogSender gGodLogSender;
extern "C" {
}

void NilDone(Request* r);

int ServerAskDCE9C(Request* r) {
    if (BeginRequest(r) != 0) {
        return 0;
    }
    ShowChase(1, r->mPlayer);
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)NilDone);
    return 0;
}

int ServerAskDD7EC(Request* r) {
    int err = BeginRequest(r);
    if (err != 0) {
        return err;
    }
    gGodLogSender.Start((SAccountPlayer*)ToAccountPlayer((SCreature*)r->mPlayer));
    SBC_C0AAC((int)r->mPlayer, (int)r->mWaiter, (int)RequestDone);
    return -3;
}

void NilDone(Request* r) {
    SendPlayerNotice(r, 0x227);
    Reply(r, gScriptNil);
}
#endif

// The script VM's thread (alone unk_11A5D0, server unk_0AE828): a bytecode
// interpreter. A thread has a value stack, a frame, a program counter and
// a run state; Step decodes one opcode's arguments by its type string and
// calls its handler through a member-function table. gScriptManager is the
// run record: the running thread, a running flag and the jump buffer that
// script errors longjmp to. Names are placeholders.
// NONMATCHING (draft): opcodes 48+ and the call machinery (CallMember,
// CallLocal, CallClass, Increment, Print, Unwind, ScriptCallAll,
// ScriptObjStop) are not written yet. Step addresses its three tables from
// one base (the start of this file's .data), which our compile doesn't
// reproduce from separate statics; the value-temporary forms of the store
// opcodes are still off.
#include "types.h"

extern "C" {
void* memcpy(void* dst, const void* src, unsigned long n);
int __setjmp(long* env);
}
typedef long jmp_buf[100];

struct ScriptValue {
    ScriptValue() { mRaw = -1; }

    int mRaw;

    static ScriptValue Make(int raw);
    int ToInt() const;
    int Tag() const { return mRaw & 3; }
};
extern ScriptValue gScriptNil;

struct ScriptObject;
struct ScriptInstance;
class ScriptClass;
void* ScriptValueText(ScriptValue* v);
ScriptValue GetScriptSlot(ScriptObject* obj, int index);
ScriptValue GetScriptElement(ScriptObject* obj, int index);
void SetScriptSlot(ScriptObject* obj, int index, ScriptValue value);
void SetScriptElement(ScriptObject* obj, int index, ScriptValue value);
int ScriptRawOf(void* p);
int ScriptValueIsTrue(ScriptValue* v);
const char* ScriptName(void* context, u32 id);

// A native builtin (ScriptBuiltins120990.cpp).
struct ScriptBuiltinEntry {
    ScriptValue (*mFunc)(int argc, ScriptValue* argv);
    void* unk4;
};
extern ScriptBuiltinEntry gScriptBuiltins[];
ScriptObject* GetScriptObject(void* id);
ScriptObject* CheckScriptZero(ScriptValue* v);
void* WorldLookup(void* id);
void* HostWorld149FEC(void* self); // alone 0x149FEC
int ScriptGlobalSet(int a, int b, ScriptValue* v);        // alone 0x1472D8
ScriptValue ScriptGlobalGet(int a, int b);                // alone 0x1474AC

struct ThreadClock {
    u8 unk0[0x4D8];
    int mFrameTicks;
    u8 unk4DC[0x540 - 0x4DC];
    u8 mStrings[1];
};

class ScriptStack {
public:
    enum { SIZE = 0x60 };

    ScriptStack();
    void Add();
    void Sub();
    void Mul();
    void Div();
    void Neg();
    void Greater();
    void Less();
    void GreaterEqual();
    void LessEqual();
    void Equal(void* context);
    void NotEqual(void* context);
    void And();
    void Or();
    void Not();
    void Rotate(int n);
    void Swap();
    ScriptValue* At(int i);
    ScriptValue Peek(int depth);
    void Set(int i, ScriptValue v);

    void Push(ScriptValue v) {
        if ((u32)mTop >= SIZE) {
            while (true) {
            }
        }
        mStack[mTop++] = v;
    }
    ScriptValue Pop() {
        if (mTop <= 0) {
            while (true) {
            }
        }
        return mStack[--mTop];
    }

    /* 0x000 */ ScriptValue mStack[SIZE];
    /* 0x180 */ int mTop;
};

class AmeThreadArray {
public:
    void* Alloc(u32 size);
    int IdOf(void* p);

    /* 0x0000 */ u8 unk0[0x9224];
    /* 0x9224 */ void* mB;
    /* 0x9228 */ ThreadClock* mA;
};

struct ScriptFrame {
    ScriptInstance* mSelf;
    int mFrame;
    int mArgCount;
    u8* mPc;
};

struct ScriptWait {
    void* mA;
    void* mB;
};

class ScriptObj {
public:
    static void* operator new(unsigned long size, AmeThreadArray* array);
    ScriptObj(AmeThreadArray* array, const char* name, ScriptClass* cls, u8* code, ScriptValue* args, int argc);
    ScriptObj(AmeThreadArray* array, const char* name, ScriptInstance* self, u8* code, ScriptValue* args, int argc);
    void Init(AmeThreadArray* array, const char* name, ScriptInstance* self, u8* code, ScriptValue* args, int argc);
    int Read16();
    int Read32();
    int ReadArg(char type);
    void AddWait(void* a, void* b);
    void WaitNop();
    void RemoveWait(void* a, void* b);
    void Run();
    void Suspend();
    void Sleep(f32 seconds);
    int Step();
    int OpNop();
    int OpPushZero(int* args);
    int OpPushOne(int* args);
    int OpPushByte(int* args);
    int OpPushRaw(int* args);
    int OpDup(int* args);
    int OpOver(int* args);
    int OpSwap(int* args);
    int OpPushNils(int* args);
    int OpStoreArg(int* args);
    int OpLoadArg(int* args);
    int OpStoreLocal(int* args);
    int OpLoadLocal(int* args);
    int OpLoadLocalAt(int* args);
    int OpPushArgCount(int* args);
    int OpStoreSlot(int* args);
    int OpLoadSlot(int* args);
    int OpPushSelf(int* args);
    int OpStoreGlobal(int* args);
    int OpLoadGlobal(int* args);
    int OpStoreElement(int* args);
    int OpLoadElement(int* args);
    int OpIncSlot(int* args);
    int OpIncLocal(int* args);
    int OpIncArg(int* args);
    int OpDrop(int* args);
    int OpAdd(int* args);
    int OpSub(int* args);
    int OpMul(int* args);
    int OpDiv(int* args);
    int OpNeg(int* args);
    int OpGreater(int* args);
    int OpLess(int* args);
    int OpGreaterEqual(int* args);
    int OpLessEqual(int* args);
    int OpEqual(int* args);
    int OpNotEqual(int* args);
    int OpAnd(int* args);
    int OpOr(int* args);
    int OpNot(int* args);
    int OpJump(int* args);
    int OpJumpIfTrue(int* args);
    int OpJumpIfFalse(int* args);
    int OpCallSelf(int* args);
    int OpCallSelfLocal(int* args);
    int OpCallClass(int* args);
    int OpCallObject(int* args);
    int OpCallObjectRotated(int* args);
    int OpCallBuiltin(int* args);
    int OpPrint(int* args);
    int OpReturn(int* args);
    void Increment(ScriptValue v);                             // alone 0x11CD60
    void CallMember(ScriptInstance* self, int name, s8 argc);  // alone 0x11CB5C
    void CallLocal(ScriptInstance* self, int name, s8 argc);   // alone 0x11CC64
    void CallClass(int cls, int name, s8 argc);                // alone 0x11CA34
    int PopArgCount();                                         // alone 0x11C9C0
    void Print(int n);                                         // alone 0x11D028
    void Unwind(int a);

    ScriptValue PopValue() {
        ScriptValue v = mStack.Pop();
        if ((u32)v.mRaw == 0xFFFFFFFB) {
            while (true) {
            }
        }
        return v;
    }
    ScriptValue PopObject() {
        ScriptValue v = mStack.Pop();
        if (v.Tag() != 0) {
            while (true) {
            }
        }
        return v;
    }
    ScriptValue PopInt() {
        ScriptValue v = mStack.Pop();
        if (v.Tag() != 1) {
            while (true) {
            }
        }
        return v;
    }

    /* 0x000 */ AmeThreadArray* mArray;
    /* 0x004 */ int mId;
    /* 0x008 */ void* mStrings;
    /* 0x00C */ ScriptStack mStack;
    /* 0x190 */ ScriptInstance* mSelf;
    /* 0x194 */ int mFrame;
    /* 0x198 */ int mArgCount;
    /* 0x19C */ u8* mPc;
    /* 0x1A0 */ ScriptFrame mFrames[10];
    /* 0x240 */ int mDepth;
    /* 0x244 */ int mState;
    /* 0x248 */ u8 mPending;
    /* 0x24C */ int mWait;
    /* 0x250 */ ScriptWait mWaits[4];
    /* 0x270 */ u8 m270;
    /* 0x271 */ u8 unk271[0x370 - 0x271];
    /* 0x370 */ int m370;
    /* 0x374 */ const char* mName;
};

// The running thread and the jump buffer script errors return to.
struct ScriptRunState {
    ScriptObj* mCurrent;
    u8 mRunning;
    jmp_buf mJump;
    int unk198;
};
ScriptRunState gScriptManager;

void ScriptObjStop(ScriptObj* obj);

void* ScriptObj::operator new(unsigned long size, AmeThreadArray* array) {
    void* p = array->Alloc(size);
    if (p == 0) {
        while (true) {
        }
    }
    return p;
}

ScriptObj::ScriptObj(AmeThreadArray* array, const char* name, ScriptClass* cls, u8* code, ScriptValue* args, int argc) {
    mDepth = 0;
    Init(array, name, 0, code, args, argc);
}

ScriptObj::ScriptObj(AmeThreadArray* array, const char* name, ScriptInstance* self, u8* code, ScriptValue* args, int argc) {
    mDepth = 0;
    if (self == 0) {
        while (true) {
        }
    }
    Init(array, name, self, code, args, argc);
}

void ScriptObj::Init(AmeThreadArray* array, const char* name, ScriptInstance* self, u8* code, ScriptValue* args, int argc) {
    mArray = array;
    mName = name;
    mStrings = array->mA->mStrings;
    mId = mArray->IdOf(this);
    mStack.mTop = 0;
    for (int i = 0; i < argc; i++) {
        mStack.Push(args[i]);
    }
    mSelf = self;
    mFrame = 0;
    mPc = code;
    mArgCount = argc;
    mDepth = 0;
    mState = 0;
    mPending = 1;
    mWait = 0;
    for (int i = 0; i < 4; i++) {
        mWaits[i].mB = 0;
        mWaits[i].mA = 0;
    }
    m270 = 0;
    m370 = 0;
}

int ScriptObj::Read16() {
    u8 hi = *mPc++;
    return (hi << 8) | *mPc++;
}

int ScriptObj::Read32() {
    u8 b0 = *mPc++;
    u8 b1 = *mPc++;
    u8 b2 = *mPc++;
    return (b0 << 24) | (b1 << 16) | (b2 << 8) | *mPc++;
}

int ScriptObj::ReadArg(char type) {
    switch (type) {
    case 'b':
        return *mPc++;
    case 's':
        return Read16();
    default:
        return Read32();
    }
}

// Other units pass the running thread as a ScriptManager*.
struct ScriptManager {
    AmeThreadArray* mArray;
};

void* ScriptCall11A8EC(ScriptManager* mgr) {
    return mgr->mArray->mB;
}

void ScriptObj::AddWait(void* a, void* b) {
    if (a == 0) {
        while (true) {
        }
    }
    for (int i = 0; i < 4; i++) {
        ScriptWait* w = &mWaits[i];
        if (w->mA == 0) {
            w->mA = a;
            w->mB = b;
            return;
        }
    }
    while (true) {
    }
}

void ScriptObj::WaitNop() {}

void ScriptObj::RemoveWait(void* a, void* b) {
    if (a == 0) {
        while (true) {
        }
    }
    for (int i = 0; i < 4; i++) {
        ScriptWait* w = &mWaits[i];
        if (w->mA == a && w->mB == b) {
            w->mA = 0;
            w->mB = 0;
            return;
        }
    }
}

static inline ScriptInstance* CurrentSelf() {
    ScriptObj* t = gScriptManager.mCurrent;
    if (t == 0) {
        while (true) {
        }
    }
    return t->mSelf;
}

ScriptInstance* ScriptCurrentSelf() {
    return CurrentSelf();
}

ScriptObject* CurrentScriptArray() {
    return GetScriptObject(ScriptCurrentSelf());
}

ScriptObject* CurrentObjArray() {
    return CheckScriptZero((ScriptValue*)ScriptCurrentSelf());
}

void* HostWorld1426Get() {
    return HostWorld149FEC(ScriptCurrentSelf());
}

struct SelfKind {
    int mKind;
    u8 unk4[0x98 - 4];
    void* m98;
};

void* CurrentWorld13C() {
    SelfKind* self = (SelfKind*)ScriptCurrentSelf();
    if (self->mKind != 4) {
        while (true) {
        }
    }
    return WorldLookup(self);
}

void* CurrentSelf98() {
    SelfKind* self = (SelfKind*)ScriptCurrentSelf();
    if (self->mKind != 5) {
        while (true) {
        }
    }
    return self->m98;
}

ScriptValue ScriptObjValue(ScriptObj* t, int untilReturn) {
    ScriptObj* saved = gScriptManager.mCurrent;
    jmp_buf savedJump;
    memcpy(savedJump, gScriptManager.mJump, sizeof(jmp_buf));
    int depth = t->mDepth;
    u8 savedRunning = gScriptManager.mRunning;
    if (depth < 1) {
        untilReturn = 0;
    }
    ScriptValue result;
    gScriptManager.mCurrent = t;
    gScriptManager.mRunning = 1;
    if (__setjmp(gScriptManager.mJump) != 0) {
        result = gScriptNil;
    } else {
        int r;
        while (true) {
            r = t->Step();
            if (r == 3) {
                break;
            }
            if (r == 5) {
                break;
            }
            if (r != 0) {
                while (true) {
                }
            }
            if ((u8)untilReturn && t->mDepth < depth) {
                break;
            }
        }
        if (r == 5) {
            result = gScriptNil;
        } else {
            result = t->mStack.Pop();
        }
    }
    gScriptManager.mRunning = savedRunning;
    memcpy(gScriptManager.mJump, savedJump, sizeof(jmp_buf));
    gScriptManager.mCurrent = saved;
    if (!(u8)untilReturn) {
        t->Unwind(0);
        t->mState = 3;
        ScriptObjStop(t);
    }
    return result;
}

void ScriptObj::Run() {
    if (mState == 1) {
        if (mWait > 0) {
            mWait -= mArray->mA->mFrameTicks;
        }
        if (mWait <= 0) {
            mState = 0;
        }
    }
    if (mState == 0) {
        gScriptManager.mCurrent = this;
        gScriptManager.mRunning = 1;
        if (__setjmp(gScriptManager.mJump) != 0) {
            gScriptManager.mCurrent = 0;
            gScriptManager.mRunning = 0;
            ScriptObjStop(this);
            return;
        }
        int r;
        do {
            r = Step();
        } while (r == 0);
        gScriptManager.mCurrent = 0;
        gScriptManager.mRunning = 0;
        if (r == 3) {
            Unwind(0);
            mState = 3;
            ScriptObjStop(this);
        } else if (r == 4) {
            ScriptObjStop(this);
            return;
        } else {
            mState = r;
        }
    }
    mPending = 0;
}

void ScriptObj::Suspend() {
    mWait = 1;
    mState = 1;
}

void ScriptObj::Sleep(f32 seconds) {
    mWait = (int)(60.0f * seconds);
    mState = 1;
}

void ScriptObjStart(ScriptObj* obj) {
    if (obj->mState == 2) {
        obj->mState = 0;
        obj->mPending = 1;
    }
}

typedef int (ScriptObj::*OpHandler)(int* args);

#define OP_COUNT 0x3F

static u8 sOpArgCount[0x40] = {
    0, 1, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 1, 1, 0, 2, 2, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 3, 2, 2, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
};
static const char* sOpArgTypes[OP_COUNT] = {
    "0", "v", "0", "0", "0", "b", "b", "b", "b", "b", "0", "0", "b", "b", "0", "bs",
    "bs", "0", "0", "b", "b", "b", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0",
    "0", "0", "0", "0", "0", "i", "i", "i", "ib", "ib", "iib", "ib", "ib", "ib", "b", "0",
    "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "b",
};
static OpHandler sOpHandlers[OP_COUNT];

int ScriptObj::Step() {
    u8 op = *mPc++;
    if (op >= 0x3F) {
        while (true) {
        }
    }
    int args[4];
    for (int i = 0; i < sOpArgCount[op]; i++) {
        args[i] = ReadArg(sOpArgTypes[op][i]);
    }
    return (this->*sOpHandlers[op])(args);
}

int ScriptObj::OpNop() {
    return 0;
}

int ScriptObj::OpPushZero(int* args) {
    mStack.Push(ScriptValue::Make(1));
    return 0;
}

int ScriptObj::OpPushOne(int* args) {
    mStack.Push(ScriptValue::Make(5));
    return 0;
}

int ScriptObj::OpPushByte(int* args) {
    mStack.Push(ScriptValue::Make(((s8)args[0] << 2) | 1));
    return 0;
}

int ScriptObj::OpPushRaw(int* args) {
    mStack.Push(ScriptValue::Make(args[0]));
    return 0;
}

int ScriptObj::OpDup(int* args) {
    mStack.Push(mStack.Peek(0));
    return 0;
}

int ScriptObj::OpOver(int* args) {
    mStack.Push(mStack.Peek(1));
    return 0;
}

int ScriptObj::OpSwap(int* args) {
    mStack.Swap();
    return 0;
}

int ScriptObj::OpPushNils(int* args) {
    int n = args[0];
    ScriptValue nil = ScriptValue::Make(0);
    for (int i = 0; i < n; i++) {
        mStack.Push(nil);
    }
    return 0;
}

int ScriptObj::OpStoreArg(int* args) {
    ScriptValue v;
    v = mStack.Pop();
    if ((u32)v.mRaw == 0xFFFFFFFB) {
        while (true) {
        }
    }
    mStack.Set(mFrame + (mArgCount + args[0]), v);
    return 0;
}

int ScriptObj::OpLoadArg(int* args) {
    ScriptValue v = *mStack.At(mFrame + (mArgCount + args[0]));
    mStack.Push(v);
    return 0;
}

int ScriptObj::OpStoreLocal(int* args) {
    ScriptValue v;
    v = mStack.Pop();
    if ((u32)v.mRaw == 0xFFFFFFFB) {
        while (true) {
        }
    }
    mStack.Set(mFrame + args[0], v);
    return 0;
}

int ScriptObj::OpLoadLocal(int* args) {
    ScriptValue v = *mStack.At(mFrame + args[0]);
    mStack.Push(v);
    return 0;
}

int ScriptObj::OpLoadLocalAt(int* args) {
    ScriptValue i = PopInt();
    mStack.Push(*mStack.At(mFrame + i.ToInt()));
    return 0;
}

int ScriptObj::OpPushArgCount(int* args) {
    ScriptValue v = ScriptValue::Make((mArgCount << 2) | 1);
    mStack.Push(v);
    return 0;
}

int ScriptObj::OpStoreSlot(int* args) {
    ScriptValue v;
    v = mStack.Pop();
    if ((u32)v.mRaw == 0xFFFFFFFB) {
        while (true) {
        }
    }
    SetScriptSlot((ScriptObject*)mSelf, args[0], v);
    return 0;
}

int ScriptObj::OpLoadSlot(int* args) {
    mStack.Push(GetScriptSlot((ScriptObject*)mSelf, args[0]));
    return 0;
}

int ScriptObj::OpPushSelf(int* args) {
    mStack.Push(ScriptValue::Make(ScriptRawOf(ScriptCurrentSelf())));
    return 0;
}

int ScriptObj::OpStoreGlobal(int* args) {
    ScriptValue v;
    v = mStack.Pop();
    if ((u32)v.mRaw == 0xFFFFFFFB) {
        while (true) {
        }
    }
    ScriptGlobalSet(args[0], args[1], &v);
    return 0;
}

int ScriptObj::OpLoadGlobal(int* args) {
    mStack.Push(ScriptGlobalGet(args[0], args[1]));
    return 0;
}

int ScriptObj::OpStoreElement(int* args) {
    ScriptValue v = PopValue();
    ScriptValue obj = PopObject();
    ScriptValue i = PopInt();
    SetScriptElement((ScriptObject*)ScriptValueText(&obj), i.ToInt(), v);
    return 0;
}

int ScriptObj::OpLoadElement(int* args) {
    ScriptValue obj = PopObject();
    ScriptValue i = PopInt();
    mStack.Push(GetScriptElement((ScriptObject*)ScriptValueText(&obj), i.ToInt()));
    return 0;
}

int ScriptObj::OpIncSlot(int* args) {
    Increment(GetScriptSlot((ScriptObject*)mSelf, args[0]));
    return 0;
}

int ScriptObj::OpIncLocal(int* args) {
    Increment(*mStack.At(mFrame + args[0]));
    return 0;
}

int ScriptObj::OpIncArg(int* args) {
    Increment(*mStack.At(mFrame + (mArgCount + args[0])));
    return 0;
}

int ScriptObj::OpDrop(int* args) {
    if (mStack.mTop <= 0) {
        while (true) {
        }
    }
    mStack.mTop--;
    return 0;
}

#define STACK_OP(name, call)            \
    int ScriptObj::name(int* args) {    \
        mStack.call;                    \
        return 0;                       \
    }

STACK_OP(OpAdd, Add())
STACK_OP(OpSub, Sub())
STACK_OP(OpMul, Mul())
STACK_OP(OpDiv, Div())
STACK_OP(OpNeg, Neg())
STACK_OP(OpGreater, Greater())
STACK_OP(OpLess, Less())
STACK_OP(OpGreaterEqual, GreaterEqual())
STACK_OP(OpLessEqual, LessEqual())
STACK_OP(OpEqual, Equal(mStrings))
STACK_OP(OpNotEqual, NotEqual(mStrings))
STACK_OP(OpAnd, And())
STACK_OP(OpOr, Or())
STACK_OP(OpNot, Not())

int ScriptObj::OpJump(int* args) {
    mPc += args[0];
    return 0;
}

int ScriptObj::OpJumpIfTrue(int* args) {
    ScriptValue v;
    v = mStack.Pop();
    if (ScriptValueIsTrue(&v)) {
        mPc += args[0];
    }
    return 0;
}

int ScriptObj::OpJumpIfFalse(int* args) {
    ScriptValue v;
    v = mStack.Pop();
    if (!ScriptValueIsTrue(&v)) {
        mPc += args[0];
    }
    return 0;
}

int ScriptObj::OpCallSelf(int* args) {
    CallMember(mSelf, args[0], args[1]);
    return 0;
}

int ScriptObj::OpCallSelfLocal(int* args) {
    CallLocal(mSelf, args[0], args[1]);
    return 0;
}

int ScriptObj::OpCallClass(int* args) {
    CallClass(args[0], args[1], args[2]);
    return 0;
}

int ScriptObj::OpCallObject(int* args) {
    ScriptValue v;
    v = mStack.Pop();
    if (v.Tag() != 0) {
        ScriptName(mStrings, args[0]);
        while (true) {
        }
    }
    CallMember((ScriptInstance*)ScriptValueText(&v), args[0], args[1]);
    return 0;
}

int ScriptObj::OpCallObjectRotated(int* args) {
    mStack.Rotate(args[1] + 1);
    ScriptValue v;
    v = mStack.Pop();
    if (v.Tag() != 0) {
        ScriptName(mStrings, args[0]);
        while (true) {
        }
    }
    CallMember((ScriptInstance*)ScriptValueText(&v), args[0], args[1]);
    return 0;
}

int ScriptObj::OpCallBuiltin(int* args) {
    int id = args[0];
    int n = (s8)args[1];
    if (n == -1) {
        n = PopArgCount();
    }
    ScriptValue argv[30];
    if (n >= 30) {
        while (true) {
        }
    }
    for (int i = n - 1; i >= 0; i--) {
        argv[i] = mStack.Pop();
    }
    mStack.Push(gScriptBuiltins[id].mFunc(n, argv));
    return mState;
}

int ScriptObj::OpPrint(int* args) {
    Print(args[0]);
    return 0;
}

int ScriptObj::OpReturn(int* args) {
    ScriptValue result = mStack.Pop();
    mStack.mTop -= mStack.mTop - mFrame;
    mStack.Push(result);
    if (mDepth > 0) {
        ScriptFrame* f = &mFrames[--mDepth];
        mSelf = f->mSelf;
        mFrame = f->mFrame;
        mArgCount = f->mArgCount;
        mPc = f->mPc;
        return 0;
    }
    if (mStack.mTop != 1) {
        while (true) {
        }
    }
    if (mFrame != 0) {
        while (true) {
        }
    }
    return 3;
}

// The script VM's value stack and its operators (alone ScriptStack11F16C, server
// ScriptStack11F16C). Binary operators pop two values and leave the result in
// the lower slot; on a type mismatch they report an error (the report is
// empty in this build). Names are placeholders.
#include "types.h"

extern "C" int strcmp(const char* a, const char* b);

struct ScriptValue {
    ScriptValue() { mRaw = -1; }

    int mRaw;

    static ScriptValue Make(int raw);
    int ToInt() const;
    f32 ToFloat() const;
    int Tag() const { return mRaw & 3; }
    bool IsNil() const { return (u32)mRaw == 0xFFFFFFFF; }
};
extern ScriptValue gScriptOne;
extern ScriptValue gScriptZero;
void* ScriptValueText(ScriptValue* v);
const char* ScriptValueString(const ScriptValue* v, void* context);
int ScriptFloatRaw(f32 f);

// "<op> 演算子がデータの型の不一致で実行できません": the <op> operator can't run
// because the data types don't match.
#define TYPE_ERROR(op)                                                          \
    op " \211\211\216Z\216q\202\252\203f\201[\203^\202\314\214^\202\314\225s" \
       "\210\352\222v\202\305\216\300\215s\202\305\202\253\202\334\202\271\202\361"

enum {
    TYPE_NONE = -1,
    TYPE_OBJECT = 0,
    TYPE_INT = 1,
    TYPE_FLOAT = 2,
    TYPE_STRING = 3,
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
    ScriptValue* At(int i);
    void Set(int i, const ScriptValue& v);
    int CommonType(ScriptValue* a, ScriptValue* b);
    void Swap();
    void Rotate(int n);
    void Error(const char* message);

    /* 0x000 */ ScriptValue mStack[SIZE];
    /* 0x180 */ int mTop;
};

ScriptStack::ScriptStack() : mTop(0) {
    mTop = 0;
}

void ScriptStack::Add() {
    ScriptValue* a = &mStack[mTop - 2];
    ScriptValue* b = &mStack[mTop - 1];
    switch (CommonType(a, b)) {
    case TYPE_INT:
        mStack[mTop - 2] = ScriptValue::Make(((a->ToInt() + b->ToInt()) << 2) | 1);
        break;
    case TYPE_FLOAT:
        mStack[mTop - 2] = ScriptValue::Make(ScriptFloatRaw(a->ToFloat() + b->ToFloat()));
        break;
    default:
        Error(TYPE_ERROR("+"));
        break;
    }
    mTop--;
}

void ScriptStack::Sub() {
    ScriptValue* a = &mStack[mTop - 2];
    ScriptValue* b = &mStack[mTop - 1];
    switch (CommonType(a, b)) {
    case TYPE_INT:
        mStack[mTop - 2] = ScriptValue::Make(((a->ToInt() - b->ToInt()) << 2) | 1);
        break;
    case TYPE_FLOAT:
        mStack[mTop - 2] = ScriptValue::Make(ScriptFloatRaw(a->ToFloat() - b->ToFloat()));
        break;
    default:
        Error(TYPE_ERROR("-"));
        break;
    }
    mTop--;
}

void ScriptStack::Mul() {
    ScriptValue* a = &mStack[mTop - 2];
    ScriptValue* b = &mStack[mTop - 1];
    switch (CommonType(a, b)) {
    case TYPE_INT:
        mStack[mTop - 2] = ScriptValue::Make(((a->ToInt() * b->ToInt()) << 2) | 1);
        break;
    case TYPE_FLOAT:
        mStack[mTop - 2] = ScriptValue::Make(ScriptFloatRaw(a->ToFloat() * b->ToFloat()));
        break;
    default:
        Error(TYPE_ERROR("*"));
        break;
    }
    mTop--;
}

// Division is always done in floats.
void ScriptStack::Div() {
    ScriptValue* a = &mStack[mTop - 2];
    ScriptValue* b = &mStack[mTop - 1];
    switch (CommonType(a, b)) {
    case TYPE_INT:
    case TYPE_FLOAT:
        mStack[mTop - 2] = ScriptValue::Make(ScriptFloatRaw(a->ToFloat() / b->ToFloat()));
        break;
    default:
        Error(TYPE_ERROR("/"));
        break;
    }
    mTop--;
}

void ScriptStack::Neg() {
    ScriptValue* a = &mStack[mTop - 1];
    switch (a->Tag()) {
    case TYPE_INT:
        mStack[mTop - 1] = ScriptValue::Make((-a->ToInt() << 2) | 1);
        break;
    case TYPE_FLOAT:
        mStack[mTop - 1] = ScriptValue::Make(ScriptFloatRaw(-a->ToFloat()));
        break;
    default:
        Error(TYPE_ERROR("\222P\215\200 -"));
        break;
    }
}

#define COMPARE(name, op, text)                                                       \
    void ScriptStack::name() {                                                        \
        ScriptValue* a = &mStack[mTop - 2];                                           \
        ScriptValue* b = &mStack[mTop - 1];                                           \
        switch (CommonType(a, b)) {                                                   \
        case TYPE_INT:                                                                \
            mStack[mTop - 2] = ScriptValue::Make(((a->ToInt() op b->ToInt()) << 2) | 1);     \
            break;                                                                    \
        case TYPE_FLOAT:                                                              \
            mStack[mTop - 2] = ScriptValue::Make(((a->ToFloat() op b->ToFloat()) << 2) | 1); \
            break;                                                                    \
        default:                                                                      \
            Error(TYPE_ERROR(text));                                                  \
            break;                                                                    \
        }                                                                             \
        mTop--;                                                                       \
    }

COMPARE(Greater, >, ">")
COMPARE(Less, <, "<")
COMPARE(GreaterEqual, >=, ">=")
COMPARE(LessEqual, <=, "<=")

void ScriptStack::Equal(void* context) {
    ScriptValue* a = &mStack[mTop - 2];
    ScriptValue* b = &mStack[mTop - 1];
    switch (CommonType(a, b)) {
    case TYPE_INT:
        mStack[mTop - 2] = ScriptValue::Make(((a->ToInt() == b->ToInt()) << 2) | 1);
        break;
    case TYPE_FLOAT:
        mStack[mTop - 2] = ScriptValue::Make(((a->ToFloat() == b->ToFloat()) << 2) | 1);
        break;
    case TYPE_OBJECT:
        mStack[mTop - 2] = ScriptValue::Make(((ScriptValueText(a) == ScriptValueText(b)) << 2) | 1);
        break;
    case TYPE_STRING: {
        const char* sa = ScriptValueString(a, context);
        const char* sb = ScriptValueString(b, context);
        if (sa == sb) {
            mStack[mTop - 2] = gScriptOne;
        } else if (strcmp(sa, sb) == 0) {
            mStack[mTop - 2] = gScriptOne;
        } else {
            mStack[mTop - 2] = gScriptZero;
        }
        break;
    }
    default:
        if (a->IsNil() || b->IsNil()) {
            if (a->IsNil() && b->IsNil()) {
                mStack[mTop - 2] = gScriptOne;
            } else {
                mStack[mTop - 2] = gScriptZero;
            }
        } else {
            Error(TYPE_ERROR("=="));
        }
        break;
    }
    mTop--;
}

void ScriptStack::NotEqual(void* context) {
    ScriptValue* a = &mStack[mTop - 2];
    ScriptValue* b = &mStack[mTop - 1];
    switch (CommonType(a, b)) {
    case TYPE_INT:
        mStack[mTop - 2] = ScriptValue::Make(((a->ToInt() != b->ToInt()) << 2) | 1);
        break;
    case TYPE_FLOAT:
        mStack[mTop - 2] = ScriptValue::Make(((a->ToFloat() != b->ToFloat()) << 2) | 1);
        break;
    case TYPE_OBJECT:
        mStack[mTop - 2] = ScriptValue::Make(((ScriptValueText(a) != ScriptValueText(b)) << 2) | 1);
        break;
    case TYPE_STRING: {
        const char* sa = ScriptValueString(a, context);
        const char* sb = ScriptValueString(b, context);
        if (sa == sb) {
            mStack[mTop - 2] = gScriptZero;
        } else if (strcmp(sa, sb) == 0) {
            mStack[mTop - 2] = gScriptZero;
        } else {
            mStack[mTop - 2] = gScriptOne;
        }
        break;
    }
    default:
        if (a->IsNil() || b->IsNil()) {
            if (a->IsNil() && b->IsNil()) {
                mStack[mTop - 2] = gScriptZero;
            } else {
                mStack[mTop - 2] = gScriptOne;
            }
        } else {
            Error(TYPE_ERROR("!="));
        }
        break;
    }
    mTop--;
}

void ScriptStack::And() {
    ScriptValue* a = &mStack[mTop - 2];
    ScriptValue* b = &mStack[mTop - 1];
    switch (CommonType(a, b)) {
    case TYPE_INT: {
        u8 r = 0;
        if (a->ToInt() != 0 && b->ToInt() != 0) {
            r = 1;
        }
        mStack[mTop - 2] = ScriptValue::Make((r << 2) | 1);
        break;
    }
    default:
        Error(TYPE_ERROR("&&"));
        break;
    }
    mTop--;
}

void ScriptStack::Or() {
    ScriptValue* a = &mStack[mTop - 2];
    ScriptValue* b = &mStack[mTop - 1];
    switch (CommonType(a, b)) {
    case TYPE_INT: {
        u8 r = 0;
        if (a->ToInt() != 0 || b->ToInt() != 0) {
            r = 1;
        }
        mStack[mTop - 2] = ScriptValue::Make((r << 2) | 1);
        break;
    }
    default:
        Error(TYPE_ERROR("||"));
        break;
    }
    mTop--;
}

void ScriptStack::Not() {
    ScriptValue* a = &mStack[mTop - 1];
    switch (a->Tag()) {
    case TYPE_INT:
        mStack[mTop - 1] = ScriptValue::Make(((a->ToInt() == 0) << 2) | 1);
        break;
    default:
        Error(TYPE_ERROR("!"));
        break;
    }
}

ScriptValue* ScriptStack::At(int i) {
    return &mStack[i];
}

void ScriptStack::Set(int i, const ScriptValue& v) {
    mStack[i] = v;
}

int ScriptStack::CommonType(ScriptValue* a, ScriptValue* b) {
    int ra = a->mRaw;
    int rb = b->mRaw;
    int ta = ra & 3;
    int tb = rb & 3;
    if (a->IsNil() || b->IsNil()) {
        return TYPE_NONE;
    }
    if (ta == TYPE_OBJECT && tb == TYPE_OBJECT) {
        return TYPE_OBJECT;
    }
    if (ta == TYPE_STRING && tb == TYPE_STRING) {
        return TYPE_STRING;
    }
    if (ta == TYPE_OBJECT || tb == TYPE_OBJECT || ta == TYPE_STRING || tb == TYPE_STRING) {
        return TYPE_NONE;
    }
    if (ta == TYPE_FLOAT || tb == TYPE_FLOAT) {
        return TYPE_FLOAT;
    }
    return TYPE_INT;
}

void ScriptStack::Swap() {
    ScriptValue t = mStack[mTop - 2];
    mStack[mTop - 2] = mStack[mTop - 1];
    mStack[mTop - 1] = t;
}

// Moves the value n slots down to the top, shifting the ones above it down.
void ScriptStack::Rotate(int n) {
    if (n <= 1) {
        return;
    }
    ScriptValue t = mStack[mTop - n];
    while (--n > 0) {
        mStack[mTop - n - 1] = mStack[mTop - n];
    }
    mStack[mTop - 1] = t;
}

void ScriptStack::Error(const char* message) {}

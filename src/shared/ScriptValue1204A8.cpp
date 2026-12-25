// The script VM's value type (alone ScriptValue1204A8, server ScriptValue1204A8). A value
// is one word whose low two bits tag it:
//   1: an integer, (n << 2) | 1
//   2: a float, its bits with the low two cleared
//   3: a string: a text pointer, or a string ID (id << 2) below 0x500000
//   0: an object pointer
// -1 is nil and -5 an empty value. Names are placeholders.
#include "types.h"

extern "C" {
char* strcat(char* dst, const char* src);
char* strcpy(char* dst, const char* src);
unsigned long strlen(const char* s);
int sprintf(char* out, const char* format, ...);
void FormatFullWidthNumber(int value, char* out); // writes a decimal number (main.dol)
}

class ScriptObjectBase {
public:
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ // vtable
    virtual void Format(char* out); // slot 0x8
};

struct ScriptManager {
    u8 unk0[0x270];
    char mUnnamed[1];
};
extern ScriptManager* gScriptManager;
const char* ScriptStringById(void* context, u32 id); // the string tables

struct ScriptValue {
    ScriptValue() {}

    int mRaw;

    // Other units declare these as static functions returning a value;
    // the mangled names are the same.
    void Make(int raw);
    void FromText(const char* text);
    int ToInt() const;
    f32 ToFloat() const;
};

static const char sNullText[] = "NULL";

static inline ScriptValue Value(int raw) {
    ScriptValue v;
    v.Make(raw);
    return v;
}

ScriptValue gScriptOne = Value(5);
ScriptValue gScriptZero = Value(1);
ScriptValue gScriptNil = Value(-1);
ScriptValue gScriptEmpty = Value(-5);
ScriptValue gScriptUnnamed = Value(0x3FFFFFF);
ScriptValue gScriptNull = Value((int)sNullText | 3);

void ScriptValue::Make(int raw) {
    mRaw = raw;
}

void ScriptValue::FromText(const char* text) {
    if (text == 0) {
        *this = gScriptNull;
        return;
    }
    if ((u32)text & 3) {
        while (true) {
        }
    }
    if ((u32)text <= 0x1400000) {
        while (true) {
        }
    }
    Make((u32)text | 3);
}

int ScriptValue::ToInt() const {
    int tag = mRaw & 3;
    if (tag == 2) {
        u32 bits = mRaw & ~3;
        return *(f32*)&bits;
    }
    if (tag != 1) {
        while (true) {
        }
    }
    return mRaw >> 2;
}

f32 ScriptValue::ToFloat() const {
    u32 raw = mRaw;
    if ((int)(raw & 3) == 1) {
        return ToInt();
    }
    if ((int)(raw & 3) != 2) {
        while (true) {
        }
    }
    u32 bits = raw & ~3;
    return *(f32*)&bits;
}

ScriptObjectBase* ScriptValueText(ScriptValue* v) {
    u32 raw = v->mRaw;
    if (raw == 0xFFFFFFFF) {
        return 0;
    }
    if (raw & 3) {
        while (true) {
        }
    }
    return (ScriptObjectBase*)raw;
}


const char* ScriptValueString(const ScriptValue* v, void* context);

void ScriptValueFormat(ScriptValue* v, char* out, void* context) {
    u32 raw = v->mRaw;
    if (raw == 0xFFFFFFFF) {
        strcat(out, "NIL");
        return;
    }
    if (raw == 0xFFFFFFFB) {
        return;
    }
    switch (raw & 3) {
    case 1:
        FormatFullWidthNumber(v->ToInt(), out);
        break;
    case 2:
        sprintf(out, "%g", v->ToFloat());
        break;
    case 3:
        strcpy(out, ScriptValueString(v, context));
        break;
    default: {
        ScriptObjectBase* obj = ScriptValueText(v);
        if (obj) {
            obj->Format(out);
        }
        break;
    }
    }
}

static inline ScriptManager* const& Manager() {
    return gScriptManager;
}

const char* ScriptValueString(const ScriptValue* v, void* context) {
    u32 raw = v->mRaw;
    int tag = raw & 3;
    if (tag != 3) {
        while (true) {
        }
    }
    if (raw == 0xFFFFFFFF) {
        return 0;
    }
    if (raw == 0x3FFFFFF) {
        return Manager()->mUnnamed;
    }
    u32 id = raw >> 2;
    if (id < 0x500000) {
        return ScriptStringById(context, id);
    }
    return (const char*)(raw & ~3);
}

int ScriptRawOf(void* p) {
    if (p) {
        return (int)p;
    }
    return -1;
}

int ScriptFloatRaw(f32 f) {
    return (*(u32*)&f & ~3) | 2;
}

int ScriptValueIsTrue(ScriptValue* v) {
    int raw = v->mRaw;
    if ((raw & 3) != 1) {
        while (true) {
        }
    }
    return (raw & ~3) != 0 ? 1 : 0;
}

int ScriptFormatAll(void* context, int count, ScriptValue* values, char* out, int size) {
    int len = 0;
    for (int i = 0; i < count; i++) {
        ScriptValueFormat(&values[i], out, context);
        int n = strlen(out);
        len += n;
        if (len >= size - 1) {
            while (true) {
            }
        }
        out += n;
    }
    return len;
}

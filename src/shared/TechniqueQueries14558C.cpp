// Technique and abio queries for scripts (alone TechniqueQueries14558C, server
// TechniqueQueries14558C): fields of gTechniqueInfo, names copied into static buffers,
// and a script array of abio IDs turned into one of names. Names are
// placeholders.
#include "types.h"

extern "C" char* strcpy(char* dst, const char* src);

struct TechniqueRow { // gTechniqueInfo (StateCC.h), by field
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 mKind;
    /* 0x02 */ u16 mCost;
    /* 0x04 */ f32 mRange;
    /* 0x08 */ s8 mFlag;
    /* 0x09 */ u8 unk9[0x14 - 9];
};
extern const TechniqueRow gTechniqueInfo[];
extern const char* const gTechniqueNames[];
const char* AbioName(int id);

struct ScriptValue {
    ScriptValue() {}

    int mRaw;

    static ScriptValue Make(int raw);
    static ScriptValue FromText(const char* text);
    int ToInt() const;
};
struct ScriptObject;
ScriptObject* GetScriptObject(void* id);
ScriptValue GetScriptSlot(ScriptObject* obj, int index);
ScriptValue GetScriptElement(ScriptObject* obj, int index);
void SetScriptSlot(ScriptObject* obj, int index, ScriptValue value);
void SetScriptElement(ScriptObject* obj, int index, ScriptValue value);

static inline void SetSlotRaw(ScriptObject* obj, int index, int raw) {
    SetScriptSlot(obj, index, ScriptValue::Make(raw));
}

static inline int ScriptCount(ScriptObject* obj) {
    return GetScriptSlot(obj, 0).ToInt();
}

static char sTechniqueName[0x40];
static char sAbioName[0x40];
static char sAbioNames[46][0x40];

s16 TechniqueKind(int id) {
    if (id < 1 || id >= 0xFB) {
        while (true) {
        }
    }
    int kind = gTechniqueInfo[id].mKind;
    return kind;
}

const char* TechniqueName(int id) {
    if (id < 0 || id >= 0xFB) {
        while (true) {
        }
    }
    strcpy(sTechniqueName, gTechniqueNames[id]);
    return sTechniqueName;
}

const char* AbioNameCopy(int id) {
    if (id < 0 || id >= 0xFB) {
        while (true) {
        }
    }
    strcpy(sAbioName, AbioName(id));
    return sAbioName;
}

void AbioNamesToScript(void* srcId, void* dstId) {
    int i;
    ScriptObject* src = GetScriptObject(srcId);
    ScriptObject* dst = GetScriptObject(dstId);
    int count;
    for (i = 0; i < ScriptCount(src); i++) {
        strcpy(sAbioNames[i], AbioName(GetScriptElement(src, i).ToInt()));
    }
    count = 0;
    for (i = 0; i < ScriptCount(src); i++) {
        SetScriptElement(dst, count, ScriptValue::FromText(sAbioNames[i]));
        count++;
    }
    SetSlotRaw(dst, 0, (count << 2) | 1);
}

static inline u8 InRange(int v, int lo, int hi) {
    u8 r = 0;
    if (v >= lo && v <= hi) {
        r = 1;
    }
    return r;
}

int IsFeatId(int id) {
    return InRange(id, 1, 0xAF) ? 1 : 0;
}

int IsSpellId(int id) {
    return InRange(id, 0xB0, 0xF0) ? 1 : 0;
}

f32 TechniqueRange(int id) {
    if (id < 1 || id >= 0xFB) {
        while (true) {
        }
    }
    return gTechniqueInfo[id].mRange;
}

u16 TechniqueCost(int id) {
    if (id < 1 || id >= 0xFB) {
        while (true) {
        }
    }
    return gTechniqueInfo[id].mCost;
}

int TechniqueFlag(int id) {
    return gTechniqueInfo[id].mFlag != 0 ? 1 : 0;
}

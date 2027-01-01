// Script builtins on the script manager's objects (alone ScriptObjects1408A8,
// server ScriptObjects1408A8). Names are placeholders.
#include "types.h"

struct ScriptValue {
    int mRaw;
};
struct ScriptObj {
    u8 unk0[4];
    int mId;
    u8 unk8[0x244 - 8];
    int mState;
};
struct ScriptManager {
    void* mTable;
    u8 mId[4];
    void* mStrings;
};
extern ScriptManager* gScriptManager;

const char* ScriptValueText(ScriptValue* v);
void ScriptValueFormat(ScriptValue* v, char* out, void* context);
ScriptObj* ScriptCreate(void* table, const char* name, char* text, int argc, ScriptValue* argv);
ScriptObj* ScriptFind(void* table, int id);
void ScriptObjStart(ScriptObj* obj);
void ScriptObjStop(ScriptObj* obj);

int ScriptCreateObject(int argc, ScriptValue* argv) {
    if (argc < 2) {
        while (true) {
        }
    }
    ScriptManager* mgr = gScriptManager;
    const char* name = ScriptValueText(&argv[0]);
    char text[0x88];
    ScriptValueFormat(&argv[1], text, mgr->mStrings);
    ScriptObj* obj = ScriptCreate(mgr->mTable, name, text, argc - 2, &argv[2]);
    int id;
    if (obj == 0) {
        id = -1;
    } else {
        id = obj->mId;
    }
    return id;
}

u8 ScriptObjIsState2(int id) {
    ScriptObj* obj = ScriptFind(gScriptManager->mTable, id);
    u8 result;
    if (obj == 0) {
        result = 0;
    } else {
        result = obj->mState == 2;
    }
    return result;
}

void ScriptObjSetState2(int id) {
    ScriptObj* obj = ScriptFind(gScriptManager->mTable, id);
    obj->mState = 2;
}

void ScriptObjStartById(int id) {
    ScriptObj* obj = ScriptFind(gScriptManager->mTable, id);
    if (obj) {
        ScriptObjStart(obj);
    }
}

void ScriptObjStopById(int id) {
    ScriptObj* obj = ScriptFind(gScriptManager->mTable, id);
    if (obj) {
        ScriptObjStop(obj);
    }
}

u8 ScriptObjIsState3(int id) {
    ScriptObj* obj = ScriptFind(gScriptManager->mTable, id);
    u8 result;
    if (obj == 0) {
        result = 1;
    } else {
        result = obj->mState == 3;
    }
    return result;
}

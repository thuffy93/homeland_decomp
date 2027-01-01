// Script builtins over teams and areas (alone TeamScript144AD0, server
// TeamScript144AD0): one-line forwarders to the team code (alone 0x116EE4 on),
// two walks of the member list, and a team list copied into a script array.
// The callees are not decompiled yet; names are placeholders.
#include "types.h"

const char* TeamName(int team);
const char* AreaName(int area);
int TeamCall116EE4();
void TeamCall117194(s8 team, s8 count, s8* members);
int TeamCall117304(s8 team);
int TeamCall117150();
int TeamCall117414(s8 team, int leader);
int TeamCall11745C(s8 team);
int TeamCall11739C(s8 team);
int TeamCall117350(s8 a, s8 b);
int TeamCall1174EC(s16 id);
int TeamCall1175A0(int leader); // (returns s8 in Host116BA8.cpp; the original widens it here)
s8 TeamCall1178DC(s8* out, s8 team);
int TeamCall1173DC(s16 id);
void TeamCall117950(void* p);
int TeamCall117D8C(s8 team);

struct ScriptValue {
    ScriptValue() {}

    int mRaw;

    static ScriptValue Make(int raw);
    int ToInt() const;
};
struct ScriptObject;
void* ScriptValueText(ScriptValue* v);
ScriptObject* GetScriptObject(void* id);
ScriptValue GetScriptSlot(ScriptObject* obj, int index);
void SetScriptSlot(ScriptObject* obj, int index, ScriptValue value);
void SetScriptElement(ScriptObject* obj, int index, ScriptValue value);
void ScriptArrayBytes(ScriptObject* obj, s8* out); // the array as bytes

static inline void SetSlotRaw(ScriptObject* obj, int index, int raw) {
    SetScriptSlot(obj, index, ScriptValue::Make(raw));
}

// A member list node; mState is -1 for a free node and -2 for an absent
// member.
struct MemberNode {
    MemberNode* mNext;
    u8 unk4;
    s8 mState;
};
struct MemberList {
    MemberList() {}

    int unk0;
    MemberNode* mHead;
};
MemberList TeamCall117180();

static inline s8 NodeState(MemberNode* node) {
    if (node == 0) {
        while (true) {
        }
    }
    return node->mState;
}

struct HostObj {
    u8 unk0[0x98];
    void* mZone;
};

int TeamNameScript(int team) {
    return (int)TeamName((s8)team);
}

int AreaNameScript(int area) {
    return (int)AreaName((s8)area);
}

int TeamScript116EE4() {
    return TeamCall116EE4();
}

int TeamSetMembers(int team, ScriptValue* list) {
    s8 members[0x5C];
    ScriptObject* obj = GetScriptObject(ScriptValueText(list));
    ScriptArrayBytes(obj, members);
    int count = GetScriptSlot(obj, 0).ToInt();
    TeamCall117194((s8)team, (s8)count, members);
}

int TeamScript117304(int team) {
    return TeamCall117304((s8)team);
}

int TeamScript117150() {
    return TeamCall117150();
}

int AllMembersPresent() {
    MemberList list = TeamCall117180();
    MemberNode* node = list.mHead;
    while (node != 0) {
        if (NodeState(node) == -1) {
            while (true) {
            }
        }
        if (NodeState(node) == -2) {
            return 0;
        }
        if (node != 0) {
            node = node->mNext;
        }
    }
    return 1;
}

int CountAbsentMembers() {
    int count = 0;
    MemberList list = TeamCall117180();
    MemberNode* node = list.mHead;
    while (node != 0) {
        if (NodeState(node) == -1) {
            while (true) {
            }
        }
        if (NodeState(node) == -2) {
            count++;
        }
        if (node != 0) {
            node = node->mNext;
        }
    }
    return count;
}

int TeamScript117414(int team, int leader) {
    return TeamCall117414((s8)team, leader);
}

int TeamScript11745C(int team) {
    return TeamCall11745C((s8)team);
}

s8 TeamScript11739C(int team) {
    return TeamCall11739C((s8)team);
}

int TeamScript117350(int a, int b) {
    return TeamCall117350((s8)a, (s8)b);
}

s8 TeamScript1174EC(int id) {
    return TeamCall1174EC((s16)id);
}

s8 TeamScript1175A0(int leader) {
    return TeamCall1175A0(leader);
}

int TeamListToScript(void* dstId, int team) {
    int j;
    s8 list[0x10];
    s8 count = TeamCall1178DC(list, (s8)team);
    ScriptObject* dst = GetScriptObject(dstId);
    SetSlotRaw(dst, 0, 1);
    for (s8 i = 0; i < count; i++) {
        j = i;
        SetScriptElement(dst, j, ScriptValue::Make((list[j] << 2) | 1));
    }
    return count != 0 ? 1 : 0;
}

int TeamScript1173DC(int id) {
    return TeamCall1173DC((s16)id);
}

int TeamScript117950(HostObj* obj) {
    TeamCall117950(obj->mZone);
}

int TeamScript117D8C(int team) {
    return TeamCall117D8C((s8)team);
}

// Allocation from the host's object pool, and an entry setup (alone
// unk_10C0D4, server unk_0631A8). Names are placeholders.
#include "game/main/CellArray.h"

struct Vec2;
CellArray* HostPool10C();

void* PoolAlloc10C(u32 size) {
    return HostPool10C()->Alloc(size);
}

void PoolFree10C(void* p) {
    CellArray* pool = HostPool10C();
    pool->Free(pool->IndexOf(p));
}

struct PoolEntry10C {
    void SetUser(void* user);
    void Init(void* a, void* b, s16 kind, f32 scale, const f32* pos, const f32* angle);

    /* 0x00 */ void* mA;
    /* 0x04 */ void* mB;
    /* 0x08 */ s16 mKind;
    /* 0x0C */ f32 mScale;
    /* 0x10 */ f32 mX;
    /* 0x14 */ f32 mY;
    /* 0x18 */ f32 mAngle;
    /* 0x1C */ void* m1C;
    /* 0x20 */ void* mUser;
    /* 0x24 */ void* m24;
};

void PoolEntry10C::SetUser(void* user) {
    mUser = user;
}

void PoolEntry10C::Init(void* a, void* b, s16 kind, f32 scale, const f32* pos, const f32* angle) {
    mA = a;
    mB = b;
    mKind = kind;
    mScale = scale;
    mX = pos[0];
    mY = pos[1];
    mAngle = *angle;
    m24 = 0;
    m1C = 0;
}

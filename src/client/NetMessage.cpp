// The client's messages: a read/write cursor over a buffer (NetMessage.h).
// NONMATCHING: WriteString (str's copy is in r7 in the original, r5 here; helpers,
// other loops and rereading the room change nothing).
#include "types.h"
#include "game/NetMessage.h"

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
}

u8 NetMessage::WriteS8(s8 value) {
    *(s8*)mCur = value;
    mCur += 1;
    return 1;
}

u8 NetMessage::WriteS16(s16 value) {
    *(s16*)mCur = value;
    mCur += 2;
    return 1;
}

u8 NetMessage::WriteS32(s32 value) {
    *(s32*)mCur = value;
    mCur += 4;
    return 1;
}

u8 NetMessage::WriteU8(u8 value) {
    *mCur = value;
    mCur += 1;
    return 1;
}

u8 NetMessage::WriteU16(u16 value) {
    *(u16*)mCur = value;
    mCur += 2;
    return 1;
}

u8 NetMessage::WriteU32(u32 value) {
    *(u32*)mCur = value;
    mCur += 4;
    return 1;
}

u8 NetMessage::WriteFloat(f32 value) {
    *(u32*)mCur = *(u32*)&value;
    mCur += 4;
    return 1;
}

s8* NetMessage::ReadS8(s8* out) {
    *out = *(s8*)mCur;
    mCur += 1;
    return out;
}

s16* NetMessage::ReadS16(s16* out) {
    *out = *(s16*)mCur;
    mCur += 2;
    return out;
}

s32* NetMessage::ReadS32(s32* out) {
    *out = *(s32*)mCur;
    mCur += 4;
    return out;
}

u8* NetMessage::ReadU8(u8* out) {
    *out = *mCur;
    mCur += 1;
    return out;
}

u16* NetMessage::ReadU16(u16* out) {
    *out = *(u16*)mCur;
    mCur += 2;
    return out;
}

u32* NetMessage::ReadU32(u32* out) {
    *out = *(u32*)mCur;
    mCur += 4;
    return out;
}

f32* NetMessage::ReadF32(f32* out) {
    *(u32*)out = *(u32*)mCur;
    mCur += 4;
    return out;
}

u8 NetMessage::WriteData(void* data, u16 size) {
    memcpy(mCur, data, size);
    mCur += size;
    return 1;
}

u8 NetMessage::ReadData(void* out, u16 size) {
    memcpy(out, mCur, size);
    mCur += size;
    return 1;
}

u8 NetMessage::WriteString(const char* str) {
    u32 len = 0;
    u32 room = mSize - (mCur - mBegin);
    for (u32 i = 0; i < room; i++) {
        if (str[i] == 0) {
            break;
        }
        len++;
    }
    if (room < len + 1) {
        return 0;
    }
    memcpy(mCur, str, len + 1);
    mCur += len + 1;
    return 1;
}

u8 NetMessage::ReadString(char* out) {
    for (int n = mSize - (mCur - mBegin); n > 0; n--) {
        if ((*out++ = *mCur++) == 0) {
            return 1;
        }
    }
    *out = 0;
    return 0;
}

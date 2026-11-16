#ifndef GAME_NETMSG_H
#define GAME_NETMSG_H

#include "types.h"
#include "game/common.h"

// Builds and sends one message on the current connection:
//   if (NetMsgBegin(id)) { NetMsgWriteU32(x); ...; NetMsgEnd(); }
// (NetMsg.cpp; placeholder name, the TU has no RTTI of its own.)
u8 NetMsgBegin(u16 id);
void NetMsgEnd();
void NetMsgWriteS8(s8 value);
void NetMsgWriteU8(u8 value);
void NetMsgWriteS16(s16 value);
void NetMsgWriteU16(u16 value);
void NetMsgWriteS32(s32 value);
void NetMsgWriteU32(u32 value);
void NetMsgWriteFloat(f32 value);
void NetMsgWriteVec2(const Vec2* value);
void NetMsgWriteFloatPtr(const f32* value);
void NetMsgWriteData(void* data, u32 size);
void NetMsgWriteU16Array(u16* data, u32 count);
void NetMsgSetFlag();
void NetMsgClearFlag();

#endif

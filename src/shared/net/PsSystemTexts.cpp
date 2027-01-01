// The connection's system messages (client PsSystemTexts, alone PsSystemTexts),
// which CSocketPS shows. Names are placeholders.
#include "types.h"
#include "game/common.h"

extern const char* gPsSystemTexts[12];

const char* gPsSystemTexts[12] = {
    "はなしかけられなかった。",
    "イベントが おこなわれていて はいれません。\nおわりしだい おつたえします。",
    "イベントが おわったようです。",
    "なかまを おいては いけません。",
#if defined(VERSION_GHEE91) && defined(MODULE_ALONE) // r3 wrote over the second half, in alone only
    "こみあっているようです。Please wait a moment.\0\0\0\0",
#else
    "こみあっているようです。しばらくおまちください。",
#endif
    "(不要)古い「絆の証」用メッセージ",
    "(不要)きずなのあかしはこわれてしまった・・・",
    "ゴーレムがつくれなかった！",
    "ゴーレムをだせるばしょがなかった！",
    "るすばんが いて はんてん できませんでした。",
    "ぜんいん うごけないと はんてん できません。",
    0,
};

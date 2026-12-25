// The god system's texts (server; GodMiracles and the god menus read them).
// Generated from the original's bytes (tools/codegen/data2c.py).
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"

extern void* const gMsgStartNow[1];
extern const char* const gMsgStartIn10Minutes[1];
extern const char* const gMsgStartIn20Minutes[1];
extern const char* const gMsgStartIn30Minutes[1];
extern const char* const gMsgStartIn40Minutes[1];
extern const char* const gMsgStartIn50Minutes[1];
extern const char* const gMsgStartIn60Minutes[1];
extern const char* const gMsgNoPassword[1];
extern const char* const gMsgResetStartTime[1];
extern const char* const gMsgAskSaveAndEnd[1];
extern const char* const gMsgAskCloseHomeland[1];
extern const char* const gMsgAskCloseArkAndStart[1];
extern const char* const gMsgHomelandIntroduction[1];
extern const char* const gMsgCaseBook[1];
extern const char* const gMsgMiracles[1];
extern const char* const gMsgDescend[1];
extern const char* const gMsgAscend[1];
extern const char* const gMsgChase[1];
extern const char* const gMsgAnnounce[1];
extern void* const gMsgComment[1];
extern const char* const gMsgCantDescendNobody[1];
extern const char* const gMsgChaseFailedMoving[1];
extern const char* const gMsgChaseFailedIndoors[1];
extern const char* const gMsgDescendFailed[1];
extern const char* const gMsgAllPlayersLoggedOut[1];
extern const char* const gMsgZoneOpened[1];
extern const char* const gMsgNoCaseBookYet[1];
extern const char* const gMsgMiracleFailed[1];
extern const char* const gMsgCantPlaceMonsterHere[1];
extern const char* const gMsgNoMoreChests[1];
extern void* const gMsgCantPlaceChestHere[1];
extern void* const gMsgCantPlaceGenkiChestHere[1];
extern const char* const gMsgNobodyYet[1];
extern const char* const gMsgNotEnoughPow[1];
extern const char* const gMsgCantHealMore[1];
extern const char* const gMsgCantStrengthenMore[1];
extern const char* const gMsgStrengthenFailed[1];
extern void* const gMsgNotThereResult7[1];
extern void* const gMsgNotThereResult8[1];
extern const char* const gMsgNoMoreMonsters[1];
extern const char* const gMsgCantInterfereNow[1];
extern const char* const gMsgCantSaveNow[1];
extern const char* const gMsgCantSuspendDuringEvent[1];
extern void* const gMsgEventReadyLog[1];
extern void* const gMsgEventReady[1];
extern const char* const gMsgPickLureTarget[1];
extern const char* const gMsgPickMonsterSpot[1];
extern const char* const gMsgPickLightningTarget[1];
extern const char* const gMsgPickReviveTarget[1];
extern const char* const gMsgPickStrengthenTarget[1];
extern const char* const gMsgPickHealTarget[1];
extern const char* const gMsgPickChestSpot[1];
extern const char* const gMsgPickWhisperTarget[1];
extern const char* const gMsgWhisperReceived[1];
extern const char* const gMsgWhisperSent[1];
extern const char* const gMsgDeductionRate[1];
extern const char* const gMsgAskMiracle[1];
extern const char* const gMsgPoints[1];
extern const char* const gMsgCantKickNow[1];
extern const char* const gMsgAskKick[1];
extern const char* const gMsgKicked[1];
extern const char* const gMsgUrgentNoticeTitle[1];
extern const char* const gMsgTechniqueCursor[1];
extern const char* const gMsgBgm[1];
extern const char* const gMsgVolume[1];
extern const char* const gMsgVibration[1];
extern const char* const gMsgBondBookMessageReceived[1];
extern const char* const gMsgBondBookMessageSent[1];
extern u32 lbl_4_data_10140[3];
extern u32 lbl_4_data_1014C[3];
extern u32 lbl_4_data_10470[8];
extern u32 lbl_4_data_1052C[5];
extern u32 lbl_4_data_105C8[22];

extern void* const gMsgStartNow[1] = {(void*)&lbl_4_data_1014C};
extern u32 lbl_4_data_10140[3] = {0x83528381, 0x83938367, 0x00000000};
extern u32 lbl_4_data_1014C[3] = {0x82A282DC, 0x82B782AE, 0x00000000};
extern const char* const gMsgStartIn10Minutes[1] = {
    "１０ぷんご",
};
extern const char* const gMsgStartIn20Minutes[1] = {
    "２０ぷんご",
};
extern const char* const gMsgStartIn30Minutes[1] = {
    "３０ぷんご",
};
extern const char* const gMsgStartIn40Minutes[1] = {
    "４０ぷんご",
};
extern const char* const gMsgStartIn50Minutes[1] = {
    "５０ぷんご",
};
extern const char* const gMsgStartIn60Minutes[1] = {
    "６０ぷんご",
};
extern const char* const gMsgNoPassword[1] = {
    "＜あいことば なし＞",
};
extern const char* const gMsgResetStartTime[1] = {
    "かいしじかんを さいせっていします。",
};
extern const char* const gMsgAskSaveAndEnd[1] = {
    "なんびょうか かぞえたあとに きろくしておわります。\nよろしいですか？",
};
extern const char* const gMsgAskCloseHomeland[1] = {
    "このホームランドを とじます。\nよろしいですか？",
};
extern const char* const gMsgAskCloseArkAndStart[1] = {
    "はこぶねをとじて せかいをかいしします。よろしいですか？",
};
extern const char* const gMsgHomelandIntroduction[1] = {
    "あなたのホームランドの じこしょうかい",
};
extern const char* const gMsgCaseBook[1] = {
    "じけんぼ",
};
extern const char* const gMsgMiracles[1] = {
    "かみわざ",
};
extern const char* const gMsgDescend[1] = {
    "おりる",
};
extern const char* const gMsgAscend[1] = {
    "のぼる",
};
extern const char* const gMsgChase[1] = {
    "ついせき",
};
extern const char* const gMsgAnnounce[1] = {
    "けいじ",
};
extern void* const gMsgComment[1] = {(void*)&lbl_4_data_10140};
extern const char* const gMsgCantDescendNobody[1] = {
    "だれもいないので おりられません。",
};
extern const char* const gMsgChaseFailedMoving[1] = {
    "うまく ついせきできませんでした。\nいどうちゅうだったようです。",
};
extern const char* const gMsgChaseFailedIndoors[1] = {
    "うまく ついせきできませんでした。\nおくないに かくれているようです。",
};
extern const char* const gMsgDescendFailed[1] = {
    "うまく おりられませんでした。",
};
extern const char* const gMsgAllPlayersLoggedOut[1] = {
    "すべてのプレイヤーが ログアウトしました。",
};
extern const char* const gMsgZoneOpened[1] = {
    "%sが ひらきました。",
};
extern const char* const gMsgNoCaseBookYet[1] = {
    "じけんぼが まだありません。",
};
extern const char* const gMsgMiracleFailed[1] = {
    "かみわざに しっぱいしました。",
};
extern const char* const gMsgCantPlaceMonsterHere[1] = {
    "ここには まものをおけません。",
};
extern const char* const gMsgNoMoreChests[1] = {
    "これいじょう つづらをおけません。",
};
extern void* const gMsgCantPlaceChestHere[1] = {(void*)&lbl_4_data_10470};
extern void* const gMsgCantPlaceGenkiChestHere[1] = {(void*)&lbl_4_data_10470};
extern u32 lbl_4_data_10470[8] = {0x82B182B1, 0x82C982CD, 0x2082C282, 0xC382E782, 0xF082A882, 0xAF82DC82, 0xB982F181, 0x42000000};
extern const char* const gMsgNobodyYet[1] = {
    "まだ だれもいないようです。",
};
extern const char* const gMsgNotEnoughPow[1] = {
    "パウが たりません。",
};
extern const char* const gMsgCantHealMore[1] = {
    "これいじょう かいふくできません。",
};
extern const char* const gMsgCantStrengthenMore[1] = {
    "これいじょう ちからをあげられません。",
};
extern const char* const gMsgStrengthenFailed[1] = {
    "ちからをあげられませんでした。",
};
extern void* const gMsgNotThereResult7[1] = {(void*)&lbl_4_data_1052C};
extern void* const gMsgNotThereResult8[1] = {(void*)&lbl_4_data_1052C};
extern u32 lbl_4_data_1052C[5] = {0x82BB82B1, 0x82C982CD, 0x82A282DC, 0x82B982F1, 0x81420000};
extern const char* const gMsgNoMoreMonsters[1] = {
    "これいじょう まものをおけません。",
};
extern const char* const gMsgCantInterfereNow[1] = {
    "いまは てをだせないようです。",
};
extern const char* const gMsgCantSaveNow[1] = {
    "いまは きろくできません。",
};
extern const char* const gMsgCantSuspendDuringEvent[1] = {
    "イベントちゅうは ちゅうだんできません。",
};
extern void* const gMsgEventReadyLog[1] = {(void*)&lbl_4_data_105C8};
extern void* const gMsgEventReady[1] = {(void*)&lbl_4_data_105C8};
extern u32 lbl_4_data_105C8[22] = {0x82B682AF, 0x82F182CD, 0x82C182B9, 0x82A282CC, 0x2082B682, 0xE382F182, 0xD182AA20, 0x82C582AB, 0x82DC82B5, 0x82BD8142, 0x0A837081, 0x5B834E82, 0xCC837183, 0x58836083, 0x9382C920, 0x82CD82C8, 0x82B982CE, 0x2082CD82, 0xC182B982, 0xA282B582, 0xDC82B781, 0x42000000};
extern const char* const gMsgPickLureTarget[1] = {
    "まものをさそう クエスターを しめしてください。",
};
extern const char* const gMsgPickMonsterSpot[1] = {
    "まものをおく ばしょを しめしてください。",
};
extern const char* const gMsgPickLightningTarget[1] = {
    "いかずちをおとす あいてを しめしてください。",
};
extern const char* const gMsgPickReviveTarget[1] = {
    "いきかえらせる あいてを しめしてください。",
};
extern const char* const gMsgPickStrengthenTarget[1] = {
    "ちからをあげる あいてを しめしてください。",
};
extern const char* const gMsgPickHealTarget[1] = {
    "かいふくする あいてを しめしてください。",
};
extern const char* const gMsgPickChestSpot[1] = {
    "つづらをおくばしょを しめしてください。",
};
extern const char* const gMsgPickWhisperTarget[1] = {
    "みみうちする クエスターを しめしてください。",
};
extern const char* const gMsgWhisperReceived[1] = {
    "かみさまから こじんてきな みみうちがとどいた。",
};
extern const char* const gMsgWhisperSent[1] = {
    "こじんてきな みみうちを%sにおくった。",
};
extern const char* const gMsgDeductionRate[1] = {
    "こんかいのげんてんが %D％になった。",
};
extern const char* const gMsgAskMiracle[1] = {
    "%s（%sパウ）を おこします。\nよろしいですか？",
};
extern const char* const gMsgPoints[1] = {
    "てん",
};
extern const char* const gMsgCantKickNow[1] = {
    "いまは おいだせません。",
};
extern const char* const gMsgAskKick[1] = {
    "%sさんを ゲームに さんかできないように\nログアウトさせて おいだしますか？",
};
extern const char* const gMsgKicked[1] = {
    "%sさんを おいだしました。\n（ＩＤ：%s）\nホームランドを ちゅうだんするまで ゆうこうです。",
};
extern const char* const gMsgUrgentNoticeTitle[1] = {
    "[チュンソフトからきんきゅうのおしらせ]",
};
extern const char* const gMsgTechniqueCursor[1] = {
    "わざカーソル",
};
extern const char* const gMsgBgm[1] = {
    "ＢＧＭ",
};
extern const char* const gMsgVolume[1] = {
    "ボリューム",
};
extern const char* const gMsgVibration[1] = {
    "しんどう",
};
extern const char* const gMsgBondBookMessageReceived[1] = {
    "てつなぎちょうから メッセージが とどいた。",
};
extern const char* const gMsgBondBookMessageSent[1] = {
    "てつなぎちょうで メッセージをとどけた。 ",
};

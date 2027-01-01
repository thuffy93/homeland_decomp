// A data unit (client; alone MenuRingPCLabels, whose data the splitter puts elsewhere): a table of six labels (other units' strings, so
// filled in when the unit starts) around a zero word. Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/MenuRingPCLabels.h"
#endif
#include "game/common.h"

extern "C" {
extern const char* const gMsgItemUseLabel;
extern const char* const gMsgItemEquipLabel;
extern const char* const gMsgItemUnequipLabel;
extern const char* const gMsgItemDiscardLabel;
extern const char* const gMsgItemGiveLabel;
extern const char* const gMsgItemExchangeLabel;

u32 sPeculiarUseNoLabel[1] = {0};
const void* gPeculiarUseLabels[7] = {
    gMsgItemUseLabel, sPeculiarUseNoLabel,   gMsgItemEquipLabel, gMsgItemUnequipLabel,
    gMsgItemDiscardLabel, gMsgItemGiveLabel, gMsgItemExchangeLabel,
};
}

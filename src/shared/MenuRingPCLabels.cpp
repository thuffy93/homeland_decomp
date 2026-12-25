// A data unit (client; alone MenuRingPCLabels, whose data the splitter puts elsewhere): a table of six labels (other units' strings, so
// filled in when the unit starts) around a zero word. Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/MenuRingPCLabels.h"
#endif
#include "game/common.h"

extern "C" {
extern const char* const lbl_3_rodata_26E48;
extern const char* const lbl_3_rodata_26E4C;
extern const char* const lbl_3_rodata_26E50;
extern const char* const lbl_3_rodata_26E54;
extern const char* const lbl_3_rodata_26E58;
extern const char* const lbl_3_rodata_26E5C;

u32 lbl_3_data_14800[1] = {0};
const void* lbl_3_data_14804[7] = {
    lbl_3_rodata_26E48, lbl_3_data_14800,   lbl_3_rodata_26E4C, lbl_3_rodata_26E50,
    lbl_3_rodata_26E54, lbl_3_rodata_26E58, lbl_3_rodata_26E5C,
};
}

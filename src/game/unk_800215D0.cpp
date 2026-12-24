// main.dol 0x800215D0-0x8002169C: the pointers to the game's notice texts, which the
// main.dol units and the game modules read. The unit has no code besides the prefix
// statics' initializer. The texts themselves are arrays in disc_system_data.inc: the
// fan translation rewrote some of them in place, and that unit holds the whole block.
// Names are placeholders.
#include "types.h"

extern "C" {
extern const char lbl_804D5BA8[];
extern const char lbl_804D5BAC[];
extern const char lbl_804D5BB0[];
extern const char lbl_800F8708[];
extern const char lbl_800F8714[];
extern const char lbl_800F8720[];
extern const char lbl_800F8734[];
extern const char lbl_800F8744[];
extern const char lbl_804D5BB4[];
extern const char lbl_800F8754[];
extern const char lbl_800F87B0[];
extern const char lbl_800F87E0[];
extern const char lbl_800F8838[];
extern const char lbl_800F88C4[];
extern const char lbl_800F88DC[];
extern const char lbl_800F890C[];
extern const char lbl_800F8980[];
extern const char lbl_800F89F8[];
extern const char lbl_800F8A84[];
extern const char lbl_800F8B20[];
extern const char lbl_800F8B70[];
extern const char lbl_800F8B9C[];
extern const char lbl_800F8BF4[];
extern const char lbl_800F8C0C[];
extern const char lbl_800F8C48[];
extern const char lbl_800F8C84[];
extern const char lbl_800F8CF4[];
extern const char lbl_800F8D60[];
extern const char lbl_800F8D9C[];
extern const char lbl_800F8DD4[];
extern const char lbl_800F8E0C[];
extern const char lbl_800F8E80[];
extern const char lbl_800F8E9C[];
extern const char lbl_800F8ED0[];
extern const char lbl_800F8EF8[];
extern const char lbl_800F8F44[];
extern const char lbl_800F8F78[];
extern const char lbl_800F8F98[];
extern const char lbl_800F8FDC[];
extern const char lbl_800F90D4[];
extern const char lbl_800F9160[];
extern const char lbl_800F9258[];
extern const char lbl_800F9354[];
extern const char lbl_800F9398[];
extern const char lbl_800F93D0[];
extern const char lbl_800F964C[];
extern const char lbl_800F9690[];
extern const char lbl_800F96AC[];
extern const char lbl_800F96FC[];
extern const char lbl_800F9748[];
extern const char lbl_800F97B0[];
extern const char lbl_800F97DC[];
extern const char lbl_800F980C[];
extern const char lbl_800F9844[];
extern const char lbl_800F98A8[];
extern const char lbl_800F98C8[];
extern const char lbl_800F98F0[];
extern const char lbl_800F9918[];
extern const char lbl_800F9934[];
extern const char lbl_800F9950[];
extern const char lbl_800F9990[];
extern const char lbl_800F999C[];
extern const char lbl_800F99A8[];
extern const char lbl_800F99B8[];
extern const char lbl_800F99C4[];
extern const char lbl_804D5BB8[];
extern const char lbl_800F99D0[];
extern const char lbl_800F99DC[];
extern const char lbl_800F99E8[];
extern const char lbl_800F9A08[];
extern const char lbl_800F9A78[];
extern const char lbl_800F9A98[];
extern const char lbl_800F9ACC[];
extern const char lbl_800F9AFC[];
extern const char lbl_800F9B28[];
extern const char lbl_800F9BA4[];
extern const char lbl_800F9BD8[];
extern const char lbl_800F9C08[];
extern const char lbl_800F9C2C[];
extern const char lbl_800F9C4C[];
extern const char lbl_800F9C70[];
extern const char lbl_800F9C90[];
extern const char lbl_800F9CA0[];
extern const char lbl_800F9CAC[];
}

extern const char* const lbl_804D95B8 = lbl_804D5BA8;
extern const char* const lbl_804D95BC = lbl_804D5BAC;
extern const char* const lbl_804D95C0 = lbl_804D5BB0;
extern const char* const lbl_804D95C4 = lbl_800F8708;
extern const char* const lbl_804D95C8 = lbl_800F8714;
extern const char* const lbl_804D95CC = lbl_800F8720;
extern const char* const lbl_804D95D0 = lbl_800F8734;
extern const char* const lbl_804D95D4 = lbl_800F8744;
extern const char* const lbl_804D95D8 = lbl_804D5BB4;
extern const char* const lbl_804D95DC = lbl_800F8754;
extern const char* const lbl_804D95E0 = lbl_800F87B0;
extern const char* const lbl_804D95E4 = lbl_800F87E0;
extern const char* const lbl_804D95E8 = lbl_800F8838;
extern const char* const lbl_804D95EC = lbl_800F88C4;  // "Please wait..."
extern const char* const lbl_804D95F0 = lbl_800F88DC;
extern const char* const lbl_804D95F4 = lbl_800F890C;
extern const char* const lbl_804D95F8 = lbl_800F8980;
extern const char* const lbl_804D95FC = lbl_800F89F8;
extern const char* const lbl_804D9600 = lbl_800F8A84;
extern const char* const lbl_804D9604 = lbl_800F8B20;
extern const char* const lbl_804D9608 = lbl_800F8B70;
extern const char* const lbl_804D960C = lbl_800F8B9C;
extern const char* const lbl_804D9610 = lbl_800F8BF4;
extern const char* const lbl_804D9614 = lbl_800F8C0C;
extern const char* const lbl_804D9618 = lbl_800F8C48;
extern const char* const lbl_804D961C = lbl_800F8C84;
extern const char* const lbl_804D9620 = lbl_800F8CF4;
extern const char* const lbl_804D9624 = lbl_800F8D60;
extern const char* const lbl_804D9628 = lbl_800F8D9C;
extern const char* const lbl_804D962C = lbl_800F8DD4;
extern const char* const lbl_804D9630 = lbl_800F8E0C;
extern const char* const lbl_804D9634 = lbl_800F8E80;  // "Adventure has been saved."
extern const char* const lbl_804D9638 = lbl_800F8E9C;
extern const char* const lbl_804D963C = lbl_800F8ED0;
extern const char* const lbl_804D9640 = lbl_800F8EF8;
extern const char* const lbl_804D9644 = lbl_800F8F44;
extern const char* const lbl_804D9648 = lbl_800F8F78;
extern const char* const lbl_804D964C = lbl_800F8F98;
extern const char* const lbl_804D9650 = lbl_800F8FDC;
extern const char* const lbl_804D9654 = lbl_800F90D4;
extern const char* const lbl_804D9658 = lbl_800F9160;
extern const char* const lbl_804D965C = lbl_800F9258;
extern const char* const lbl_804D9660 = lbl_800F9354;
extern const char* const lbl_804D9664 = lbl_800F9398;
extern const char* const lbl_804D9668 = lbl_800F93D0;
extern const int lbl_804D966C = 5;
extern const char* const lbl_804D9670 = lbl_800F964C;
extern const char* const lbl_804D9674 = lbl_800F9690;
extern const char* const lbl_804D9678 = lbl_800F96AC;
extern const char* const lbl_804D967C = lbl_800F96FC;
extern const char* const lbl_804D9680 = lbl_800F9748;
extern const char* const lbl_804D9684 = lbl_800F97B0;
extern const char* const lbl_804D9688 = lbl_800F97DC;
extern const char* const lbl_804D968C = lbl_800F980C;
extern const char* const lbl_804D9690 = lbl_800F9844;
extern const char* const lbl_804D9694 = lbl_800F98A8;
extern const char* const lbl_804D9698 = lbl_800F98C8;
extern const char* const lbl_804D969C = lbl_800F98F0;
extern const char* const lbl_804D96A0 = lbl_800F9918;
extern const char* const lbl_804D96A4 = lbl_800F9934;
extern const char* const lbl_804D96A8 = lbl_800F9950;
extern const char* const lbl_804D96AC = lbl_800F9990;
extern const char* const lbl_804D96B0 = lbl_800F999C;  // "Quit"
extern const char* const lbl_804D96B4 = lbl_800F99A8;
extern const char* const lbl_804D96B8 = lbl_800F99B8;
extern const char* const lbl_804D96BC = lbl_800F99C4;
extern const char* const lbl_804D96C0 = lbl_804D5BB8;  // "History"
extern const char* const lbl_804D96C4 = lbl_800F99D0;  // "Settings"
extern const char* const lbl_804D96C8 = lbl_800F99DC;
extern const char* const lbl_804D96CC = lbl_800F99E8;  // "Save adventure to memory card?"
extern const char* const lbl_804D96D0 = lbl_800F9A08;
extern const char* const lbl_804D96D4 = lbl_800F9A78;  // "Save and exit to the Main Menu?"
extern const char* const lbl_804D96D8 = lbl_800F9A98;
extern const char* const lbl_804D96DC = lbl_800F9ACC;
extern const char* const lbl_804D96E0 = lbl_800F9AFC;  // "Would you like to save and return home?"
extern const char* const lbl_804D96E4 = lbl_800F9B28;
extern const char* const lbl_804D96E8 = lbl_800F9BA4;
extern const char* const lbl_804D96EC = lbl_800F9BD8;
extern const char* const lbl_804D96F0 = lbl_800F9C08;
extern const char* const lbl_804D96F4 = lbl_800F9C2C;
extern const char* const lbl_804D96F8 = lbl_800F9C4C;
extern const char* const lbl_804D96FC = lbl_800F9C70;
extern const char* const lbl_804D9700 = lbl_800F9C90;
extern const char* const lbl_804D9704 = lbl_800F9CA0;
extern const char* const lbl_804D9708 = lbl_800F9CAC;

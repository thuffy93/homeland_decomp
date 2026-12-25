// The local link's two message queues (alone): one to the host (0x1400
// bytes) and one to the client (0x2800 bytes), with their buffers. The
// queue class is in MsgQueue.cpp/MsgQueueDestructor.cpp. Placeholder names.
#include "game/LocalLink.h"
#include "game/common.h"

u8 lbl_2_bss_2DA4[0x1400];
u8 lbl_2_bss_41A4[0x2800];
MsgQueue lbl_2_bss_69B0(lbl_2_bss_2DA4, 0x1400, 0);
MsgQueue lbl_2_bss_69F4(lbl_2_bss_41A4, 0x2800, 1);

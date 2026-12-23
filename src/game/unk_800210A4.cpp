// main.dol 0x800210A4-0x80021170: the network settings (ports, buffer sizes,
// timeouts, screen positions), constants that the game modules read. The unit
// has no code besides the prefix statics' initializer. Names are placeholders;
// the types are the ones the modules load them with.
#include "types.h"

extern const u16 lbl_804D9530 = 12417;  // the master server port
extern const u16 lbl_804D9532 = 9003;  // the host listen port
extern const int lbl_804D9534 = 12288;
extern const int lbl_804D9538 = 5120;
extern const int lbl_804D953C = 4;
extern const int lbl_804D9540 = 3072;
extern const int lbl_804D9544 = 3072;
extern const int lbl_804D9548 = 2;
extern const int lbl_804D954C = 16320;
extern const int lbl_804D9550 = 5120;
extern const int lbl_804D9554 = 12288;
extern const int lbl_804D9558 = 16320;
extern const int lbl_804D955C = 2048;
extern const int lbl_804D9560 = 4096;
extern const u8 lbl_804D9564 = 1;
extern const int lbl_804D9568 = 100;
extern const u8 lbl_804D956C = 1;
extern const int lbl_804D9570 = 5;
extern const int lbl_804D9574 = 1;  // the keepalive interval, seconds
extern const int lbl_804D9578 = 10;  // the reply timeout, seconds
extern const int lbl_804D957C = 20;
extern const int lbl_804D9580 = 10;  // the request timeout, seconds
extern const u8 lbl_804D9584 = 0;
extern const u8 lbl_804D9585 = 0;
extern const u16 lbl_804D9586 = 64;
extern const int lbl_804D9588 = 5400;
extern const int lbl_804D958C = 550;
extern const int lbl_804D9590 = 416;
extern const int lbl_804D9594 = 638;
extern const int lbl_804D9598 = 440;
extern const int lbl_804D959C = 350;  // the countdown window's x
extern const int lbl_804D95A0 = 30;  // and its y

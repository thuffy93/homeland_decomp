// main.dol 0x800210A4-0x80021170: the network settings (ports, buffer sizes,
// timeouts, screen positions), constants that the game modules read. The unit
// has no code besides the prefix statics' initializer. Names are placeholders;
// the types are the ones the modules load them with.
#include "types.h"

extern const u16 kMasterServerPort = 12417;  // the master server port
extern const u16 kHostPort = 9003;  // the host listen port
extern const int kServerSendBufferSize = 12288;
extern const int kServerReceiveBufferSize = 5120;
extern const int kServerMessageCount = 4;
extern const int kServerMasterReceiveBufferSize = 3072;
extern const int kServerMasterSendBufferSize = 3072;
extern const int kServerMasterMessageCount = 2;
extern const int kServerTcpWindowSize = 16320;
extern const int kClientSendBufferSize = 5120;
extern const int kClientReceiveBufferSize = 12288;
extern const int kClientTcpWindowSize = 16320;
extern const int kClientMasterSendBufferSize = 2048;
extern const int kClientMasterReceiveBufferSize = 4096;
extern const u8 kPlayerLinkCipherOn = 1;
extern const int kServerRekeyInterval = 100;
extern const u8 kMasterLinkCipherOn = 1;
extern const int kMasterKeepAliveInterval = 5;
extern const int kPlayerKeepAliveInterval = 1;  // the keepalive interval, seconds
extern const int gClientTimeout = 10;  // the reply timeout, seconds
extern const int kMaxBlockingReadSeconds = 20;
extern const int kMsRequestTimeoutSec = 10;  // the request timeout, seconds
extern const u8 kSocketNoDelay = 0;
extern const u8 kSocketKeepAlive = 0;
extern const u16 kEtherBufferCount = 64;
extern const int kPppConnectTimeout = 5400;
extern const int kOnlineLabelLeft = 550;
extern const int kOnlineLabelTop = 416;
extern const int kOnlineLabelRight = 638;
extern const int kOnlineLabelBottom = 440;
extern const int kCountdownFrameX = 350;  // the countdown window's x
extern const int kCountdownFrameY = 30;  // and its y

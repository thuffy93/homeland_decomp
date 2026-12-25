// The local link's two message queues (alone): one to the host (0x1400
// bytes) and one to the client (0x2800 bytes), with their buffers. The
// queue class is in MsgQueue.cpp/MsgQueueDestructor.cpp. Placeholder names.
#include "game/LocalLink.h"
#include "game/common.h"

u8 gLocalToHostBuffer[0x1400];
u8 gLocalToClientBuffer[0x2800];
MsgQueue gLocalToHostQueue(gLocalToHostBuffer, 0x1400, 0);
MsgQueue gLocalToClientQueue(gLocalToClientBuffer, 0x2800, 1);

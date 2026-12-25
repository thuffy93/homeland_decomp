// Five forwarders into the host's object code (alone HostForwarders140D98, server
// HostForwarders140D98). The callees' real names and signatures are not known yet;
// these are placeholders.
#include "types.h"

void HostCallA(void* obj, int flag);
void HostCallB(void* obj);
void HostCallC(void* obj);
void HostCallD(void* obj);
void HostCallE(void* obj);

void ForwardA(void* obj, s8 flag) {
    HostCallA(obj, flag);
}

void ForwardB(void* obj) {
    HostCallB(obj);
}

void ForwardC(void* obj) {
    HostCallC(obj);
}

int ForwardD(void* obj) {
    HostCallD(obj);
    return 1;
}

void ForwardE(void* obj) {
    HostCallE(obj);
}

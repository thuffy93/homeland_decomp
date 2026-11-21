// Two forwarders to the host's game manager (alone unk_10D340, server
// unk_064414). Names are placeholders.
#include "types.h"

void* GameManager10D();
void* GameManagerCallA(void* manager, void* arg);
void GameManagerCallB(void* manager, void* arg);

void* GameCallA(void* arg) {
    return GameManagerCallA(GameManager10D(), arg);
}

void GameCallB(void* arg) {
    GameManagerCallB(GameManager10D(), arg);
}

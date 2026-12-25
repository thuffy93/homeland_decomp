// main.dol 0x800056A0-0x80005794: the program entry. Sets up the heap
// (heaps.cpp) and the system (system_init.cpp), initializes the game
// (mode_loop.cpp) and runs frames until the frame function returns false.

extern "C" {
void InitGameHeaps(void);
int InitHardware(void);
void InitGame(void);
bool RunGameMode(void);
}

extern "C" void main(void) {
    InitGameHeaps();
    InitHardware();
    InitGame();
    while (RunGameMode()) {}
    while (true) {}
}

// main.dol 0x80028354-0x80028454. Seven empty functions, presumably hooks
// whose bodies were compiled out of the release build. Callers pass various
// arguments (an mpsStream, a save-data block, ...), which the bodies ignore;
// they keep their address names.

extern "C" {
void fn_80028354() {}
void fn_80028358() {}
void fn_8002835C() {}
void fn_80028360() {}
void fn_80028364() {}
void fn_80028368() {}
void fn_8002836C() {}
}

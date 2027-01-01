// The techniques each kind of ally lends the players linked with it, by kind (SPlayer.cpp
// reads them). A unit of its own: alone GrantedTechniques, server GrantedTechniques. Placeholder names.
#include "types.h"
#include "game/common.h"

struct GrantedTechnique {
    int mSlot; // 0x9D-0xAF
    int mTechnique;
};
GrantedTechnique gGrantedTechniques[32][2] = {
    {{0, 0}, {0, 0}},       {{157, 12}, {0, 0}},    {{158, 43}, {159, 49}}, {{160, 52}, {0, 0}},
    {{161, 6}, {162, 11}},  {{163, 18}, {0, 0}},    {{164, 27}, {0, 0}},    {{0, 0}, {0, 0}},
    {{165, 65}, {166, 67}}, {{167, 38}, {0, 0}},    {{168, 25}, {169, 26}}, {{170, 42}, {0, 0}},
    {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},
    {{175, 41}, {162, 11}}, {{175, 41}, {162, 11}}, {{170, 42}, {0, 0}},    {{168, 25}, {169, 26}},
    {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},       {{165, 65}, {166, 67}}, {{171, 27}, {0, 0}},
    {{173, 30}, {0, 0}},    {{172, 27}, {0, 0}},    {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},
    {{160, 52}, {0, 0}},    {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},
};

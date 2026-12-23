#ifndef GAME_CREATUREANIMS_H
#define GAME_CREATUREANIMS_H

// A creature kind's animations: the default one and sixteen by slot.
struct CreatureAnims {
    int mDefault;
    int mIds[16];
};
extern const CreatureAnims gCreatureAnims[229]; // CreatureAnims.cpp

#endif

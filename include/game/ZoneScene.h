#ifndef GAME_ZONESCENE_H
#define GAME_ZONESCENE_H

// The current zone's scene (-1: none). A template's static member: the
// original emits it after CZone's vtable, where only a lazily instantiated
// object goes. Defined in CZone.cpp; placeholder names.
template <class T>
struct ZoneScene {
    static int sId;
};

#endif

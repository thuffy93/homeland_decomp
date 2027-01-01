#ifndef GAME_R3TEXT_H
#define GAME_R3TEXT_H

// A text that differs between the two versions: the Japanese original (GHEJ91) and what the
// English fan translation r3 (GHEE91) has in its place. r3 overwrote texts in place and filled
// the rest with zeros, so its text often needs "\0" padding to keep the size.
#ifdef VERSION_GHEE91
#define R3_TEXT(japanese, english) english
#else
#define R3_TEXT(japanese, english) japanese
#endif

#endif

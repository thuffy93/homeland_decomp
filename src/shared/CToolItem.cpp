// Tool items (alone and client).
#include "game/Item.h"
#include "game/CCreature.h"

extern "C" int sprintf(char* s, const char* format, ...);
extern const char* const gMsgGotItem; // "... %s ..." (placeholder name)

CToolItem::CToolItem(u16 netId, int id) : CItem(netId, id) {
    mKind = 2;
}

CToolItem::~CToolItem() {}

// Shows "<item> obtained"-style text over a creature.
void CToolItem::ShowGot(int id, CCreature* creature, CCreature* from) {
    char text[256];
    text[0] = 0;
    sprintf(text, gMsgGotItem, gItemNames[id]);
    if (text[0]) {
        FloatText* t = &creature->mFloatText;
        t->ShowDefault(text);
    }
}

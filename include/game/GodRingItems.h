#ifndef GAME_GODRINGITEMS_H
#define GAME_GODRINGITEMS_H
// The god menu's ring items (server): the classes GodCmiRingChase.cpp
// defines and MenuRing.cpp constructs. Placeholder names. The includer
// declares MenuItemRing and Menu first (game/RelMenuItemRing.h or
// game/main/Menu.h, which can't be included together).
#include "types.h"

extern "C" {
extern const char* const gMsgChase[]; // the item labels (placeholder)
extern const char* const gMsgAnnounce[];
extern const char* const gMsgMiracles[];
extern const char* const gMsgDescend[];
extern const char* const gMsgAscend[];
extern const char* const gMsgMenuHistory[];
}

static inline const char* Label2630C() { return gMsgChase[0]; }
static inline const char* Label26310() { return gMsgAnnounce[0]; }
static inline const char* Label26300() { return gMsgMiracles[0]; }
static inline const char* Label26304() { return gMsgDescend[0]; }
static inline const char* Label26308() { return gMsgAscend[0]; }
static inline const char* LabelD96C0() { return gMsgMenuHistory[0]; }

// Down: into the picked zone's detail view.
class GodCmiRingDown : public MenuItemRing {
public:
    GodCmiRingDown();
    virtual const char* GetLabel(void* user) const { return Label26304(); }
    virtual bool IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

// Up: back to the screen before.
class GodCmiRingUp : public MenuItemRing {
public:
    GodCmiRingUp();
    virtual const char* GetLabel(void* user) const { return Label26308(); }
    virtual bool IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

// The charge sheet.
class GodCmiRingChargeSheet : public MenuItemRing {
public:
    GodCmiRingChargeSheet();
    virtual const char* GetLabel(void* user) const { return LabelD96C0(); }
    virtual int Run(void* user, Menu* menu) const;
};

// The god techniques (a spiral of GtmiSpiral items).
class GodCmiRingGodTechnique : public MenuItemRing {
public:
    GodCmiRingGodTechnique();
    virtual const char* GetLabel(void* user) const { return Label26300(); }
    virtual bool IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

// Talk to everyone.
class GodCmiRingTalk : public MenuItemRing {
public:
    GodCmiRingTalk();
    virtual const char* GetLabel(void* user) const { return Label26310(); }
    virtual int Run(void* user, Menu* menu) const;
};

// Chase (follow a creature).
class GodCmiRingChase : public MenuItemRing {
public:
    GodCmiRingChase();
    virtual const char* GetLabel(void* user) const { return Label2630C(); }
    virtual bool IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

#endif

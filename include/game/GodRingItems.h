#ifndef GAME_GODRINGITEMS_H
#define GAME_GODRINGITEMS_H
// The god menu's ring items (server): the classes GodCmiRingChase.cpp
// defines and MenuRing.cpp constructs. Placeholder names. The includer
// declares MenuItemRing and Menu first (game/RelMenuItemRing.h or
// game/main/Menu.h, which can't be included together).
#include "types.h"

extern "C" {
extern const char* const lbl_4_rodata_2630C[]; // the item labels (placeholder)
extern const char* const lbl_4_rodata_26310[];
extern const char* const lbl_4_rodata_26300[];
extern const char* const lbl_4_rodata_26304[];
extern const char* const lbl_4_rodata_26308[];
extern const char* const lbl_804D96C0[];
}

static inline const char* Label2630C() { return lbl_4_rodata_2630C[0]; }
static inline const char* Label26310() { return lbl_4_rodata_26310[0]; }
static inline const char* Label26300() { return lbl_4_rodata_26300[0]; }
static inline const char* Label26304() { return lbl_4_rodata_26304[0]; }
static inline const char* Label26308() { return lbl_4_rodata_26308[0]; }
static inline const char* LabelD96C0() { return lbl_804D96C0[0]; }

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

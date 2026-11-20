// Techniques (feats or spells) on the host. Placeholder names.
// NONMATCHING: the Amount functions (98.9-99.2%): the original loads the
// target's bonus byte into r0 before sign-extending it into its register.
#include "game/STechnique.h"

// Gives some of the owner's strength to the target (temporarily).
class STechniqueFeatProvideStr : public STechniqueFeatProvide {
public:
    STechniqueFeatProvideStr(TechniqueParam& param) : STechniqueFeatProvide(param) {}
    virtual Phenomenon* MakeTake(int amount);
    virtual Phenomenon* MakeGive(int amount);
    virtual int Amount(SCreature* owner, SCreature* target);
    virtual int Have(SCreature* owner);
};

int STechniqueFeatProvideStr::Amount(SCreature* owner, SCreature* target) {
    int n;
    int a;
    int b;
    a = 0.25f * owner->Base()->GetBaseForce();
    n = Have(owner) - 1;
    if (a < n) {
        n = a;
    }
    b = target->mParams.mParams[0];
    int c = 0.5f * owner->Base()->GetBaseForce() - b;
    if (n < c) {
        c = n;
    }
    int limit = 0x7F - b;
    if (c < limit) {
        limit = c;
    }
    return limit > 0 ? limit : 0;
}

int STechniqueFeatProvideStr::Have(SCreature* owner) {
    return (u8)owner->Base()->GetForce();
}

Phenomenon* STechniqueFeatProvideStr::MakeTake(int amount) {
    return new PhenomenonTemporarySubStr(amount, 600);
}

Phenomenon* STechniqueFeatProvideStr::MakeGive(int amount) {
    return new PhenomenonTemporaryAddStr(amount, 600);
}

// Gives some of the owner's agility to the target (temporarily).
class STechniqueFeatProvideAgi : public STechniqueFeatProvide {
public:
    STechniqueFeatProvideAgi(TechniqueParam& param) : STechniqueFeatProvide(param) {}
    virtual Phenomenon* MakeTake(int amount);
    virtual Phenomenon* MakeGive(int amount);
    virtual int Amount(SCreature* owner, SCreature* target);
    virtual int Have(SCreature* owner);
};

int STechniqueFeatProvideAgi::Amount(SCreature* owner, SCreature* target) {
    int n;
    int a;
    int b;
    a = 0.5f * owner->Base()->GetBaseAgility();
    n = Have(owner) - 1;
    if (a < n) {
        n = a;
    }
    b = target->mParams.mParams[1];
    int c = owner->Base()->GetBaseAgility() - b;
    if (n < c) {
        c = n;
    }
    int limit = 0x7F - b;
    if (c < limit) {
        limit = c;
    }
    return limit > 0 ? limit : 0;
}

int STechniqueFeatProvideAgi::Have(SCreature* owner) {
    return (u8)owner->Base()->GetAgility();
}

Phenomenon* STechniqueFeatProvideAgi::MakeTake(int amount) {
    return new PhenomenonTemporarySubAgi(amount, 600);
}

Phenomenon* STechniqueFeatProvideAgi::MakeGive(int amount) {
    return new PhenomenonTemporaryAddAgi(amount, 600);
}

// Gives some of the owner's intelligence to the target (temporarily).
class STechniqueFeatProvideInt : public STechniqueFeatProvide {
public:
    STechniqueFeatProvideInt(TechniqueParam& param) : STechniqueFeatProvide(param) {}
    virtual Phenomenon* MakeTake(int amount);
    virtual Phenomenon* MakeGive(int amount);
    virtual int Amount(SCreature* owner, SCreature* target);
    virtual int Have(SCreature* owner);
};

int STechniqueFeatProvideInt::Amount(SCreature* owner, SCreature* target) {
    int n;
    int a;
    int b;
    a = 0.5f * owner->Base()->GetBaseMind();
    n = Have(owner) - 1;
    if (a < n) {
        n = a;
    }
    b = target->mParams.mParams[2];
    int c = owner->Base()->GetBaseMind() - b;
    if (n < c) {
        c = n;
    }
    int limit = 0x7F - b;
    if (c < limit) {
        limit = c;
    }
    return limit > 0 ? limit : 0;
}

int STechniqueFeatProvideInt::Have(SCreature* owner) {
    return (u8)owner->Base()->GetMind();
}

Phenomenon* STechniqueFeatProvideInt::MakeTake(int amount) {
    return new PhenomenonTemporarySubInt(amount, 600);
}

Phenomenon* STechniqueFeatProvideInt::MakeGive(int amount) {
    return new PhenomenonTemporaryAddInt(amount, 600);
}

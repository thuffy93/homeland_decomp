// ActionTargetList::Add and ActionTarget::operator= (client/server
// CCreature.cpp, alone unk_021050 = shared unk_087CEC.cpp).
void ActionTargetList::Add(const ActionTarget& target) {
    mItems[mCount++] = target;
    if (mCount > 30) {
        while (true) {
        }
    }
}

// Each union member in turn (the members' empty assignments make each a
// field-by-field copy, as the implicit one would).
ActionTarget& ActionTarget::operator=(const ActionTarget& o) {
    mKind = o.mKind;
    mId = o.mId;
    mFlags = o.mFlags;
    unk7 = o.unk7;
    // (the move's words are copied as one block)
    struct Words {
        u32 w[4];
    };
    *(Words*)&mMove = *(const Words*)&o.mMove;
    unkA = o.unkA;
    unkB = o.unkB;
    unkC = o.unkC;
    unkD = o.unkD;
    unkE = o.unkE;
    unkF = o.unkF;
    unkG = o.unkG;
    unkH = o.unkH;
    unkI = o.unkI;
    unkJ = o.unkJ;
    unkK = o.unkK;
    unkL = o.unkL;
    unkM = o.unkM;
    unkN = o.unkN;
    unkO = o.unkO;
    unkP = o.unkP;
    unkQ = o.unkQ;
    unkR = o.unkR;
    unkS = o.unkS;
    unkT = o.unkT;
    mFace = o.mFace;
    mClones = o.mClones;
    unkU = o.unkU;
    return *this;
}

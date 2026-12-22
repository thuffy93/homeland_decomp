// ActionTargetList::Add, followed by the implicit ActionTarget::operator= (client/server
// CCreature.cpp, alone unk_021050 = shared unk_087CEC.cpp).
void ActionTargetList::Add(const ActionTarget& target) {
    mItems[mCount++] = target;
    if (mCount > 30) {
        while (true) {
        }
    }
}

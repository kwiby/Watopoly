module watopoly;

using namespace std;

// Basic Constructor
NonProperty::NonProperty(const string& name, int index): Square{name, index} {}

// Factory
unique_ptr<Square> createNonProperty(int index) {
    switch (index) {
        case 0: return make_unique<CollectOSAP>(index);
        case 2: case 17: case 33: return make_unique<SLC>(index);
        case 4: return make_unique<Tuition>(index);
        case 7: case 22: case 36: return make_unique<NeedlesHall>(index);
        case 10: return make_unique<DCTimsLine>(index);
        case 20: return make_unique<GooseNesting>(index);
        case 30: return make_unique<GoToTims>(index);
        case 38: return make_unique<CoopFee>(index);
        default: return nullptr;
    }
}

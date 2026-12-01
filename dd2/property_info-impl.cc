module watopoly;

using namespace std;

namespace {
    const array<int, 6> NO_TUITION{0, 0, 0, 0, 0, 0};

    const vector<PropertyInfo> PROPERTY_TABLE{
        // name   index  type                    block        price improv tuition (0 - 5 improvements)
        {"AL",    1,  PropertyType::Academic,  "Arts1",     40,   50,  {2, 10, 30, 90, 160, 250}},
        {"ML",    3,  PropertyType::Academic,  "Arts1",     60,   50,  {4, 20, 60, 180, 320, 450}},
        {"MKV",   5,  PropertyType::Residence, "Residence", 200,  0,   NO_TUITION},
        {"ECH",   6,  PropertyType::Academic,  "Arts2",     100,  50,  {6, 30, 90, 270, 400, 550}},
        {"PAS",   8,  PropertyType::Academic,  "Arts2",     100,  50,  {6, 30, 90, 270, 400, 550}},
        {"HH",    9,  PropertyType::Academic,  "Arts2",     120,  50,  {8, 40, 100, 300, 450, 600}},
        {"RCH",   11, PropertyType::Academic,  "Eng",       140,  100, {10, 50, 150, 450, 625, 750}},
        {"PAC",   12, PropertyType::Gym,       "Gym",       150,  0,   NO_TUITION},
        {"DWE",   13, PropertyType::Academic,  "Eng",       140,  100, {10, 50, 150, 450, 625, 750}},
        {"CPH",   14, PropertyType::Academic,  "Eng",       160,  100, {12, 60, 180, 500, 700, 900}},
        {"UWP",   15, PropertyType::Residence, "Residence", 200,  0,   NO_TUITION},
        {"LHI",   16, PropertyType::Academic,  "Health",    180,  100, {14, 70, 200, 550, 750, 950}},
        {"BMH",   18, PropertyType::Academic,  "Health",    180,  100, {14, 70, 200, 550, 750, 950}},
        {"OPT",   19, PropertyType::Academic,  "Health",    200,  100, {16, 80, 220, 600, 800, 1000}},
        {"EV1",   21, PropertyType::Academic,  "Env",       220,  150, {18, 90, 250, 700, 875, 1050}},
        {"EV2",   23, PropertyType::Academic,  "Env",       220,  150, {18, 90, 250, 700, 875, 1050}},
        {"EV3",   24, PropertyType::Academic,  "Env",       240,  150, {20, 100, 300, 750, 925, 1100}},
        {"V1",    25, PropertyType::Residence, "Residence", 200,  0,   NO_TUITION},
        {"PHYS",  26, PropertyType::Academic,  "Sci1",      260,  150, {22, 110, 330, 800, 975, 1150}},
        {"B1",    27, PropertyType::Academic,  "Sci1",      260,  150, {22, 110, 330, 800, 975, 1150}},
        {"CIF",   28, PropertyType::Gym,       "Gym",       150,  0,   NO_TUITION},
        {"B2",    29, PropertyType::Academic,  "Sci1",      280,  150, {24, 120, 360, 850, 1025, 1200}},
        {"EIT",   31, PropertyType::Academic,  "Sci2",      300,  200, {26, 130, 390, 900, 1100, 1275}},
        {"ESC",   32, PropertyType::Academic,  "Sci2",      300,  200, {26, 130, 390, 900, 1100, 1275}},
        {"C2",    34, PropertyType::Academic,  "Sci2",      320,  200, {28, 150, 450, 1000, 1200, 1400}},
        {"REV",   35, PropertyType::Residence, "Residence", 200,  0,   NO_TUITION},
        {"MC",    37, PropertyType::Academic,  "Math",      350,  200, {35, 175, 500, 1100, 1300, 1500}},
        {"DC",    39, PropertyType::Academic,  "Math",      400,  200, {50, 200, 600, 1400, 1700, 2000}}
    };
}

const vector<PropertyInfo>& getPropertyTable() {
    return PROPERTY_TABLE;
}

const PropertyInfo* findPropertyInfo(int index) {
    for (const PropertyInfo& info : PROPERTY_TABLE) {
        if (info.index == index) return &info;
    }

    return nullptr;
}

vector<string> getBlockMembers(const string& block) {
    vector<string> members;

    for (const PropertyInfo& info : PROPERTY_TABLE) {
        if (info.block == block) members.push_back(info.name);
    }

    return members;
}

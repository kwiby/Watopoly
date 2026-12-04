module watopoly;

import <string>;
import <vector>;
import :academic_building;
import :property;
import :game;
import :player;
import :monopoly_block;

using namespace std;

// Constructor
AcademicBuilding::AcademicBuilding(string name, int index, int price,
                                   int improvCost, const vector<int> &tuitionTable, shared_ptr<MonopolyBlock> block) : Property{name, index, price}, block{block}, improvements{0},
                                                                                                            improvCost{improvCost}, tuitionTable(tuitionTable) {}

bool AcademicBuilding::hasMonopoly() const
{
    return owner != nullptr && block->ownedBy(owner);
}

// Improvement methods
bool AcademicBuilding::buyImprovement()
{

    if (improvements >= MAX_IMPROVEMENTS)
        return false;
    if (mortgaged)
        return false;
    if (block->anyMortgaged())
        return false;
    if (!hasMonopoly())
        return false;
    if (owner->getMoney() < improvCost)
        return false;

    owner->pay(improvCost);
    ++improvements;
    return true;
}

bool AcademicBuilding::sellImprovement()
{
    if (improvements == 0)
        return false;

    --improvements;
    owner->receive(improvCost / 2); // Selling refunds half the improvement cost

    return true;
}

int AcademicBuilding::getTuition(Game &)
{
    int tuition = tuitionTable[improvements];

    if (improvements == 0 && hasMonopoly())
    {
        tuition = 2 * tuition;
    }

    return tuition;
}

bool AcademicBuilding::isTradable() const
{
    return !block->anyImproved();
}

bool AcademicBuilding::mortgage()
{
    if (block->anyImproved())
        return false;
    return Property::mortgage();
}

bool AcademicBuilding::isImprovable() const
{
    return true;
}

// Getters
int AcademicBuilding::getImprovements() const
{
    return improvements;
}

int AcademicBuilding::getImprovementsCost() const
{
    return improvCost;
}

MonopolyBlock *AcademicBuilding::getBlock() const
{
    return block.get();
}

// Setter
void AcademicBuilding::setImprovements(int n)
{
    if (n < 0 || n > MAX_IMPROVEMENTS)
        return;
    improvements = n;
}

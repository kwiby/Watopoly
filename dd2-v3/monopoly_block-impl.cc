module watopoly;

import <string>;
import <vector>;
import :monopoly_block;
import :academic_building;
import :property;
import :player;

using namespace std;

MonopolyBlock::MonopolyBlock(string name) : name{name} {}

void MonopolyBlock::addBuilding(AcademicBuilding *b)
{
    buildings.push_back(b);
}

bool MonopolyBlock::ownedBy(Player *p) const
{
    if (p == nullptr)
        return false;

    for (AcademicBuilding *b : buildings)
    {
        if (b->getOwner() != p)
            return false;
    }

    return true;
}

bool MonopolyBlock::anyImproved() const
{
    for (AcademicBuilding *b : buildings)
    {
        if (b->getImprovements() > 0)
            return true;
    }

    return false;
}

bool MonopolyBlock::anyMortgaged() const
{
    for (AcademicBuilding *b : buildings)
    {
        if (b->isMortgaged())
            return true;
    }

    return false;
}

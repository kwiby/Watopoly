export module watopoly:property_info;

import :square;

import <string>;
import <array>;
import <vector>;
import <memory>;

using namespace std;

// The static data of every ownable building on the board (from Table 1 of the spec).
// Board uses this table to build the board, and the Property classes can use it to
// build their monopoly blocks.

export enum class PropertyType {
    Academic,
    Residence,
    Gym
};

export struct PropertyInfo {
    string name;
    int index; // Position on the board.
    PropertyType type;
    string block; // Monopoly block (e.g. "Arts1"). Residences => "Residence", Gyms => "Gym".
    int price; // Purchase cost.
    int improvCost; // Cost of one improvement (0 for residences and gyms).
    array<int, 6> tuition; // Tuition with 0 - 5 improvements (all 0 for residences and gyms).
};

// All 28 ownable buildings, in the order that they occur around the board.
export const vector<PropertyInfo>& getPropertyTable();

// Returns the info of the building at the given board index (nullptr => not an ownable building).
export const PropertyInfo* findPropertyInfo(int index);

// Returns the names of all the buildings in the given monopoly block (in board order).
export vector<string> getBlockMembers(const string& block);

// Factory used by Board to construct the ownable squares.
// !! Implemented by the Property module (AcademicBuilding / Residence / Gym), NOT by Board. !!
// It should return a new AcademicBuilding, Residence, or Gym depending on info.type.
export unique_ptr<Square> createProperty(const PropertyInfo& info);

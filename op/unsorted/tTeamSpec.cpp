// Unit:      unsorted/tTeamSpec.cpp
// Functions: 0x00529b82 to 0x00529c13, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tStrength.h"

#include <string>

// HYPOTHESIS: only the members the destructor destroys are known; the gaps between them hold
// data with no destructor. The 18 strings' destructor is folded with others of the same code.
class tTeamSpec
{
public:
	virtual ~tTeamSpec(); // 0x00529c13

	std::string field_0x4;
	char field_0x14[0x14];
	tStrength field_0x28;
	char field_0x4c[0x8];
	std::string field_0x54;
	std::string field_0x64[18];
};

// FUNCTION: STARFLEETOP 0x00529b9e ??0tStrength@@QAE@ABV0@@Z

// MATCH-ONLY: never called; it makes the compiler emit tStrength's copy constructor here.
void fn_00529b9e_emit(const tStrength &other)
{
	tStrength copy(other);
}

// FUNCTION: STARFLEETOP 0x00529c13
tTeamSpec::~tTeamSpec()
{
}

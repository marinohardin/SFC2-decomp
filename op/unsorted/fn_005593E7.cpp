// Unit:      unsorted/fn_005593E7.cpp
// Functions: 0x005593e7 to 0x005593e7, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the owner of this by-value getter is not known (the symbol table takes the name of
// the tID it builds); the body copies a tID held at 0x18. The names are placeholders.
class fn_005593e7_owner
{
public:
	nDatabase::tID fn_005593e7() const;

	char m_00[0x18];
	nDatabase::tID m_18;
};

// FUNCTION: STARFLEETOP 0x005593e7
nDatabase::tID fn_005593e7_owner::fn_005593e7() const
{
	return m_18;
}

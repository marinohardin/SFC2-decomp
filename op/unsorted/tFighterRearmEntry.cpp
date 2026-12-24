// Unit:      unsorted/tFighterRearmEntry.cpp
// Functions: 0x0048eb9f to 0x0048ed63, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tVisGroup.h"

void fn_004d3306( long arg1 );

// HYPOTHESIS: laid out as tShuttleConversionEntry: +0xd4 is a control name.
class tFighterRearmEntry : public tVisGroup
{
public:
	virtual ~tFighterRearmEntry();
	// HYPOTHESIS: a member (the destructor calls it with this still in place).
	void fn_0048ecde( int x, int y );

	char m_szD4[0x20];
};

// FUNCTION: STARFLEETOP 0x0048ed47
// FUNCTION: STARFLEETOP 0x0048ed63
tFighterRearmEntry::~tFighterRearmEntry()
{
	fn_0048ecde( 32000, 32000 );
	fn_004d3340( m_szD4 );
	fn_004d3306( (long) m_szD4 );
}

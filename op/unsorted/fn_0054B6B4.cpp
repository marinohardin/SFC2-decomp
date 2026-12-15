// Unit:      unsorted/fn_0054B6B4.cpp
// Functions: 0x0054b6b4 to 0x0054b6cf, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tHexPoint.h"
#include "unsorted/tMetaClientMapPanel.h"

// HYPOTHESIS: the owner is unknown; it holds a tHexPoint at +0x10, returned by value; tMetaClientMapQueue::fn_0054b6cf below sets the same member.
class fn_0054b6b4_owner
{
public:
	tHexPoint fn_0054b6b4() const;

	char	pad00[0x10];
	tHexPoint	m_10;
};

// FUNCTION: STARFLEETOP 0x0054b6b4
tHexPoint fn_0054b6b4_owner::fn_0054b6b4() const
{
	return m_10;
}

// HYPOTHESIS: the header gives the argument as a long; it is the source tHexPoint, assigned
// with tHexPoint's operator= (0x005b69b0) to the member at +0x10.
// FUNCTION: STARFLEETOP 0x0054b6cf
void tMetaClientMapQueue::fn_0054b6cf( long arg )
{
	((tMetaClientMapMember *)( field_0 + 0x10 ))->fn_005b69b0( (void *)arg );
}

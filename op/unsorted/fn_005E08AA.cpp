// Unit:      unsorted/fn_005E08AA.cpp

#include "Common/Database/DatabaseID.h"
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the owner is unknown; the destructor shows an ID at +4 and a point at +0x18.
class fn_005e0d95_class
{
public:
	~fn_005e0d95_class();

	int m_00;
	nDatabase::tID m_04;
	int m_14;
	tHexPoint m_18;
};

// FUNCTION: STARFLEETOP 0x005e0d95
fn_005e0d95_class::~fn_005e0d95_class()
{
}

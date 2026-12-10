// Unit:      unsorted/tShuttleConversionEntry.cpp
// Functions: 0x0048e7be to 0x0048ea03, 8 in op/UNITS.tsv

#include "unsorted/fn_004D3143.h"
#include "unsorted/tVisGroup.h"

void fn_004d3306( long arg1 );

// HYPOTHESIS: only what the destructor reads is declared: the base is the one whose destructor
// it calls, and +0xd4 is a control name whose length is not recovered.
class tShuttleConversionEntry : public tVisGroup
{
public:
	virtual ~tShuttleConversionEntry();
	// HYPOTHESIS: a member (the destructor calls it with this still in place).
	void fn_0048e947( int x, int y );

	char m_szD4[0x40];
};

// FUNCTION: STARFLEETOP 0x0048e9e7
// FUNCTION: STARFLEETOP 0x0048ea03
tShuttleConversionEntry::~tShuttleConversionEntry()
{
	fn_0048e947( 32000, 32000 );
	fn_004d3340( m_szD4 );
	fn_004d3306( (long) m_szD4 );
}

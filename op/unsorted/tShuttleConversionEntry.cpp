// Unit:      unsorted/tShuttleConversionEntry.cpp
// Functions: 0x0048e7be to 0x0048ea03, 8 in op/UNITS.tsv

#include "unsorted/fn_004D3143.h"
#include "unsorted/tVisGroup.h"

void fn_004d3306( long arg1 );

// HYPOTHESIS: +0xd4 is a control name. The constructor stores its first argument at +0xf4.
class tShuttleConversionEntry : public tVisGroup
{
public:
	virtual ~tShuttleConversionEntry();
	// HYPOTHESIS: a member (the destructor calls it with this still in place).
	void fn_0048e947( int x, int y );

	char m_szD4[0x20];
	char pad_f4[4];
	// HYPOTHESIS: the first object takes a position through slot 6, the second supplies its origin.
	tObjBase *field_f8;
	tObjBase *field_fc;
	char pad_100[8];
	int field_108;
	int field_10c;
	char pad_110[4];
};

// FUNCTION: STARFLEETOP 0x0048e947
void tShuttleConversionEntry::fn_0048e947( int x, int y )
{
	field_108 = (short)y;
	field_10c = (short)x;
	if ( field_f8 )
		field_f8->vfunction7( (short)x + field_fc->field_3C.x, (short)y + field_fc->field_3C.y );
}

// FUNCTION: STARFLEETOP 0x0048e9e7
// FUNCTION: STARFLEETOP 0x0048ea03
tShuttleConversionEntry::~tShuttleConversionEntry()
{
	fn_0048e947( 32000, 32000 );
	fn_004d3340( m_szD4 );
	fn_004d3306( (long) m_szD4 );
}

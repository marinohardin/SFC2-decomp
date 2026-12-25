// Unit:      unsorted/tStaticText.cpp
// Functions: 0x0068a840 to 0x0068ae20, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tVisStateObject.h"
#include "unsorted/tFleetEntry.h"	// tVisNotifiee

class tSurface;

// HYPOTHESIS: an eight-byte value built from a rectangle by its constructor (0x006868b0) and
// passed by value to 0x0068a700; its members are not known.
class fn_006868b0
{
public:
	fn_006868b0( const tRect *rect );
	// HYPOTHESIS: declared, so the value is built in place in the argument.
	fn_006868b0( const fn_006868b0 &other );
	int field_00;
	int field_04;
};

// HYPOTHESIS: the object at tStaticText +0xd4, which draws the text on a surface; only the
// member called here is declared, and where it ends is not known.
class fn_0068a700_Object
{
public:
	void fn_0068a700( tSurface *surface, const tString &text, fn_006868b0 place, int a,
		const tRect *area );
};

// HYPOTHESIS: a tVisStateObject and, at +0x70, a tVisNotifiee. Only the members the functions
// here need; the class is declared nowhere else.
class tStaticText : public tVisStateObject, public tVisNotifiee
{
public:
	virtual ~tStaticText();
	tStaticText *scalar_deleting_destructor( unsigned char flags );
	virtual void vfunction8( const tRect *area );
	virtual void vfunction24( const tString &s );
	void fn_0068acf0( tString text );

	unsigned char field_A0[ 0xac - 0xa0 ];
	tString field_AC;	// HYPOTHESIS: the text shown
	fn_0068a700_Object field_D4;
};

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x0068a900
tStaticText *tStaticText::scalar_deleting_destructor( unsigned char flags )
{
	this->tStaticText::~tStaticText();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0068ad70
void tStaticText::vfunction8( const tRect *area )
{
	if ( field_AC.mStrLen() && field_14 )
		field_D4.fn_0068a700( field_14, field_AC, fn_006868b0( &field_34 ), 0, area );
}

// FUNCTION: STARFLEETOP 0x0068adc0
void tStaticText::vfunction24( const tString &s )
{
	fn_0068acf0( s );
}

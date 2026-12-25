// Unit:      unsorted/tStaticText.cpp
// Functions: 0x0068a840 to 0x0068ae20, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define fn_tStaticText_cpp	// MATCH-ONLY: shows this unit tVisStateObject's inline twin constructor
#include "unsorted/tVisStateObject.h"
#include "unsorted/tFleetEntry.h"	// tVisNotifiee
#include "unsorted/fn_0068a440_Object.h"
#include "unsorted/tValueI.h"
#include "unsorted/c_00692f60_Error.h"	// g_0083b344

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

// HYPOTHESIS: a tVisStateObject and, at +0x70, a tVisNotifiee. Only the members the functions
// here need; the class is declared nowhere else.
class tStaticText : public tVisStateObject, public tVisNotifiee
{
public:
	tStaticText();
	virtual ~tStaticText();
	tStaticText *scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: a virtual of the class, as tSFCStatic's vfunction43 (0x004cc59e): the value of the
	// notifier the text follows, as a string.
	tString fn_0068a920();
	virtual void vfunction8( const tRect *area );
	virtual void vfunction24( const tString &s );
	void fn_0068acf0( tString text );

	int field_A0;
	int field_A4;
	unsigned int field_A8;	// HYPOTHESIS: a colour
	tString field_AC;	// HYPOTHESIS: the text shown
	fn_0068a440_Object field_D4;	// draws the text
};

// FUNCTION: STARFLEETOP 0x0068a840
tStaticText::tStaticText() : tVisStateObject( fn_kInlineTwin )
{
	field_A0 = 0;
	field_A4 = 0;
	field_A8 = 0x80000000;
}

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

// FUNCTION: STARFLEETOP 0x0068a920
tString tStaticText::fn_0068a920()
{
	if ( field_0x4 )
	{
		tValueI<tString> *string = dynamic_cast< tValueI<tString> * >( field_0x4 );
		if ( string )
			return string->m18;

		tValue<long> *integer = dynamic_cast< tValue<long> * >( field_0x4 );
		if ( integer )
		{
			tString text;
			text.mAppendInt32s( (long)*integer, 1 );
			return text;
		}
	}
	return g_0083b344;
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

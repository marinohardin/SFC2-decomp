// Unit:      unsorted/tStaticText.cpp
// Functions: 0x0068a840 to 0x0068ae20, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define fn_tStaticText_cpp	// MATCH-ONLY: shows this unit tVisStateObject's inline twin constructor
#include "unsorted/tVisStateObject.h"
#include "unsorted/tFleetEntry.h"	// tVisNotifiee
#include "unsorted/fn_0068a440_Object.h"
#include "unsorted/tAsset.h"
#include "unsorted/tValueI.h"
#include "unsorted/c_00692f60_Error.h"	// g_0083b344

class tSurface;

// The class is in unsorted/fn_006868b0.h; empty lines keep the line numbers.
#include "unsorted/fn_006868b0.h"










// The class is in unsorted/tStaticText.h; empty lines keep the line numbers.
#include "unsorted/tStaticText.h"
#include "unsorted/tSFCStatic.h"






















// FUNCTION: STARFLEETOP 0x0068a840
tStaticText::tStaticText() : tVisStateObject( fn_kInlineTwin )
{
	field_A0 = 0;
	field_A4 = 0;
	field_A8 = 0x80000000;
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor.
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

// HYPOTHESIS: scored as partial only because the function list ends it after 55 bytes, inside the
// instruction at 0x0068aa66; all the code before that is equal, the rest (cases 1 and 3) is not checked.
// MATCH-ONLY: slot 43 is called through tSFCStatic, which has the same bases and slots; this
// class's own slot 43 (0x0068a920) is declared non-virtual.
// FUNCTION: STARFLEETOP 0x0068aa30
void tStaticText::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
	case 3:
		fn_0068acf0( ( (tSFCStatic *)this )->vfunction43() );
		break;
	case 2:
		fn_0068acf0( tString( "" ) );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0068aa90
tStaticText::~tStaticText()
{
}

// HYPOTHESIS: their types, as in unsorted/fn_00686000.cpp.
extern int g_00c6939c;
extern int g_00883600;

int fn_00674170( const tString &text );	// HYPOTHESIS: makes an id for a text that names none

// FUNCTION: STARFLEETOP 0x0068ab30
void tStaticText::fn_0068ab30( const fn_0068a440_Object &text )
{
	{
		// The original destroys the copy before it goes on.
		fn_0068a440_Object copy( text );
		field_D4 = copy;
	}
	field_D4.fn_0068a3d0( g_00c6939c );
	field_D4.fn_0068a3d0( g_00883600 );
	if ( field_D4.field_38 == 0 && field_D4.field_0.mStrLen() )
		field_D4.field_38 = fn_00674170( field_D4.field_0 );
	if ( field_D4.field_38 )
	{
		int id = field_D4.field_38;
		static tString sEmpty( g_0083b344 );
		field_AC = g_00c690d0 ? g_00c690d0->fn_006740f0( id ) : sEmpty;
	}
}

// FUNCTION: STARFLEETOP 0x0068ac60
void tStaticText::vfunction37( tAsset *asset )
{
	tStaticTextAsset *text = dynamic_cast< tStaticTextAsset * >( asset );
	// The original tests the asset here, not the result of the cast (as in 0x004cc48a).
	if ( asset )
	{
		field_34.mSet( 0, 0, text->field_5C, text->field_5E );
		field_48 = asset->field_04;
		// HYPOTHESIS: the asset's members from +0x60 are one text object (tAsset.h).
		fn_0068ab30( *(const fn_0068a440_Object *)&text->field_60 );
		if ( field_D4.field_38 == 0 )
			m08 = field_D4.field_0;
		if ( m08.mStrLen() )
			fn_00684920( m08 );
	}
}

// FUNCTION: STARFLEETOP 0x0068acf0
bool tStaticText::fn_0068acf0( tString text )
{
	field_AC = text;
	if ( field_0C && !field_34.mIsEmpty() )
		field_0C->vfunction32( &field_34 );
	return true;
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

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0068ae10
void fn_0068ae10()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0068ae20 ??_EtStaticText@@WHA@AEPAXI@Z

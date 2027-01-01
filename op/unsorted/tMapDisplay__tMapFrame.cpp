#include "unsorted/tVisObject.h"
#include "Tiger/tstring.h"
// MATCH-ONLY: this unit sees tMapFrame's base (the header says why the others do not).
#define TMAPFRAME_FROM_TOBJBASE
#include "unsorted/tMapDisplay__tMapFrame.h"
#include "unsorted/tApplication.h"
#include "unsorted/fn_0046b6ac_Object.h"

// FUNCTION: STARFLEETOP 0x0046c3ed
tMapDisplay::tMapFrame::tMapFrame( fn_0046b6ac_Object* owner )
{
	field_60 = owner;
}

// FUNCTION: STARFLEETOP 0x0046c408
void tObjBase::vfunction1( unsigned int n )
{
	field_40 = ( ( n & 1 ) << 3 ) | ( field_40 & ~8 );
	if ( ( field_40 & 8 ) && field_0C )
	{
		field_0C->vfunction1( ( field_40 << 28 ) >> 31 );
	}
}

// FUNCTION: STARFLEETOP 0x0046c436
int tObjBase::vfunction10()
{
	if ( field_0C && field_0C->field_30 == this && !field_30 )
	{
		return 1;
	}
	return 0;
}

// HYPOTHESIS: the class is the one the symbol table gives for the vftable slot.
// FUNCTION: STARFLEETOP 0x0046c44f
bool tApplication::fn_0046c44f()
{
	return false;
}

class tString;	// the global at 0x00c692a8, defined in fn_0067C310.cpp
extern tString g_00c692a8;

// FUNCTION: STARFLEETOP 0x0046c452
void *tObjBase::vfunction23()
{
	return &g_00c692a8;
}

// FUNCTION: STARFLEETOP 0x0046c458
bool tObjBase::vfunction29( int a, int *b )
{
	*b = 0;
	return false;
}

// FUNCTION: STARFLEETOP 0x0046c464
bool tObjBase::vfunction28( int a, tString *b )
{
	*b = "";
	return false;
}

// FUNCTION: STARFLEETOP 0x0046c477
tRect tObjBase::vfunction34( tRect r )
{
	return r;
}

// The compiler-made deleting destructors of the frame and of its base.
// FUNCTION: STARFLEETOP 0x0046c4a0 ??_GtMapFrame@tMapDisplay@@UAEPAXI@Z

// The frame's implicit destructor, which only stores the base's vftable.
// FUNCTION: STARFLEETOP 0x0046c4bc ??1tMapFrame@tMapDisplay@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0046c4c3 ??_GtObjBase@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0046c4e0
void tMapDisplay::tMapFrame::vfunction8( const tRect *area )
{
	field_60->fn_0046c34f( field_14, area );
}

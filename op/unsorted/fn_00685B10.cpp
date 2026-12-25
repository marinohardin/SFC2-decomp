// Unit:      unsorted/fn_00685B10.cpp
// Functions: 0x00685b10 to 0x00685fc0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TVISSTATEOBJECT_STATE_MEMBERS 1
#include "unsorted/tControl.h"

// FUNCTION: STARFLEETOP 0x00685b10
void tVisStateObject::fn_00685b10( bool a )
{
	if ( a )
	{
		if ( vfunction14() )
			goto done;
		field_68 |= 1;
	}
	else
	{
		if ( !vfunction14() )
			goto done;
		field_68 -= 1;
	}
	// MATCH-ONLY: a block, so that the jumps to done skip no initialization.
	{
		for ( tObjBase *p = field_24; p; p = p->field_04 )
			p->vfunction15( a );
		( (tControl *)this )->vfunction42();
	}
done:
	tObjBase::vfunction15( a );
}

// FUNCTION: STARFLEETOP 0x00685b70
void tVisStateObject::fn_00685b70( bool a )
{
	if ( a )
	{
		if ( vfunction16() )
			return;
		field_68 |= 4;
	}
	else
	{
		if ( !vfunction16() )
			return;
		field_68 -= 4;
	}
	for ( tObjBase *p = field_24; p; p = p->field_04 )
		p->vfunction17( a );
	( (tControl *)this )->vfunction42();
}

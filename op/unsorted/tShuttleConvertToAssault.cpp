#include "unsorted/tShuttleConversionBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShadowBase.h"

// HYPOTHESIS: true when the count the ship's system object returns for 1 is at least four.
// FUNCTION: STARFLEETOP 0x004aa6ef
bool tShuttleConvertToAssault::vfunction3()
{
	if( tShuttleConversionBase::vfunction3() )
	{
		tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f( field_0c );
		if( ship )
		{
			fn_004a9803_Object *system = ((fn_004a99eb_Object *)ship->field_0xad4)->vfunction84();
			if( system )
				return system->fn_004380e2( 1 ) >= 4;
		}
	}
	return false;
}

// HYPOTHESIS: the conversion takes four from the count the ship's system object returns for 1.
// FUNCTION: STARFLEETOP 0x004aa734
bool tShuttleConvertToAssault::vfunction4()
{
	if( vfunction3() )
	{
		tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f( field_0c );
		if( ship )
		{
			fn_004a9803_Object *system = ((fn_004a99eb_Object *)ship->field_0xad4)->vfunction84();
			if( system )
			{
				system->fn_00437a2f( system->fn_004380e2( 1 ) - 4, true );
				return tShuttleConversionBase::vfunction4();
			}
		}
	}
	return false;
}

// HYPOTHESIS: undoing the conversion gives the four back.
// FUNCTION: STARFLEETOP 0x004aa78a
void tShuttleConvertToAssault::vfunction5()
{
	if( !field_14 )
	{
		tShuttleConversionBase::vfunction5();
		tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f( field_0c );
		if( ship )
		{
			fn_004a9803_Object *system = ((fn_004a99eb_Object *)ship->field_0xad4)->vfunction84();
			if( system )
				system->fn_00437a2f( system->fn_004380e2( 1 ) + 4, true );
		}
	}
}

// FUNCTION: STARFLEETOP 0x004aa7d5
// FUNCTION: STARFLEETOP 0x004aa7f1
tShuttleConvertToAssault::~tShuttleConvertToAssault()
{
}

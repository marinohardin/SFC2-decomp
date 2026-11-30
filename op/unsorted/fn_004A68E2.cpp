//	fn_004A68E2.cpp: tNotifiee's member between the shadow classes' notifications; original file unknown.

#include "unsorted/tNotifiee.h"
#include "unsorted/tValueBase.h"

// FUNCTION: STARFLEETOP 0x004a68e2
void tNotifiee::fn_004a68e2( tNotifier *aNotifier )
{
	if ( field_0x4 )
		field_0x4->fn_00671410( this );
	aNotifier->fn_00671300( this );
	field_0x4 = aNotifier;
}

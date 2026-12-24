// Unit:      unsorted/tAILServeCallBack.cpp
// Functions: 0x0050eb4f to 0x0050eb4f, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSndMgr_Miles.h"

extern double g_00c7c148;	// the current time

// FUNCTION: STARFLEETOP 0x0050eb4f
// Serves Miles while slot 31 of the sound manager returns zero.
void tAILServeCallBack::Callback( long result )
{
	field_4 = 1;
	while ( !field_8->vfunction31() )
	{
		double now = g_00c7c148;
		if ( now - field_8->field_8 >= 150000.0 )
		{
			field_8->field_8 = now;
			AIL_serve();
		}
		Sleep( 50 );
	}
	field_4 = 0;
}

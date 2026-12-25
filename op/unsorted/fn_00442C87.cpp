// Unit:      unsorted/fn_00442C87.cpp
// Functions: 0x00442c87 to 0x00442e9d, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/fn_004432c7_Object.h"
#include "unsorted/tNetMsg_kGetPercentAtMark_Trigger.h"
#include "unsorted/tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE.h"

// FUNCTION: STARFLEETOP 0x00442c87
void fn_004432c7_Object::fn_00442c87()
{
	if( field_0x4 == -1 && field_0x8 )
		// HYPOTHESIS: field_0x8 points at an object whose ID sits at +0x1c.
		field_0x4 = ((int *)field_0x8)[7];
	for( std::vector<void*>::iterator it = field_0xc.begin(); it != field_0xc.end(); )
	{
		Data *request = (Data *)*it;
		// HYPOTHESIS: this callee and 0x00443f00 are claimed on message classes, but run on this object.
		int whole = ((tNetMsg_kGetPercentAtMark_Trigger *)this)->fn_0044337b( request->field_0x0 );
		if( whole )
		{
			float percent = (float)(fn_00443333( request->field_0x0, true ) / whole);
			if( request->field_0x8 )
			{
				if( percent <= request->field_0x4 )
				{
					// MATCH-ONLY: the second argument is a float, but 0x00443f00 is claimed with an int.
					(((tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE *)this)->*(void (tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE::*)( int, float ))&tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE::fn_00443f00)( request->field_0x0, percent );
					delete (Data *)*it;
					it = field_0xc.erase( it );
					continue;
				}
			}
			else
			{
				if( percent >= request->field_0x4 )
				{
					(((tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE *)this)->*(void (tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE::*)( int, float ))&tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE::fn_00443f00)( request->field_0x0, percent );
					delete (Data *)*it;
					it = field_0xc.erase( it );
					continue;
				}
			}
		}
		++it;
	}
}

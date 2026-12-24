// unsorted/tTransporterButton.cpp: tTransporterButton.
// Unit:      unsorted/tTransporterButton.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tTransporterButton.h"
#include "unsorted/tShuttleBaySystem.h"

// FUNCTION: STARFLEETOP 0x004d6e12
void tTransporterButton::vfunction43( tPoint pt )
{
	if (field_180)
	{
		if (field_70 == 0)
		{
			// MATCH-ONLY: the original calls 0x0044ea1e directly, tShuttleBaySystem's body, on
			// the transporters; HYPOTHESIS: the two classes' identical functions were folded.
			((tShuttleBaySystem *)field_180)->tShuttleBaySystem::vfunction124( field_184 );
			field_70 = 1;
		}
		else
			field_70 = 0;
		vfunction42();
		fn_0045f4c2();
	}
}

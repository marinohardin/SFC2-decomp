//	tState_Namespace_Tactical__tCameraMgrEx.cpp: tCameraMgrEx, the tactical camera manager.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tState_Tactical.h"

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004af347
void tCameraMgrEx::vfunction15( int arg1 )
{
	field_1e8 = arg1;
}

// FUNCTION: STARFLEETOP 0x004af354
int tCameraMgrEx::vfunction16()
{
	return field_1e8;
}

}	// namespace tState_Namespace_Tactical

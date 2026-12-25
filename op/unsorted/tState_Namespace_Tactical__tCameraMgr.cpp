//	tState_Namespace_Tactical__tCameraMgr.cpp: the deleting destructor of tCameraMgr.
// Unit:      unsorted/tState_Namespace_Tactical__tCameraMgr.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tState_Tactical.h"

// The implicit deleting destructor, with the inline destructor expanded in it.
// FUNCTION: STARFLEETOP 0x004add65 ??_GtCameraMgr@tState_Namespace_Tactical@@UAEPAXI@Z

// MATCH-ONLY: never called; the non-virtual destructor call stores the class's vftable, which
// makes VC6 emit the function above.
namespace tState_Namespace_Tactical
{
void fn_004add65_use( tCameraMgr *p )
{
	p->tCameraMgr::~tCameraMgr();
}
}

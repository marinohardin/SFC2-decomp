//	tState_Namespace_Tactical__tCamera.cpp: the deleting destructor of tCamera.
// Unit:      unsorted/tState_Namespace_Tactical__tCamera.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tState_Tactical.h"
#include "unsorted/tObject_00918888.h"

// The implicit deleting destructor, with the inline destructor expanded in it.
// FUNCTION: STARFLEETOP 0x004add82 ??_GtCamera@tState_Namespace_Tactical@@UAEPAXI@Z

// MATCH-ONLY: never called; the non-virtual destructor call stores the class's vftable, which
// makes VC6 emit the function above.
namespace tState_Namespace_Tactical
{
void fn_004add82_use( tCamera *p )
{
	p->tCamera::~tCamera();
}
}

extern tState_Namespace_Tactical::tCameraMgrEx g_00918890;

// MATCH-ONLY: an address written directly is stored in the image; the original stores it at run
// time, as a value returned by an inline function is.
inline tObject_00918888 *fn_emit_004adda4( tState_Namespace_Tactical::tCameraMgrEx *camera )
{
	return (tObject_00918888 *)camera;
}

// HYPOTHESIS: points at the one camera manager (0x00918890), under the type its users declare.
// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define gObject_00918888_VALUE fn_emit_004adda4( &g_00918890 )
// FUNCTION: STARFLEETOP 0x004adda4
tObject_00918888 *gObject_00918888 = gObject_00918888_VALUE;

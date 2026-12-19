#include "unsorted/t3DVisual_Sun.h"

// MATCH-ONLY: the class has no destructor of its own in the original (the compiler's implicit
// one; 0x0042f34a is the body it calls, which stores t3DVisual's vtable); this empty body only
// makes the compiler emit the deleting destructor and that body.
// FUNCTION: STARFLEETOP 0x0042f32e
// FUNCTION: STARFLEETOP 0x0042f34a
t3DVisual_Sun::~t3DVisual_Sun()
{
}

t3DVisual_Sun::t3DVisual_Sun()
{
}

// FUNCTION: STARFLEETOP 0x0042f351
float t3DVisual_Sun::vfunction10()
{
	return 60.0f;
}

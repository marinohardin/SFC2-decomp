#include "unsorted/t3DVisual_Sun.h"

// MATCH-ONLY: the class has no destructor of its own in the original (the compiler's implicit
// one, which calls t3DVisual's out-of-line destructor); this empty body only makes the compiler
// emit the deleting destructor. Exact at 100%.
// FUNCTION: STARFLEETOP 0x0042f32e
t3DVisual_Sun::~t3DVisual_Sun()
{
}

t3DVisual_Sun::t3DVisual_Sun()
{
}

#include "unsorted/tFx_ADDBlast.h"

// FUNCTION: STARFLEETOP 0x004ec5c3
void tFx_ADDBlast::vfunction13()
{
	tPoint3 delta = m58 - m28;
	m10 = delta.mLength() * 0.5f;
}

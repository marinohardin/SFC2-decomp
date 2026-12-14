#include "unsorted/tFx_Organian.h"

// HYPOTHESIS: a float global at this address, not a literal.
extern float g_007aa800;

// FUNCTION: STARFLEETOP 0x004ffaf3
tFx_Organian::tFx_Organian()
{
	field_20.mSet( 0.0f, 0.0f, 0.0f );
	field_2c = 0.0f;
	fn_004ffac8();
}

// FUNCTION: STARFLEETOP 0x004ffb3b
float tFx_Organian::vfunction14()
{
	return g_007aa800;
}

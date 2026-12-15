#include "Tiger/tstring.h"

// HYPOTHESIS: the static is a tString built from a literal. The class is in
// unsorted/tFx_Shockwave2.h; empty lines keep the line numbers.
#include "unsorted/tFx_Shockwave2.h"





// FUNCTION: STARFLEETOP 0x00506f07
tFx_Shockwave2* fn_00506f07()
{
	static tString s_name("");
	return new tFx_Shockwave2;
}

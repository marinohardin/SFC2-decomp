#include "unsorted/tPPD.h"

// HYPOTHESIS: a byte table of seven entries, indexed by vfunction114's first argument.
extern unsigned char g_00857508[];

// FUNCTION: STARFLEETOP 0x004ea993
float tPPD::vfunction114(unsigned char param_1, int param_2, int param_3)
{
	if (param_1 >= 7)
		return 0.0f;
	return g_00857508[param_1];
}

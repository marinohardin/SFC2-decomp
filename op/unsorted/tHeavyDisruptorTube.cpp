#include "unsorted/tHeavyDisruptorTube.h"

// The original loads the separate 20.0f constant at 0x007a7560.
extern const float g_007a7560;

// FUNCTION: STARFLEETOP 0x004df7ca
float tHeavyDisruptorTube::vfunction119()
{
	return g_007a7560;
}

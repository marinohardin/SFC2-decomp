#include "unsorted/tSFCRadio.h"

// FUNCTION: STARFLEETOP 0x004bf1d1
void tSFCRadio::fn_004bf1d1()
{
	if (field_104 != 0)
		((tRadioGroup *)field_104)->vfunction21(0);
	field_104 = 0;
	field_10c = 0;
	field_108 = 0;
}

#include "unsorted/tSFCRadio.h"
#include "unsorted/tValueBtn.h"
#include "unsorted/tFlasher.h"

// FUNCTION: STARFLEETOP 0x004bf0e0
bool tSFCRadio::vfunction31_for_tVisGroup(int *param_1)
{
	if (param_1[0] == 9)
	{
		tVisObject *sender = (tVisObject *)param_1[4];
		tVisObject *cur = (tVisObject *)field_104;
		if (sender != cur)
		{
			bool found = false;
			for (tVisObject *child = field_24; child != 0 && !found; child = child->field_04)
			{
				if (child == sender)
					found = true;
			}
			if (found)
				fn_004bf1d1();
		}
		else
		{
			tFlasher *flasher = dynamic_cast<tFlasher *>((tValueBtn *)cur);
			if (flasher != 0)
				flasher->vfunction2(false);
		}
	}
	return tRadioGroup::vfunction31_for_tVisGroup(param_1);
}

// FUNCTION: STARFLEETOP 0x004bf1d1
void tSFCRadio::fn_004bf1d1()
{
	if (field_104 != 0)
		((tRadioGroup *)field_104)->vfunction21(0);
	field_104 = 0;
	field_10c = 0;
	field_108 = 0;
}

#include "unsorted/tSFCRadio.h"
#include "unsorted/tValueBtn.h"
#include "unsorted/tFlasher.h"
#include "unsorted/tVarImageBtn.h"

// MATCH-ONLY: constructs one so that this unit emits the vftable, and with it the two below.
void fn_emit_004bf086()
{
	new tSFCRadio;
}

// FUNCTION: STARFLEETOP 0x004bf086 ??_GtSFCRadio@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004bf0a2 ??1tSFCRadio@@UAE@XZ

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

// FUNCTION: STARFLEETOP 0x004bf152
tVarImageBtn *tSFCRadio::fn_004bf152( long arg1 )
{
	tString name( (const char *)arg1 );
	for (tVisObject *child = field_24; child != 0; child = child->field_04)
	{
		tVarImageBtn *button = dynamic_cast<tVarImageBtn *>((tObjBase *)child);
		if (button != 0 && name == button->m08)
			return button;
	}
	return 0;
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

// FUNCTION: STARFLEETOP 0x004bf200
void tSFCRadio::fn_004bf200(int n)
{
	if (n <= 0 || (unsigned int)n > (unsigned int)field_110)
		return;

	tVisObject *cur = field_24;
	int count = 1;
	while (cur->field_04 != 0)
	{
		cur = cur->field_04;
		count++;
	}
	if (n > count)
		return;

	for (int i = 1; cur != 0 && i < n; i++)
		cur = cur->field_08;
	if (cur != (tVisObject *)field_104)
	{
		fn_004bf1d1();
		field_104 = (int)cur;
		((tRadioGroup *)cur)->vfunction21(1);
		field_10c = n;
	}
}

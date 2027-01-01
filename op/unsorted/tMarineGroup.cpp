#include "unsorted/tMarineGroup.h"
#include "unsorted/c_0046aa10_msg.h"

// The implicit destructor and the deleting form, emitted with the vftables.
// FUNCTION: STARFLEETOP 0x004bf41e ??_GtMarineGroup@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004bf43a ??1tMarineGroup@@UAE@XZ

// FUNCTION: STARFLEETOP 0x004bf478
bool tMarineGroup::vfunction31_for_tVisGroup(int *param_1)
{
	bool ret = tRadioGroup::vfunction31_for_tVisGroup(param_1);
	if (ret && param_1[0] == 9)
	{
		c_0046aa10_message msg;
		msg.id = 0x1007b;
		fn_0046aa2b(&msg);
		if (field_104 != 0)
			((tRadioGroup *)field_104)->vfunction21(0);
		field_104 = 0;
		field_10c = 0;
		field_108 = 0;
	}
	return ret;
}

// MATCH-ONLY: never called; constructing one makes VC6 emit the class's vftable here.
tMarineGroup* fn_new_marine_group()
{
	return new tMarineGroup;
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004bf531 ??_EtMarineGroup@@WNE@AEPAXI@Z

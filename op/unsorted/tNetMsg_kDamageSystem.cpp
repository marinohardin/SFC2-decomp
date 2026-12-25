#include "unsorted/tNetMsg_kDamageSystem.h"









// FUNCTION: STARFLEETOP 0x00442eaf
const tNetMsg::tMapItem *tNetMsg_kDamageSystem::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kDamageSystem, field_0x4),
		MAKE_NMMI(tNetMsg_kDamageSystem, field_0x8),
		{	0, 0	}	// Terminator
	};
	return(map);
}

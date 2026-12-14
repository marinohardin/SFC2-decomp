#include "unsorted/kNetMsg_CreatePhysicalEntity.h"

// FUNCTION: STARFLEETOP 0x0045b267
const tNetMsg::tMapItem *kNetMsg_CreatePhysicalEntity::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(kNetMsg_CreatePhysicalEntity, field_0x4),
		MAKE_NMMI(kNetMsg_CreatePhysicalEntity, field_0x8),
		MAKE_NMMI(kNetMsg_CreatePhysicalEntity, field_0xc),
		{	0, 0	}	// Terminator
	};
	return(map);
}

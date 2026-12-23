//	tShipSystemsInfo: the SDK's ship-system event message.
//	Evidence:  SDK header (scriptstructs.h)

#include "unsorted/tShipSystemsInfo.h"

// FUNCTION: STARFLEETOP 0x0052bd80
const tNetMsg::tMapItem *tShipSystemsInfo::mGetMap(void) const
{
	static	tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tShipSystemsInfo,fAction),
		MAKE_NMMI(tShipSystemsInfo,fShipEntityID),
		MAKE_NMMI(tShipSystemsInfo,fTeam),
		MAKE_NMMI(tShipSystemsInfo,fGridX),
		MAKE_NMMI(tShipSystemsInfo,fGridY),

		MAKE_NMMI(tShipSystemsInfo,fInt32[0]),
		MAKE_NMMI(tShipSystemsInfo,fInt32[1]),
		MAKE_NMMI(tShipSystemsInfo,fInt32[2]),
		MAKE_NMMI(tShipSystemsInfo,fInt32[3]),
		MAKE_NMMI(tShipSystemsInfo,fInt32[4]),

		MAKE_NMMI(tShipSystemsInfo,fFloat[0]),
		MAKE_NMMI(tShipSystemsInfo,fFloat[1]),
		MAKE_NMMI(tShipSystemsInfo,fFloat[2]),
		MAKE_NMMI(tShipSystemsInfo,fFloat[3]),
		MAKE_NMMI(tShipSystemsInfo,fFloat[4]),

		{ tNetMsg::kSizeTString, QSI_FIELD_OFFSET(tShipSystemsInfo,fText) },
		{ tNetMsg::kSizeString, QSI_FIELD_OFFSET(tShipSystemsInfo,fTextPtr) },

		{	0, 0	}	// Terminator
	};
	return(map);
}

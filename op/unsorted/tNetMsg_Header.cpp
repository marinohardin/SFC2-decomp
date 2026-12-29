// Unit:      unsorted/tNetMsg_Header.cpp
// Functions: 0x00431ea9 to 0x00431ee0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/network/tNetMsg_Header.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"

// MATCH-ONLY: an inline reader, so the data is fetched before the header is built.
inline bool fn_00431ea9_is12(const unsigned char *aData)
{
	tNetMsg_Header header;
	header.mStreamFrom(aData);
	bool result = header.field_10 == 0x12;
	return result;
}

// HYPOTHESIS: whether the queued message's header has 0x12 at +0x10. The argument's class is
// not known; its getter is reached under the name 0x0058c2e1 has.
// FUNCTION: STARFLEETOP 0x00431ea9
bool __stdcall fn_00431ea9(void *aMessage)
{
	if (aMessage != 0)
	{
		return fn_00431ea9_is12((const unsigned char *)((nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse *)aMessage)->fn_0058c2e1());
	}
	return false;
}

// HYPOTHESIS: the map's entries (the table at 0x0083edd8) are the three fields in order.
// FUNCTION: STARFLEETOP 0x00431eda
const tNetMsg::tMapItem *tNetMsg_Header::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_Header, field_8),
		MAKE_NMMI(tNetMsg_Header, field_10),
		MAKE_NMMI(tNetMsg_Header, field_14),
		{	0, 0	}	// Terminator
	};
	return(map);
}

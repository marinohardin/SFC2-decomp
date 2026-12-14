//	Source/MetaClient/MetaClientNews/MetaClientNewsPanel.h: tMetaClientNewsPanel, the
//	metaclient's news panel. Its functions are in MetaClientNewsPanel.cpp and
//	unsorted/tMetaClientNewsPanel.cpp.

#if !defined( MetaClientNewsPanel_h )
#define MetaClientNewsPanel_h

#include "Common/BaseTypes.h"
#include "unsorted/nSwitch__tAddress.h"

// Name from the exe's RTTI (.?AVtMetaClientNewsPanel@@, derived from tMetaClientPanel, which
// derives from tRelay); 0xdc bytes by the class recovery. Its vtable 0x007b4d2c overrides slots
// 3 and 4 (0x005df134, 0x005df17a) and tMetaClientPanel's slots 14, 15, 18 and 19 (0x005df3bc,
// 0x005df479, 0x005df2d0, 0x005df35f); the constructor is 0x005df04e, the destructor 0x005df0bf.
// HYPOTHESIS: the base is not declared yet: the member at +0xac is tDataHandler's smart pointer,
// which the assertion in fn_005df230 names fMyAddress, while Switch/DataHandler.h calls it f_ac.
// Until that member carries its name, only the member this function reads is placed, and its
// type follows tSwitch::fn_00714020's destination.
class tMetaClientNewsPanel
{
public:
	void fn_005df230();

protected:
	int8u field_00[0xac];
	nSwitch::tAddress* fMyAddress;
};

typedef char tMetaClientNewsPanel_size_is_0xb0[sizeof(tMetaClientNewsPanel) == 0xb0 ? 1 : -1];

#endif

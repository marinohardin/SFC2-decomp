//	fn_0071eb90_connection.h: nSwitch::tInterSwitchConnection as tSwitchDirectory calls its slot 1.
//	Used by unsorted/fn_0071E990.cpp and Switch/SwitchDirectory.cpp.

#if !defined( fn_0071eb90_connection_h )
#define fn_0071eb90_connection_h

#include "Common/SmartPtr.h"

class tLanguageTag;

// MATCH-ONLY: the connection's slot 1 (vfunction2) with its first argument, the pointer to this object, under
// the name of the shared constructor (0x007227b0).
class fn_0071eb90_connection
{
public:
	virtual void vfunction0();
	virtual void vfunction2( tConstSmartPtr<tLanguageTag> param_1, int param_2 );
};

#endif

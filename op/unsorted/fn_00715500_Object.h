//	fn_00715500_Object.h: the object at +0x7c of nSwitch::tDataHandler.
// Evidence:  0x0071d090 forwards to its member 0x00715500 (original class unknown)

#ifndef fn_00715500_Object_h
#define fn_00715500_Object_h 1

#include "Common/BaseTypes.h"

// HYPOTHESIS: the object at +0x7c is a class not recovered; this reduced declaration carries
// only the member 0x00715500 that 0x0071d090 forwards to.
class fn_00715500_Object
{
public:
	void fn_00715500( int32u arg );
};

#endif	// fn_00715500_Object_h

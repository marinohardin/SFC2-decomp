//	fn_005e5bd7_class.h
//
//	HYPOTHESIS: the relay the map initialize procedure is built with (validate( fpMyRelay ));
//	its methods sit in the original's MetaViewPortHandler.cpp. unsorted/tMetaMapControl.cpp
//	declares what may be the same object locally as fn_005e5e24_class.
//	HYPOTHESIS: slot 8 returns a name by reference for the copy at 0x00715380.
//
#if !defined( fn_005e5bd7_class_h )
#define fn_005e5bd7_class_h

#include "Common/BaseTypes.h"
#include "unsorted/tAddressMgr.h"
namespace nSwitch { class tUniqueName; }
class fn_005e5bd7_class
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	// HYPOTHESIS: returns an address by value (the map initialize procedure's newAddress).
	virtual tSmartPtr<tObject_005d3679> vfunction7();
	virtual const nSwitch::tUniqueName& vfunction8();

	void fn_005e5bd7( int32 param_1 );
	void fn_005e5bfe( int32 param_1 );
	void fn_005e5ef4();
};

#endif

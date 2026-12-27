//	fn_00715500_Object.h: nSwitch::tUniqueName as the callers of its assignment name it.
// Evidence:  0x00715500 locks a tUniqueName's optex and copies its vector (nSwitch__tUniqueName.cpp)

#ifndef fn_00715500_Object_h
#define fn_00715500_Object_h 1

#include "Common/BaseTypes.h"

// HYPOTHESIS: the class is nSwitch::tUniqueName and the member its operator=: the argument is the
// address of the name to copy, the result the object's own address.
class fn_00715500_Object
{
public:
	int fn_00715500( int32u arg );
};

#endif	// fn_00715500_Object_h

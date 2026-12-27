//	unsorted/fn_00727680_owner.h
//
//	Used by unsorted/fn_00727370.cpp and Switch/ObjectDirectory.cpp.

#if !defined( fn_00727680_owner_h )
#define fn_00727680_owner_h

#include "unsorted/fn_00715500_Object.h"

// HYPOTHESIS: the owner is unknown; it begins with the tUniqueName that 0x00715500 assigns.
class fn_00727680_owner : public fn_00715500_Object
{
public:
	int fn_00727680(int a1);
};

#endif

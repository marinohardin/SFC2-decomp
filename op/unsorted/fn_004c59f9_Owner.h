//	fn_004c59f9_Owner.h: the object at 0x00c690d0, as the help frame and the quick tip use it.
// Evidence:  its member at +0x60 (original name and file unknown)

#ifndef fn_004c59f9_Owner_h
#define fn_004c59f9_Owner_h 1

#include "unsorted/tVisObject.h"

// HYPOTHESIS: the object at 0x00c690d0; its class is not known here. Its +0x60 holds the
// object whose rectangle (+0x34) the help frame is kept inside.
class fn_004c59f9_Owner
{
public:
    unsigned char field_00[ 0x60 ];
    tObjBase *field_60;
};

#endif	// fn_004c59f9_Owner_h

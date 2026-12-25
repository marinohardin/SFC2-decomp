//	fn_00714cb0_elem.h
//
//	The class behind the smart pointer of 0x00714cb0 and 0x00714cd0.
//
#if !defined( fn_00714cb0_elem_h )
#define fn_00714cb0_elem_h

#include "Common/SmartPtr.h"

// HYPOTHESIS: a smart pointer to a class that derives from tRefCount at +0xb4; the class is not recovered.
class fn_00714cb0_pad
{
public:
	virtual void fn_slot0();
	char f_04[0xb0];
};

class fn_00714cb0_elem : public fn_00714cb0_pad, public tRefCount
{
};

#endif

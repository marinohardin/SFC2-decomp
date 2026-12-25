//	fn_005d8703_ptr.h
//
//	The smart pointer nSwitch::tSwitch::fn_00714190 returns.
//
#if !defined( fn_005d8703_ptr_h )
#define fn_005d8703_ptr_h

#include "Common/SmartPtr.h"

// HYPOTHESIS: a tSmartPtr to a class with its tRefCount at offset 0; the class it points at is not
// recovered. Its assignment is the copy claimed for tRefCount (0x005d8f63).
// MATCH-ONLY: a class of its own, so that its destructor is called out of line (0x005d8703).
class fn_005d8703_ptr : public tSmartPtr< tRefCount >
{
public:
	fn_005d8703_ptr() {}
	~fn_005d8703_ptr();
};

#endif

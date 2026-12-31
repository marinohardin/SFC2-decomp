//	fn_00720b30_ptr.h: the smart pointer to the requests and the pipes.
//	Used by unsorted/fn_00720000.cpp and unsorted/fn_00722000.cpp, which defines its _Construct.

#if !defined( fn_00720b30_ptr_h )
#define fn_00720b30_ptr_h

#include "Common/SmartPtr.h"
#include "unsorted/tLanguageTag.h"

// MATCH-ONLY: the smart pointer to the requests and the pipes, whose class is not recovered, as the
// class above under a name of its own; its destructor is 0x005d8703.
class fn_00720b30_ptr : public tConstSmartPtr<tLanguageTag>
{
public:
	fn_00720b30_ptr() {}
	~fn_00720b30_ptr();
};

#endif

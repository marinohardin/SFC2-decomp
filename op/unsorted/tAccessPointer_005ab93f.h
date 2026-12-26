//	unsorted/tAccessPointer_005ab93f.h
//
//	The functions of this class are in unsorted/fn_005AB700.cpp.

#if !defined( tAccessPointer_005ab93f_h )
#define tAccessPointer_005ab93f_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: an out-of-line copy of the SDK's tAccessPointer destructor, by its body (the
// release at 0x005ab96a, then the tOptex at +0); the instantiation is not identified.
class tAccessPointer_005ab93f
{
public:
	tOptex	field_00;
	// HYPOTHESIS: +0x14 is nonzero while an access is held; +0x18 is the object whose tOptex at
	// +4 was entered for it.
	long	field_14;
	struct tTarget_005ab96a
	{
		long	field_00;
		tOptex	field_04;
		void Leave() { field_04.Leave(); }
	}* field_18;
	~tAccessPointer_005ab93f();
	void fn_005ab96a();
};

#endif

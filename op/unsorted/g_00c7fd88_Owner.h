//	g_00c7fd88_Owner.h: the owner of the one switch, defined in unsorted/fn_00713620.cpp.

#ifndef g_00c7fd88_Owner_h
#define g_00c7fd88_Owner_h 1

#include "Common/AutoPtr.h"
#include "Switch/Switch.h"

// The member's name is in an assertion's text.
// HYPOTHESIS: a static data member, for its exit destructor tests a guard byte (0x00c7fd90); the class
// that declares it is not known.
class g_00c7fd88_Owner
{
public:
	static std::auto_ptr<nSwitch::tSwitch> fSwitch;	// 0x00c7fd88
};

#endif	// g_00c7fd88_Owner_h

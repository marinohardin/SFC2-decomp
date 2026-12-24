//	tCommandDestination.h: tCommandDestination, where a command sends a fleet or a ship.
// Evidence:  class (RTTI name of its constructor 0x0052430e; original file unknown)

#ifndef tCommandDestination_h
#define tCommandDestination_h 1

#include "unsorted/tEntity.h"	// tObject_00412f08

// HYPOTHESIS: 0x20 bytes (from the RTTI name of its constructor at 0x0052430e); 0x004c3815
// builds one from a tObject_00412f08, 0 and 10.
class tCommandDestination
{
public:
	tCommandDestination(tObject_00412f08 dest, bool param_2, int param_3);
	tCommandDestination(const tCommandDestination& other);
	int fn_00524343();
	char m_pad00[0x20];
};

typedef char tCommandDestination_size_is_0x20[ sizeof( tCommandDestination ) == 0x20 ? 1 : -1 ];

#endif	// tCommandDestination_h

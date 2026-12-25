//	tCommandDestination.h: tCommandDestination, where a command sends a fleet or a ship.
// Evidence:  class (RTTI name of its constructor 0x0052430e; original file unknown)

#ifndef tCommandDestination_h
#define tCommandDestination_h 1

#include "unsorted/tEntity.h"	// tObject_00412f08
#include "unsorted/tShipCommand.h"

// HYPOTHESIS: 0x20 bytes (from the RTTI name of its constructor at 0x0052430e); 0x004c3815
// builds one from a tObject_00412f08, 0 and 10.
class tCommandDestination : public tShipCommand
{
public:
	tCommandDestination(tObject_00412f08 dest, bool param_2, int param_3);
	// The copy constructor (0x0052437a, called out of line by the clone) is the compiler's own, as
	// tCommandHelmDefendEntity's: the vtable is set after the members are copied.
	int fn_00524343();

	tPoint3 field_10;                       // +0x10, the first constructor argument
	bool field_1c;                          // +0x1c, the second constructor argument
};

typedef char tCommandDestination_size_is_0x20[ sizeof( tCommandDestination ) == 0x20 ? 1 : -1 ];

#endif	// tCommandDestination_h

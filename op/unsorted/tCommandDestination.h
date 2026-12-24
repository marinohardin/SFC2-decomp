//	tCommandDestination.h: tCommandDestination, where a command sends a fleet or a ship.
// Evidence:  class (RTTI name of its constructor 0x0052430e; original file unknown)

#ifndef tCommandDestination_h
#define tCommandDestination_h 1

#include "unsorted/tEntity.h"	// tObject_00412f08
#include "unsorted/tShipCommand.h"

// HYPOTHESIS: 0x20 bytes (from the RTTI name of its constructor at 0x0052430e); 0x004c3815
// builds one from a tObject_00412f08, 0 and 10.
// HYPOTHESIS: the destination and its flag, as a second base: the constructor stores them ahead
// of the vftable, which members of the class itself do not give.
// MATCH-ONLY: the point is moved one dword at a time.
struct fn_0052430e_base
{
	fn_0052430e_base( const tObject_00412f08& dest, bool param_2 )
		: field_10( ((const int*)&dest)[0] ), field_14( ((const int*)&dest)[1] ),
		  field_18( ((const int*)&dest)[2] ), field_1c( param_2 ) {}

	int field_10;
	int field_14;
	int field_18;
	bool field_1c;
};

class tCommandDestination : public tShipCommand, public fn_0052430e_base
{
public:
	tCommandDestination(tObject_00412f08 dest, bool param_2, int param_3);
	tCommandDestination(const tCommandDestination& other);
	int fn_00524343();
};

typedef char tCommandDestination_size_is_0x20[ sizeof( tCommandDestination ) == 0x20 ? 1 : -1 ];

#endif	// tCommandDestination_h

// Unit:      unsorted/fn_005A08CB.cpp
// Functions: 0x005a08cb to 0x005a0dc9, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/c_0054626d.h"
#include "unsorted/c_0054628e.h"
#include "unsorted/c_005cf073_Object.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/nStoredProcedureArguments__tRequestRemoveBase.h"
#include "unsorted/tCompressedPosition.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tShip.h"

c_005cf073_Object* fn_005b6e73();
long __stdcall fn_005b6edd( long classType );

// HYPOTHESIS: the class is not identified; 0x005a08cb keeps its this for 0x005a08f2. The element
// is taken to be tShip from its 0x434-byte stride. The switch at +0x1c and the position at +0x68
// are where nAsyncScoreProcedures::tPostMissionTeamUpdate has them, so it is probably that class.
class fn_005a08cb_owner
{
public:
	void fn_005a08cb( const std::vector< tShip >& ships );
	void fn_005a08f2( const tShip& ship );

	int8u field_00[0x1c];
	nSwitch::tSwitch* field_1c;
	int8u field_20[0x48];
	tCompressedPosition field_68;
};

// FUNCTION: STARFLEETOP 0x005a08cb
void fn_005a08cb_owner::fn_005a08cb( const std::vector< tShip >& ships )
{
	for( std::vector< tShip >::const_iterator it = ships.begin(); it != ships.end(); ++it )
		fn_005a08f2( *it );
}

// Sends the request to remove a base when the ship is one.
// MATCH-ONLY: the original calls 0x005b6edd as a member of the object 0x005b6e73 returns (it sets
// ecx), but it is claimed as a free __stdcall function; the union calls it under that name. The
// casts call 0x0054628e and 0x00546264 on the classes they are claimed on.
// FUNCTION: STARFLEETOP 0x005a08f2
void fn_005a08cb_owner::fn_005a08f2( const tShip& ship )
{
	union
	{
		long (__stdcall* function)( long );
		long (c_005cf073_Object::*member)( long );
	} classFlag;
	classFlag.function = fn_005b6edd;
	int32u owner = ( (c_0054628e*)&ship )->fn_0054628e();
	if( (int8u)( (c_00546027*)&ship )->fn_00546264() )
	{
		int32u flag = ( fn_005b6e73()->*classFlag.member )( ship.fn_00546292() );
		nStoredProcedureArguments::tRequestRemoveBase request( field_68, flag, owner );
		field_1c->fn_00714020( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d30c2().Get(), 5, &request );
	}
}

// HYPOTHESIS: no caller is known, so the class is not identified; it keeps a flag byte at +0x7d.
class fn_005a0994_owner
{
public:
	void fn_005a0994( c_0054626d* object );

	char field_00[0x7d];
	bool field_7d;
};

// FUNCTION: STARFLEETOP 0x005a0994
void fn_005a0994_owner::fn_005a0994( c_0054626d* object )
{
	if( object->fn_0054626d() )
		field_7d = true;
}

// Unit:      unsorted/tWONInterSwitchConnection.cpp
// Functions: 0x005d7616 to 0x005d77b6, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Thread.h"

#include "Meta/WON/WONInterSwitchConnection.h"

// Name from the exe's RTTI, vftable 0x007b9d24; the constructor below allocates 0x70 bytes.
// HYPOTHESIS: the base, whose first dword is then the vftable pointer: the counted pointer's
// assignment (0x005d91cc) takes the socket. The type of the constructor's parameter is a guess.
namespace WONAPI { class QueueSocket : public fn_0046de63_object
	{
	public:
		QueueSocket( long param_1 );	// 0x006cf830

	private:
		char field_10[ 0x70 - 0x10 ];
	};
}

// MATCH-ONLY: these two leave no code. Their calls below take shares of VC6's inline budget, so that
// the tInterlockedType<bool> constructor stays a call for field_170 and field_1c4 and is expanded
// for the other three scalars, as in the original; what used that budget there is not recovered.
inline fn_0046de63_object* fn_005d7616_budget( fn_0046de63_object* object )
{
	return object ? ( ::InterlockedIncrement( &object->m04 ), object ) : 0;
}

inline bool fn_005d7616_budgetSmall( bool value )
{
	return value;
}

// FUNCTION: STARFLEETOP 0x005d7616
tWONInterSwitchConnection::tWONInterSwitchConnection( const fn_005d7616_param& param_1 ) :
	field_d0( false ),
	field_f4( param_1 ),
	field_12c( 0 ),
	field_190( fn_005d7616_budgetSmall( false ) ),
	field_21ec( 0 ),
	field_21f0( 0 )
{
	fn_005d7616_budget( 0 );
	fn_005d7616_budget( 0 );
	fn_005d7616_budget( 0 );
	fn_005d7616_budget( 0 );
	fn_005d7616_budget( 0 );
	fn_005d7616_budget( 0 );
	field_11c = new WONAPI::QueueSocket( 0 );
	fn_005d7a18();
}

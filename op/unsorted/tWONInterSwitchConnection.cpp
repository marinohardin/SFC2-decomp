// Unit:      unsorted/tWONInterSwitchConnection.cpp
// Functions: 0x005d7616 to 0x005d77b6, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Thread.h"

#include "Meta/WON/WONInterSwitchConnection.h"

#include "unsorted/WONAPI__QueueSocket.h"
// The class is in the header above.
// The SDK's template bodies, which the headers leave to the units that instantiate them.
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() : fObject( NULL )
{
}
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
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

// FUNCTION: STARFLEETOP 0x005d77b6
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member; the destructor is claimed in
// Meta/WON/WONInterSwitchConnection.cpp.
tWONInterSwitchConnection* tWONInterSwitchConnection::scalar_deleting_destructor( unsigned char flags )
{
	this->tWONInterSwitchConnection::~tWONInterSwitchConnection();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

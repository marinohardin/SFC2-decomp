// Unit:      unsorted/nSwitch__tAsyncProcedure.cpp
// Functions: 0x007186f0 to 0x007187a0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define ASYNC_PROCEDURE_MEMBERS	// MATCH-ONLY: the members of tAsyncProcedure instead of padding

#include <new>
#include "Common/Thread/ThreadState.h"
#include "Switch/AsyncProcedure.h"
#include "Switch/Switch.h"

class fn_007134c0_Object;
fn_007134c0_Object* fn_007134c0();

// The SDK defines this constructor inline; SmartPtr.h only declares it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

namespace nSwitch
{

// MATCH-ONLY: the cast undoes the placeholder type 0x007134c0 is declared with; what it returns is
// the switch's tThreadState (unsorted/fn_00713000.cpp).
// FUNCTION: STARFLEETOP 0x007186f0
tAsyncProcedure::tAsyncProcedure() :
	field_08( ( (tThreadState*)fn_007134c0() )->DefaultThreadObjectUse() ),
	field_1c( tSwitch::fn_00713b20() ),
	field_20( 0 ),
	field_34( true ),
	field_38( 0 ),
	field_3c( NULL ),
	field_40( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00718780
void* tAsyncProcedure::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tAsyncProcedure::~tAsyncProcedure();
	if (flags & 1)
		::operator delete(this);
	return this;
}

}

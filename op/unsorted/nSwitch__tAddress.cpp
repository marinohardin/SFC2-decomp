// Unit:      unsorted/nSwitch__tAddress.cpp
// Functions: 0x00716bc0 to 0x00716f00, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define SWITCH_ADDRESS_MEMBERS	// MATCH-ONLY: the members of tAddress instead of padding
#define SWITCH_ADDRESS_OPTEX fn_004296c8_optex	// MATCH-ONLY: ~tAddress expands ~tOptex
#define SWITCH_ADDRESS_COPY	// MATCH-ONLY: declares 0x00717170, which the copy constructor calls
#define OPTEX_FILE "..\\Common\\Thread\\Optex.cpp"	// MATCH-ONLY: the inlined check names the original's file

#include <new>
#include "unsorted/fn_00429a18_guard.h"
#include "Common/Callback.h"
#include "Common/Exceptions/Validate.h"
#include "Common/OSVersion.h"
#include "Common/Thread/Optex.inl"
#include "unsorted/nSwitch__tAddress.h"

class fn_007134c0_Object;	// the type 0x007134c0 is claimed with
fn_007134c0_Object* dc_GetSwitchThreadState();

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00716bc0
void* tAddress::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tAddress::~tAddress();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// MATCH-ONLY: the cast undoes the placeholder type 0x007134c0 is declared with; what it returns is
// the switch's tThreadState (unsorted/fn_00713000.cpp).
// FUNCTION: STARFLEETOP 0x00716be0
tAddress::tAddress( long param_1, int32u param_2, bool param_3 ) :
	field_14( ( (tThreadState*)dc_GetSwitchThreadState() )->DefaultThreadObjectUse() ),
	field_28( param_1 ),
	field_2c( param_2 ),
	fTempAddress( param_3 ),
	field_34( NULL )
{
}

// FUNCTION: STARFLEETOP 0x00716d70
tAddress::tAddress( const tAddress& copy ) :
	field_14( ( (tThreadState*)dc_GetSwitchThreadState() )->DefaultThreadObjectUse() ),
	fTempAddress( false ),
	field_34( NULL )
{
	fn_00717170( copy );
}

// HYPOTHESIS: every byte agrees; the one difference is the name of the callee 0x00702d80, claimed as
// ~tRefCount (unsorted/tRefCount.cpp), which the library matches name as another class's destructor.
// FUNCTION: STARFLEETOP 0x00716f00
tAddress::~tAddress()
{
	delete field_34;
}

}

// Unit:      unsorted/fn_00716950.cpp
// Functions: 0x00716950 to 0x00716a30, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define SWITCH_ADDRESS_MEMBERS	// MATCH-ONLY: the members of tAddress instead of padding
#define OPTEX_FILE "..\\Common\\Thread\\Optex.cpp"	// MATCH-ONLY: the inlined check names the original's file

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: a global of an unnamed class at 0x00c7fd99; its name is not known.
// FUNCTION: STARFLEETOP 0x007169a0
fn_0074d41f_Object g_00c7fd99;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x007169c0 is not defined in a unit yet.
void fn_007169c0();

// FUNCTION: STARFLEETOP 0x007169b0
void fn_007169b0()
{
	atexit(fn_007169c0);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fd98; its name is not known.
// FUNCTION: STARFLEETOP 0x00716a00
// FUNCTION: STARFLEETOP 0x007169f0
// FUNCTION: STARFLEETOP 0x007169e0
fn_0074d8ad_Object g_00c7fd98;

#include "Common/Callback.h"
#include "Common/Exceptions/Validate.h"
#include "Common/OSVersion.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/Optex.inl"
#include "unsorted/nSwitch__tAddress.h"

#include "unsorted/nSwitch__tAddress__tStatusChangeInfo.h"

// The SDK's inline default constructors, which SmartPtr.h only declares.
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

// FUNCTION: STARFLEETOP 0x00716a10
nSwitch::tAddress::tStatusChangeInfo::tStatusChangeInfo() :
	field_4( 1 ),
	field_8( 0 )
{
}

class fn_007134c0_Object;
fn_007134c0_Object* dc_GetSwitchThreadState();

namespace nSwitch
{

// MATCH-ONLY: the cast undoes the placeholder type 0x007134c0 is declared with; what it returns is
// the switch's tThreadState (unsorted/fn_00713000.cpp).
// FUNCTION: STARFLEETOP 0x00716a30
tAddress::tAddress() :
	field_14( ( (tThreadState*)dc_GetSwitchThreadState() )->DefaultThreadObjectUse() ),
	field_28( -2 ),
	field_2c( -1 ),
	fTempAddress( false ),
	field_34( NULL )
{
}

}

// The compiler's thunk for the deleting destructor through the tRefCount base.
// FUNCTION: STARFLEETOP 0x00718680 ??_EtAddress@nSwitch@@WM@AEPAXI@Z

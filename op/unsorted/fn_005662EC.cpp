// Unit:      unsorted/fn_005662EC.cpp
// Functions: 0x005662ec to 0x0056691f, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0056682f_owner
{
public:
	int fn_0056682f(int a1);
	int fn_00566837();
};

// FUNCTION: STARFLEETOP 0x0056682f
int fn_0056682f_owner::fn_0056682f(int a1)
{
	return fn_00566837();
}

// The smart pointer's constructor from a pointer, kept out of line.
// MATCH-ONLY: the template is defined here because SmartPtr.h only declares it.
// FUNCTION: STARFLEETOP 0x0056691f
template <class tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

// MATCH-ONLY: never called; makes VC6 emit the constructor above.
#pragma inline_depth( 0 )
void fn_0056691f_use( nSwitch::tAddress* address )
{
	tSmartPtr<nSwitch::tAddress> pointer( address );
}
#pragma inline_depth()

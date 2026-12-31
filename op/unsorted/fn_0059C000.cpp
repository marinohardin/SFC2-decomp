// Unit:      unsorted/fn_0059C000.cpp
// Functions: 0x0059c139 to 0x0059c427, 25 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/Thread/Optex.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

#include "unsorted/fn_0059c139_owner.h"
// The class is in the header above; empty lines keep the line numbers.
#include "unsorted/fn_004bd431_Object.h"












































































// FUNCTION: STARFLEETOP 0x0059c139
long& fn_0059c139_owner::fn_0059c139()
{
	tOptex::tGuard guard( &fAccess );

	return fValue28;
}

// FUNCTION: STARFLEETOP 0x0059c156
long& fn_0059c139_owner::fn_0059c156()
{
	tOptex::tGuard guard( &fAccess );

	return fValue38;
}

// FUNCTION: STARFLEETOP 0x0059c173
long& fn_0059c139_owner::fn_0059c173()
{
	tOptex::tGuard guard( &fAccess );

	return fValue48;
}

// FUNCTION: STARFLEETOP 0x0059c190
long& fn_0059c139_owner::fn_0059c190()
{
	tOptex::tGuard guard( &fAccess );

	return fValue58;
}

// FUNCTION: STARFLEETOP 0x0059c1ad
long& fn_0059c139_owner::fn_0059c1ad()
{
	tOptex::tGuard guard( &fAccess );

	return fValue68;
}

// FUNCTION: STARFLEETOP 0x0059c1ca
long& fn_0059c139_owner::fn_0059c1ca()
{
	tOptex::tGuard guard( &fAccess );

	return fValue78;
}

// FUNCTION: STARFLEETOP 0x0059c1e7
long& fn_0059c139_owner::fn_0059c1e7()
{
	tOptex::tGuard guard( &fAccess );

	return fValue88;
}

// FUNCTION: STARFLEETOP 0x0059c207
long& fn_0059c139_owner::fn_0059c207()
{
	tOptex::tGuard guard( &fAccess );

	return fValue98;
}

// FUNCTION: STARFLEETOP 0x0059c227
long& fn_0059c139_owner::fn_0059c227()
{
	tOptex::tGuard guard( &fAccess );

	return fValuea8;
}

// FUNCTION: STARFLEETOP 0x0059c247
long& fn_0059c139_owner::fn_0059c247()
{
	tOptex::tGuard guard( &fAccess );

	return fValuec8;
}

// FUNCTION: STARFLEETOP 0x0059c267
long& fn_0059c139_owner::fn_0059c267()
{
	tOptex::tGuard guard( &fAccess );

	return fValued8;
}

// FUNCTION: STARFLEETOP 0x0059c287
long& fn_0059c139_owner::fn_0059c287()
{
	tOptex::tGuard guard( &fAccess );

	return fValuee8;
}

// FUNCTION: STARFLEETOP 0x0059c2a7
long& fn_0059c139_owner::fn_0059c2a7()
{
	tOptex::tGuard guard( &fAccess );

	return fValuef8;
}

// FUNCTION: STARFLEETOP 0x0059c2c7
long& fn_0059c139_owner::fn_0059c2c7()
{
	tOptex::tGuard guard( &fAccess );

	return fValue108;
}

// FUNCTION: STARFLEETOP 0x0059c2e7
long& fn_0059c139_owner::fn_0059c2e7()
{
	tOptex::tGuard guard( &fAccess );

	return fValue118;
}

// FUNCTION: STARFLEETOP 0x0059c307
long& fn_0059c139_owner::fn_0059c307()
{
	tOptex::tGuard guard( &fAccess );

	return fValue128;
}

// FUNCTION: STARFLEETOP 0x0059c327
long& fn_0059c139_owner::fn_0059c327()
{
	tOptex::tGuard guard( &fAccess );

	return fValue138;
}

// FUNCTION: STARFLEETOP 0x0059c347
long& fn_0059c139_owner::fn_0059c347()
{
	tOptex::tGuard guard( &fAccess );

	return fValueb8;
}

// FUNCTION: STARFLEETOP 0x0059c367
long fn_0059c139_owner::fn_0059c367()
{
	tOptex::tGuard guard( &fAccess );

	return fValue148;
}

// FUNCTION: STARFLEETOP 0x0059c387
long fn_0059c139_owner::fn_0059c387()
{
	tOptex::tGuard guard( &fAccess );

	return fValue14c;
}

// FUNCTION: STARFLEETOP 0x0059c3a7
long fn_0059c139_owner::fn_0059c3a7()
{
	tOptex::tGuard guard( &fAccess );

	return fValue150;
}

// FUNCTION: STARFLEETOP 0x0059c3c7
long& fn_0059c139_owner::fn_0059c3c7()
{
	tOptex::tGuard guard( &fAccess );

	return fValue154;
}

// FUNCTION: STARFLEETOP 0x0059c3e7
long& fn_0059c139_owner::fn_0059c3e7()
{
	tOptex::tGuard guard( &fAccess );

	return fValue164;
}

// FUNCTION: STARFLEETOP 0x0059c407
long fn_0059c139_owner::fn_0059c407()
{
	tOptex::tGuard guard( &fAccess );

	return fValue174;
}

// FUNCTION: STARFLEETOP 0x0059c427
long fn_0059c139_owner::fn_0059c427()
{
	tOptex::tGuard guard( &fAccess );

	return fValue178;
}

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0059c45c _$E8
fn_004bd431_Object g_0059c45c_object;

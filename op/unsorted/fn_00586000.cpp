// Unit:      unsorted/fn_00586000.cpp
// Functions: 0x00586017 to 0x0058615c, 12 in op/UNITS.tsv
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

#include "unsorted/fn_00586017_owner.h"

































// FUNCTION: STARFLEETOP 0x00586017
long fn_00586017_owner::fn_00586017()
{
	fAccess.Enter();
	long value = fValue114;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x00586032
long fn_00586017_owner::fn_00586032()
{
	fAccess.Enter();
	long value = fValue118;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x0058604d
long fn_00586017_owner::fn_0058604d()
{
	fAccess.Enter();
	long value = fValue11c;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x00586068
long fn_00586017_owner::fn_00586068()
{
	fAccess.Enter();
	long value = fValue120;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x00586083
long fn_00586017_owner::fn_00586083()
{
	fAccess.Enter();
	long value = fValue134;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x0058609e
float fn_00586017_owner::fn_0058609e()
{
	fAccess.Enter();
	float value = fValue138;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005860c0
float fn_00586017_owner::fn_005860c0()
{
	fAccess.Enter();
	float value = fValue13c;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005860e2
float fn_00586017_owner::fn_005860e2()
{
	fAccess.Enter();
	float value = fValue140;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x00586104
float fn_00586017_owner::fn_00586104()
{
	fAccess.Enter();
	float value = fValue144;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x00586126
long* fn_00586017_owner::fn_00586126()
{
	tOptex::tGuard guard( &fAccess );

	return &fValue194;
}

// FUNCTION: STARFLEETOP 0x00586141
long fn_00586017_owner::fn_00586141()
{
	fAccess.Enter();
	long value = fValue170;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x0058615c
long fn_00586017_owner::fn_0058615c()
{
	fAccess.Enter();
	long value = fValue174;
	fAccess.Leave();
	return value;
}

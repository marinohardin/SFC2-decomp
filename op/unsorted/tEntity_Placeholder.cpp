#include "unsorted/tEntity_Placeholder.h"
#include "unsorted/tEntityShip.h"

// FUNCTION: STARFLEETOP 0x004144f7
// FUNCTION: STARFLEETOP 0x00414513
// MATCH-ONLY: the original body is empty (11 bytes: vtable store and the base destructor call); both addresses score 100% exact.
tEntity_Placeholder::~tEntity_Placeholder()
{
}

// The symbol table gives 0x00410447 no class, and the call site loads no this pointer.
void fn_00410447();
extern double g_00c7c150;

// FUNCTION: STARFLEETOP 0x0041451e
void tEntity_Placeholder::vfunction3()
{
	fn_00410447();
	double now = g_00c7c150;
	if (now - field_0x1c4 > 4.0)
		vfunction5();
}

// FUNCTION: STARFLEETOP 0x00414546
// HYPOTHESIS: the symbol table puts the callee on tEntityShip; the cast follows it.
void tEntity::vfunction4(tObject_00413ac3_arg *aObject)
{
	((tEntityShip *)this)->fn_004103e2(aObject);
}

// FUNCTION: STARFLEETOP 0x00414552
void tEntity_Placeholder::vfunction5()
{
	fIsAlive = 0;
}

// FUNCTION: STARFLEETOP 0x00414557
int tEntity_Placeholder::vfunction18()
{
	return 0x1e;
}

//	tNotifierAgent.cpp
//
//	Original file unknown.
//
#include "unsorted/tNotifierAgent.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/tObject_005d27f1.h"

// MATCH-ONLY: the original's smart pointer default constructors are inline (SmartPtr.h only
// declares them).
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005cb975
void fn_005cb975()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the cast: tObject_005d27f1 is laid out as fn_005d2a41_Object.
// FUNCTION: STARFLEETOP 0x005cb981
tNotifierAgent::tNotifierAgent()
{
	field_04 = ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d3335().Get();
	field_08 = nSwitch::tSwitch::fn_00713b20();
}

// FUNCTION: STARFLEETOP 0x005cb9ed
// FUNCTION: STARFLEETOP 0x005cba09
tNotifierAgent::~tNotifierAgent()
{
}

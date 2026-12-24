// Original file unknown. The class is known from RTTI.

#include "unsorted/tRelay.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseSingle.h"

// MATCH-ONLY: the original expands the scoped lock inline.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

#include "unsorted/tDataBaseHandler.h"





















// FUNCTION: STARFLEETOP 0x00574544
tDataBaseHandler::tDataBaseHandler()
{
	field_d0 = new nAsyncDatabaseProcedure::tAsyncDatabaseSingle;
}

// FUNCTION: STARFLEETOP 0x00574598
// FUNCTION: STARFLEETOP 0x005745b4
tDataBaseHandler::~tDataBaseHandler()
{
	if( field_d0 )
	{
		delete field_d0;
		field_d0 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00574f77
bool tDataBaseHandler::fn_00574f77()
{
	tOptex::tGuard guard( &field_b8 );
	fn_005d3c14();
	return false;
}

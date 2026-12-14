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

// Name from the exe's RTTI; base tRelay from the RTTI hierarchy, the slots from its vtable at
// 0x007b2e58.
class tDataBaseHandler : public tRelay
{
public:
	tDataBaseHandler();						// STARFLEETOP 0x00574544
	virtual ~tDataBaseHandler();			// STARFLEETOP 0x005745b4
	// Slot 4 (0x00574602).
	virtual void	fn_slot4( void );

	// HYPOTHESIS: slot 3 of the vtable (0x00574f77), the derived relays' fn_slot3; kept as a
	// plain member under its old symbol.
	bool fn_00574f77();

protected:
	// HYPOTHESIS: the member's type is the class the constructor allocates.
	nAsyncDatabaseProcedure::tAsyncDatabaseSingle*	field_d0;
};
typedef char tDataBaseHandler_size_is_0xd4[sizeof(tDataBaseHandler) == 0xd4 ? 1 : -1];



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

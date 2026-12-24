// Unit:      unsorted/fn_005CEC58.cpp
// Functions: 0x005cec58 to 0x005cefe0, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005cef5a
void fn_005cef5a()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005cef66
void fn_005cef66()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005cef72
void fn_005cef72()
{
	atexit(fn_004bd431);
}

#include "Switch/Switch.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tRelayMessageRequest.h"

// HYPOTHESIS: the owner is unknown; only its two functions below are known.
class fn_005cefe0_owner
{
public:
	fn_005cefe0_owner& fn_005cef7e( const std::string& text, const nDatabase::tID& id, int32 value, int32 flags );
	void fn_005cefe0( const tMetaMessage& message );
};

// FUNCTION: STARFLEETOP 0x005cef7e
fn_005cefe0_owner& fn_005cefe0_owner::fn_005cef7e( const std::string& text, const nDatabase::tID& id, int32 value, int32 flags )
{
	tMetaMessage message( text, id, value, flags ? flags : 0xff0000 );
	message.fn_005cf49a();
	fn_005cefe0( message );
	return *this;
}

// HYPOTHESIS: the cast: tObject_005d27f1 is laid out as fn_005d2a41_Object.
// FUNCTION: STARFLEETOP 0x005cefe0
void fn_005cefe0_owner::fn_005cefe0( const tMetaMessage& message )
{
	nStoredProcedureArguments::tRelayMessageRequest request( message );
	nSwitch::tSwitch::fn_00713b20()->fn_00714020(
		( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d3406().Get(), 2, &request );
}

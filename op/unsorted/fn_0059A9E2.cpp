// Unit:      unsorted/fn_0059A9E2.cpp
// Functions: 0x0059a9e2 to 0x0059afaf, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0059af50_owner.h"
#include "unsorted/tCharacterRelayS.h"
#include "unsorted/nAsyncCharacterProcedures__tGetClientCharacter.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharactersForUpdate.h"
#include "unsorted/nAsyncCharacterProcedures__tKillCharacters.h"
#include "unsorted/nAsyncCharacterProcedures__tUpdateCharacters.h"

// Name from the exe's RTTI. HYPOTHESIS: the constructor's parameters, as in tConnectPlayer.
namespace nAsyncCharacterProcedures { class tCreateCharacter : public nSwitch::tAsyncProcedure
	{
	public:
		tCreateCharacter( void* relay, void* ctlr );	// 0x00593477
		virtual ~tCreateCharacter();	// 0x005936c9

	protected:
		// HYPOTHESIS: the rest of the 0x3e0 bytes 0x0059ab26 allocates.
		int8u field_44[0x3e0 - 0x44];
	};
}

// Name from the exe's RTTI. HYPOTHESIS: the constructor's parameters, as in tConnectPlayer.
namespace nAsyncCharacterProcedures { class tCreateAICharacter : public nSwitch::tAsyncProcedure
	{
	public:
		tCreateAICharacter( void* relay, void* ctlr );	// 0x005920a1
		virtual ~tCreateAICharacter();	// 0x005922b3

	protected:
		// HYPOTHESIS: the rest of the 0xa8 bytes 0x0059ab93 allocates.
		int8u field_44[0xa8 - 0x44];
	};
}

// FUNCTION: STARFLEETOP 0x0059a9e2
void fn_0059af50_owner::fn_0059a9e2( nAsyncCharacterProcedures::tInitialize** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tInitialize( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x0059aa4c
void fn_0059af50_owner::fn_0059aa4c( nAsyncCharacterProcedures::tTurnBreak** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tTurnBreak( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x0059aab9
void fn_0059af50_owner::fn_0059aab9( nAsyncCharacterProcedures::tConnectPlayer** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tConnectPlayer( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x0059ab26
void fn_0059af50_owner::fn_0059ab26( nAsyncCharacterProcedures::tCreateCharacter** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tCreateCharacter( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x0059ab93
void fn_0059af50_owner::fn_0059ab93( nAsyncCharacterProcedures::tCreateAICharacter** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tCreateAICharacter( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x0059ac00
void fn_0059af50_owner::fn_0059ac00( nAsyncCharacterProcedures::tLogOnCharacter** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tLogOnCharacter( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x0059ac6d
void fn_0059af50_owner::fn_0059ac6d( nAsyncCharacterProcedures::tLogOffCharacter** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tLogOffCharacter( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x0059acd7
void fn_0059af50_owner::fn_0059acd7( nAsyncCharacterProcedures::tGetCharacters** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tGetCharacters( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x0059ad41
void tCharacterRelayS::fn_0059ad41( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );
	*result = new nAsyncCharacterProcedures::tGetClientCharacter( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x0059adae
void tCharacterRelayS::fn_0059adae( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );
	*result = new nAsyncCharacterProcedures::tGetCharactersForUpdate( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x0059ae18
void tCharacterRelayS::fn_0059ae18( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );
	*result = new nAsyncCharacterProcedures::tUpdateCharacters( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x0059ae82
void tCharacterRelayS::fn_0059ae82( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );
	*result = new nAsyncCharacterProcedures::tKillCharacters( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x0059aeec
void fn_0059af50_owner::fn_0059aeec( nAsyncCharacterProcedures::tGetLoggedOnAICharactersAnyForUpdate** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tGetLoggedOnAICharactersAnyForUpdate( this );
}

// FUNCTION: STARFLEETOP 0x0059af50
void fn_0059af50_owner::fn_0059af50( nAsyncCharacterProcedures::tAwardMedal** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tAwardMedal();
}

// FUNCTION: STARFLEETOP 0x0059afaf
void fn_0059af50_owner::fn_0059afaf( nAsyncCharacterProcedures::tMoveToNearestBase** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tMoveToNearestBase();
}

//	fn_0059af50_owner_class.h
//
//	The owner of 0x0059a9e2 to 0x0059b248, without the inline lock bodies of fn_0059af50_owner.h:
//	tCharacterRelayS.cpp needs the class and calls tOptex::Leave out of line.
//
#if !defined( fn_0059af50_owner_class_h )
#define fn_0059af50_owner_class_h

#include "Common/Thread/Optex.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/nAsyncCharacterProcedures__tInitialize.h"
#include "unsorted/nAsyncCharacterProcedures__tTurnBreak.h"
#include "unsorted/nAsyncCharacterProcedures__tConnectPlayer.h"
#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"
#include "unsorted/nAsyncCharacterProcedures__tLogOffCharacter.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacters.h"
#include "unsorted/nAsyncCharacterProcedures__tAwardMedal.h"
#include "unsorted/nAsyncCharacterProcedures__tMoveToNearestBase.h"
#include "unsorted/nAsyncCharacterProcedures__tGetFleetData.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterPosition.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterShipIDs.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterPrestige.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterOpenBidShipIDs.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterRank.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterMedals.h"
#include "unsorted/nAsyncCharacterProcedures__tGetLoggedOnAICharactersAnyForUpdate.h"

// Defined in unsorted/fn_0059A9E2.cpp, the one unit that creates them.
namespace nAsyncCharacterProcedures { class tCreateCharacter; }
namespace nAsyncCharacterProcedures { class tCreateAICharacter; }

// HYPOTHESIS: one class with a tOptex at +0xb8 whose methods create an async procedure under
// that lock; its name is not recovered. tCharacterRelayS::fn_slot4 (0x0059a668) binds the ten
// from 0x0059aeec on to its own this, so it is that relay under a placeholder name.
class fn_0059af50_owner
{
public:
	void fn_0059a9e2( nAsyncCharacterProcedures::tInitialize** out );
	void fn_0059aa4c( nAsyncCharacterProcedures::tTurnBreak** out );
	void fn_0059aab9( nAsyncCharacterProcedures::tConnectPlayer** out );
	void fn_0059ab26( nAsyncCharacterProcedures::tCreateCharacter** out );
	void fn_0059ab93( nAsyncCharacterProcedures::tCreateAICharacter** out );
	void fn_0059ac00( nAsyncCharacterProcedures::tLogOnCharacter** out );
	void fn_0059ac6d( nAsyncCharacterProcedures::tLogOffCharacter** out );
	void fn_0059acd7( nAsyncCharacterProcedures::tGetCharacters** out );
	void fn_0059aeec( nAsyncCharacterProcedures::tGetLoggedOnAICharactersAnyForUpdate** out );
	void fn_0059af50(nAsyncCharacterProcedures::tAwardMedal** out );
	void fn_0059afaf( nAsyncCharacterProcedures::tMoveToNearestBase** out );
	void fn_0059b00e( nAsyncCharacterProcedures::tGetFleetData** out );
	void fn_0059b06d( nAsyncCharacterProcedures::tGetCharacterPosition** out );
	void fn_0059b0cc( nAsyncCharacterProcedures::tGetCharacterShipIDs** out );
	void fn_0059b12b( nAsyncCharacterProcedures::tGetCharacterPrestige** out );
	void fn_0059b18a( nAsyncCharacterProcedures::tGetCharacterOpenBidShipIDs** out );
	void fn_0059b1e9( nAsyncCharacterProcedures::tGetCharacterRank** out );
	void fn_0059b248( nAsyncCharacterProcedures::tGetCharacterMedals** out );
	unsigned char fn_0059af50_pad0[ 0xb8 ];
	tOptex fAccess;
	unsigned char fn_0059af50_padcc[ 0x4 ];
	// HYPOTHESIS: the type; the constructor of tConnectPlayer checks it as "ctlr".
	void* field_d0;
};

#endif

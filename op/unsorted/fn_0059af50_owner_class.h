//	fn_0059af50_owner_class.h
//
//	The owner of 0x0059aeec to 0x0059b248, without the inline lock bodies of fn_0059af50_owner.h:
//	tCharacterRelayS.cpp needs the class and calls tOptex::Leave out of line.
//
#if !defined( fn_0059af50_owner_class_h )
#define fn_0059af50_owner_class_h

#include "Common/Thread/Optex.h"
#include "Switch/AsyncProcedure.h"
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

// HYPOTHESIS: one class with a tOptex at +0xb8 whose methods create an async procedure under
// that lock; its name is not recovered. tCharacterRelayS::fn_slot4 (0x0059a668) binds all ten to
// its own this, so it is that relay under a placeholder name.
class fn_0059af50_owner
{
public:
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
};

#endif

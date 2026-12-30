// Unit:      unsorted/fn_00563335.cpp
// Functions: 0x00563335 to 0x00563335, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncDatabaseProcedure__tGetNearbyLoggedOnCharacters.h"
#include "Common/Database/DatabaseID.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/AccessPointer.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005551c9_object.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest__tGetNearbyLoggedOnCharactersRequestResponse.h"
#include "unsorted/tServCharacter.h"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// Defined in unsorted/fn_00540000.cpp (0x005406d7).
template<> void std::vector<tServCharacter>::push_back( const tServCharacter& _X );

// Defined in unsorted/fn_005E8000.cpp (0x005e8ef0).
void __fastcall fn_005e8ef0( void* self, int unused, long value );

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads every character, takes the identifier from those
// that do not count as logged on, and answers with the ones within the request's range of its
// character's hex, up to the request's maximum (-1 for no limit). Two corners of the square are
// left out; which two depends on the column being even or odd. The response also gets the number
// of characters whose 0x005434a3 differs from the request's.
// MATCH-ONLY: the linker folded several getters this calls with others of the same code; the
// casts reach them under the names the symbol table has: the request's character (+0x18,
// 0x0055e877) and its vfunction9 (+0x14, 0x00716950), the response's characters (+0x10,
// 0x0058c2e1) and the access pointer's operator* (0x00604259). The setter 0x005e8ef0 is claimed
// as a free function; the union calls it with the object in ecx and nothing in edx.
// HYPOTHESIS: not exact. The only difference is the comparison of the two 0x005434a3 results: the
// original calls it on the other character first and keeps that result in edi; this build calls it
// on the request's character first and spills the result, six bytes longer. Tried: swapping the
// operands, ==/else, a cast on one side, a reference to the element, the character as a pointer and
// one iterator for both loops keep that order; a local for the first result or an inline comparison
// gives the original's order but keeps the iterator in its register and drops its stack slot.
// Also keeping that order: an inline getter, comparison by reference or increment, an iterator class,
// declaration order and names, casts to an enum or __int64, a difference tested against 0, switch.
// An inline comparison of two values, called with them swapped, gives the original's order with the
// first result on the stack; so does ?: on it. An index computed from the iterator puts that result in
// a register (ebx), with the index's own code extra.
// FUNCTION: STARFLEETOP 0x00563335
void tGetNearbyLoggedOnCharacters::fn_00563335( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetNearbyLoggedOnCharactersRequest request;
	input >> request;

	fn_00719050();
	std::vector<tServCharacter> characters;
	std::vector<nDatabase::tID> characterIDs;
	fpAsyncDatabase->vfunction3( characterIDs, &characters, 1 );

	char flag = ( (fn_005551c9_object&)request ).fn_005551d7();
	nDatabase::tID noID;
	for( std::vector<tServCharacter>::iterator it =characters.begin(); it != characters.end(); ++it )
	{
		bool failed = !it->fn_0054340c();
		if( ( failed && !flag ) || ( !failed && !it->fn_005433dd() )
			|| ( (const std::vector<fn_005419e4_entry>&)*(tAccessPointer<int, int>&)( (fn_005430ad_owner*)it )->fn_005434f7() ).size() == 0
			|| it->fn_00543400() )
		{
			it->SetID( noID );
		}
	}

	nStoredProcedureArguments::tGetNearbyLoggedOnCharactersRequest::tGetNearbyLoggedOnCharactersRequestResponse response;
	fn_005430ad_owner& character = (fn_005430ad_owner&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877();
	int x = character.fn_005434b1().fn_0055f269();
	int y = character.fn_005434b1().fn_005e8f21();
	int range = ( (fn_005551c9_object&)request ).fn_005551c9();
	int others = 0;
	int maximum = ( (fn_005551c9_object&)request ).fn_005551d0();
	int count = 0;
	for( std::vector<tServCharacter>::iterator other = characters.begin(); other != characters.end(); ++other )
	{
		if( !other->GetID().IsValid() || character.GetID() == other->GetID() )
			continue;
		int hexX = ( (fn_005430ad_owner*)other )->fn_005434b1().fn_0055f269();
		int hexY = ( (fn_005430ad_owner*)other )->fn_005434b1().fn_005e8f21();
		if( hexX < x - range || hexX > x + range || hexY < y - range || hexY > y + range )
			continue;
		if( range > 0 )
		{
			if( x % 2 == 0 )
			{
				if( ( hexX == x + range && hexY == y + range ) || ( hexX == x + range && hexY == y - range ) )
					continue;
			}
			else
			{
				if( ( hexX == x - range && hexY == y + range ) || ( hexX == x - range && hexY == y - range ) )
					continue;
			}
		}
		( (std::vector<tServCharacter>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->push_back( *other );
		if( ( (fn_005430ad_owner*)other )->fn_005434a3() != character.fn_005434a3() )
			others++;
		if( maximum != -1 && ++count >= maximum )
			break;
	}

	union tSetter
	{
		void (__fastcall *plain)( void*, int, long );
		void (nSwitch::tResponse::*member)( long );
	};
	tSetter setOthers;
	setOthers.plain = ::fn_005e8ef0;
	( response.*setOthers.member )( others );
	response.fn_00716310( 0 );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}

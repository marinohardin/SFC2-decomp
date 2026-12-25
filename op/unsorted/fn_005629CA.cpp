// Unit:      unsorted/fn_005629CA.cpp
// Functions: 0x005629ca to 0x005629ca, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <vector>
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetFleetData.h"
#include "Common/Database/DatabaseID.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/AccessPointer.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0042b270_tree.h"
#include "unsorted/fn_005419ed_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0054340c_owner.h"
#include "unsorted/fn_005549d4_owner.h"
#include "unsorted/fn_005618de_vector.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetFleetDataRequest__tGetFleetDataResponse.h"
#include "unsorted/tServCharacter.h"

typedef nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse fn_005629ca_Response;

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// Defined in unsorted/fn_005547F6.cpp (0x005547f6).
template<> std::vector< fn_005629ca_Response::tFleetIconInfo >::~vector();

// MATCH-ONLY: the map's destructor is claimed as a member of fn_0042b270_tree (0x0042b077).
inline fn_0042b004_map::~fn_0042b004_map()
{
	( (fn_0042b270_tree*)this )->fn_0042b077();
}

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads the one character asked for, then the
// characters on its hex and the hexes around it, and answers with an icon for each ship of those
// that have the flag 0x005433e8 or 0x005433dd, except ships of the class types 0xd to 0x10 and
// 0x12. The status is 2 when the database does not give exactly one character.
// MATCH-ONLY: the linker folded several getters this calls with others of the same code; the
// casts reach them under the names the symbol table has: the request's identifier (+0x18,
// 0x0055e877) and its vfunction9 (+0x14, 0x00716950), the response's icons (+0x10, 0x0058c2e1),
// the access pointer's operator* (0x00604259) and the ship cache's class type (+0x20,
// 0x005e8f29). The vectors' members and the ship cache's identifier are called by the names
// 0x005618de, 0x0053fd7e, 0x005549d4 and 0x005419ed are claimed under.
// FUNCTION: STARFLEETOP 0x005629ca
void tGetFleetData::fn_005629ca( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetFleetDataRequest request;
	input >> request;

	fn_00719050();
	fn_005629ca_Response response;
	std::vector<tServCharacter> characters;
	std::vector<nDatabase::tID> characterIDs;
	const nDatabase::tID& characterID = (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877();
	( (fn_005618de_vector&)characterIDs ).fn_005618de( (fn_005618de_elem*)characterIDs.end(), (const fn_005618de_elem&)characterID );
	fpAsyncDatabase->vfunction3( characterIDs, &characters, 1 );
	if( characters.size() != 1 )
	{
		response.fn_00716310( 2 );
	}
	else
	{
		response.fn_00716310( 0 );
		fn_0042b004_map points = ( (fn_005430ad_owner*)&characters[0] )->fn_00543149();
		( (std::vector<fn_0054340c_owner>&)characters ).clear();
		fpAsyncDatabase->vfunction62( (const std::map<std::pair<int, int>, tHexPoint>&)points, &characters );
		for( std::vector<tServCharacter>::iterator it = characters.begin(); it != characters.end(); ++it )
		{
			if( it->fn_005433e8() || it->fn_005433dd() )
			{
				tHexPoint position = ( (fn_005430ad_owner*)it )->fn_005434b1();
				fn_0042c709_ptr shipCaches = ( (fn_005430ad_owner*)it )->fn_005434f7();
				for( std::vector< fn_005419e4_entry >::const_iterator cache = ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)shipCaches ).begin();
					cache != ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)shipCaches ).end(); ++cache )
				{
					int classType = ( (fn_005e89fd_layout*)cache )->fn_005e8f29();
					bool excluded = false;
					if( classType >= 0xd && classType <= 0x10 )
						excluded = true;
					if( classType == 0x12 )
						excluded = true;
					if( !excluded )
					{
						fn_005629ca_Response::tFleetIconInfo icon;
						icon.field_0c = it->GetID();
						icon.field_40 = classType;
						icon.field_44 = it->GetID() == (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877();
						icon.field_2c = position;
						icon.field_4c = ( (fn_005430ad_owner*)it )->fn_005434a3();
						icon.field_1c = ( (const fn_005419ed_owner*)cache )->fn_005419ed();
						( (fn_005549d4_owner*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->fn_005549d4( (int)&icon );
					}
				}
			}
		}
	}
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}

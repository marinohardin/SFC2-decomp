// Unit:      unsorted/fn_0056A9D5.cpp
// Functions: 0x0056a9d5 to 0x0056ad13, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/c_00546278.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nAsyncDatabaseProcedure__tCloseBids.h"
#include "unsorted/nStoredProcedureArguments__tCloseBidsRequest__tCloseBidsResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAuctionItem.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tShip.h"

#include "unsorted/fn_0056ad13_owner.h"




















// The library's members this unit calls; they are defined in other units.
template<> std::vector<nDatabase::tID>::vector( const std::vector<nDatabase::tID>& x );
template<> std::vector<nDatabase::tID>::~vector();
template<> std::vector<tShip>::~vector();
template<> std::vector<tServCharacter>::~vector();

// MATCH-ONLY: the vector's destructor (0x0056ad13) is claimed below under a placeholder class; the
// cast calls it by that name. The allocator gives this unit's vector a name of its own, so that
// the unit does not define the destructor of std::vector<tAuctionItem> too.
struct fn_0056a9d5_Allocator : public std::allocator<tAuctionItem>
{
};
typedef std::vector<tAuctionItem, fn_0056a9d5_Allocator> fn_0056a9d5_Vector;
template<> inline fn_0056a9d5_Vector::~vector()
{
	( (fn_0056ad13_owner*)this )->fn_0056ad13();
}

// HYPOTHESIS: the item's current bid; the body is claimed as this free function, which the linker
// folded with tAuctionItem's own member.
int __fastcall fn_004b94dc(void *self);

// HYPOTHESIS: the callback for the request: for each auction item, gives the ship to the
// character with the leading bid, returns to that character what the bid was below the maximum
// offered, and hands the item to the database's vfunction50.
// MATCH-ONLY: the character's and the ship's members are claimed under placeholder classes; the
// casts reach them there. The request's vfunction9 (+0x14, 0x00716950) is folded with
// tString::mStrLen.
// HYPOTHESIS: not exact yet: the original adds the maximum to the rest in ecx (add ecx, eax; push
// ecx), this in eax; the original's spelling of that sum is not found. All else is the same.
// Tried: `prestige += maximum`, with and without the variable for the maximum (adds in memory); the
// sum through a third variable (the same as now); one expression, as a - (b - c) and as
// a - (int32u)b + c (the character moves to esi early, one byte longer); a - b + c in one expression
// (the same fault); `prestige = prestige + maximum` (adds in memory); `maximum + prestige`, and the
// maximum as an int (both the same as now); a second variable for prestige - bid (three bytes longer).
// Also: prestige as int32u (the same as now); a - b + (int)c in one expression, which does add in
// ecx, as a - (int32u)b + c does, but calls 0x004b94dc before 0x0054a8c8; `( prestige -= b ) + c`
// (adds from memory, two bytes shorter); prestige - (int32u)b + c (five bytes longer).
// Also: `total = prestige; total += maximum`, and `prestige -= (int32u)b` (both the same as now);
// `prestige = a - b` and then prestige + (int)c (keeps prestige in ebx, one byte longer);
// prestige - b + (int)c (five bytes longer).
// FUNCTION: STARFLEETOP 0x0056a9d5
void nAsyncDatabaseProcedure::tCloseBids::fn_0056a9d5( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tCloseBidsRequest request;
	input >> request;

	fn_00719050();
	fn_0056a9d5_Vector items;
	fpAsyncDatabase->vfunction12( (std::vector<tAuctionItem>*)&items );
	for( fn_0056a9d5_Vector::iterator it = items.begin(); it != items.end(); ++it )
	{
		std::vector<nDatabase::tID> shipIDs;
		std::vector<tShip> ships;
		shipIDs.push_back( it->dc_GetItemID() );
		fpAsyncDatabase->vfunction9( shipIDs, &ships, 0 );
		if( ships.size() == 1 )
		{
			tShip& ship = ships[0];
			std::vector<nDatabase::tID> characterIDs;
			std::vector<tServCharacter> characters;
			characterIDs.push_back( it->dc_GetBidOwnerID() );
			fpAsyncDatabase->vfunction3( characterIDs, &characters, 0 );
			if( characters.size() == 1 )
			{
				tServCharacter& character = characters[0];
				int prestige = ( (tObject_00543551&)character ).fn_0054a8c8();
				prestige -= ::fn_004b94dc( it );
				int32u maximum = it->dc_GetBidMaximum();
				( (fn_005430ad_owner&)character ).fn_005439e4( prestige + maximum );
				( (c_00546278&)ship ).fn_005462f3( character.GetID() );
				( (fn_005430ad_owner&)character ).fn_0054372f( (fn_0054385d_source*)&ship );
				( (fn_005430ad_owner&)character ).fn_00543357( ship.GetID() );
				fpAsyncDatabase->vfunction42( character );
				fpAsyncDatabase->vfunction44( ship );

				tNotifierAgent notifier;
				notifier.fn_005cbbaa( character.GetID() );
				notifier.fn_005cbc97( character.GetID() );
				notifier.fn_005cbc48( character.GetID() );
				notifier.fn_005cba1f( ship.GetID() );
			}
		}
		fpAsyncDatabase->vfunction50( it );
	}

	nStoredProcedureArguments::tCloseBidsRequest::tCloseBidsResponse response;
	response.fn_00716310( 0 );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

// FUNCTION: STARFLEETOP 0x0056ad13
void fn_0056ad13_owner::fn_0056ad13()
{
	fn_0056ad13_elem *last = m_08;
	fn_0056ad13_elem *first = m_04;
	for ( ; first != last; ++first )
		first->~fn_0056ad13_elem();
	operator delete( m_04 );
	m_04 = 0;
	m_08 = 0;
	m_0c = 0;
}

#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
#include <string>

#include "Common/Database/DatabaseObject.h"
#include "Common/Database/DatabaseID.h"
// MATCH-ONLY: the string writer is called out of line (0x0042a116); see the header's note.
#define DATASTORE_OUT_OF_LINE_WRITE
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tShip.h"
#include "unsorted/tAuctionItem.h"
//
// The game's out-of-line string inserter, by the name of its claim in unsorted/fn_00404000.cpp.
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// FUNCTION: STARFLEETOP 0x00544b5c
tAuctionItem::tAuctionItem()
{
	dc_InitializeItem( nDatabase::tID(), "", 0, 0, 1.0 );
}

// The destructor is the compiler's; the constructors emit the vftable that holds its deleting form.
// FUNCTION: STARFLEETOP 0x00544c08 ??_GtAuctionItem@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00544c24 ??1tAuctionItem@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00544c79
tAuctionItem::tAuctionItem( double arg5, tShip* ship )
{
	dc_InitializeItem( ship->GetID(), ship->fn_00546296(), ship->fn_00410223(), ship->fn_00410223(), arg5 );
}

// FUNCTION: STARFLEETOP 0x00544d20
void tAuctionItem::dc_InitializeItem( const nDatabase::tID& id, std::string name, int info, int auctionValue, double auctionRate )
{
	dc_biddingHasBegun = false;
	dc_itemName = name;
	dc_itemID = id;
	dc_itemInfo = info;
	dc_auctionValue = auctionValue;
	dc_auctionRate = auctionRate;
	dc_turnOpened = 0;
	dc_turnToClose = 0;
	dc_currentBid = auctionValue * auctionRate;
	dc_turnBidMade = 0;
	dc_bidMaximum = 0;
}

// FUNCTION: STARFLEETOP 0x00544db7
void tAuctionItem::StreamOut( nDataStore::tOutput& output ) const
{
	tDatabaseObject::StreamOut( output );

	output << dc_biddingHasBegun;
	output << dc_itemName << dc_itemID << dc_itemInfo << dc_auctionValue << dc_auctionRate << dc_turnOpened << dc_turnToClose << dc_currentBid << dc_bidOwnerID << dc_turnBidMade << dc_bidMaximum;
}

// FUNCTION: STARFLEETOP 0x00544e66
void tAuctionItem::StreamIn( nDataStore::tInput& input )
{
	tDatabaseObject::StreamIn( input );

	input >> dc_biddingHasBegun;
	input >> dc_itemName >> dc_itemID >> dc_itemInfo >> dc_auctionValue >> dc_auctionRate >> dc_turnOpened >> dc_turnToClose >> dc_currentBid >> dc_bidOwnerID >> dc_turnBidMade >> dc_bidMaximum;
}

// The two tID::GetObjectID calls reach 0x006fd600, a body the linker shares with another class's
// one-line accessor; the analysis names that address after the other class.
// FUNCTION: STARFLEETOP 0x00544f0f
void tAuctionItem::SQLFillInsertStream( std::stringstream* SQL, bool lastOne )
{
	tDatabaseObject::SQLFillInsertStream( SQL );

	fn_00404e8a( *SQL << dc_biddingHasBegun << ", '", fn_006fc200( dc_itemName ) ) << "', " << dc_itemID.GetObjectID() << ", " << dc_itemInfo << ", " << dc_auctionValue << ", " << dc_auctionRate << ", " << dc_turnOpened << ", " << dc_turnToClose << ", " << dc_currentBid << ", " << dc_bidOwnerID.GetObjectID() << ", " << dc_turnBidMade << ", " << dc_bidMaximum << " )";
}

// FUNCTION: STARFLEETOP 0x00545084
void tAuctionItem::SQLFillUpdateStream( std::stringstream* SQL, bool lastOne )
{
	tDatabaseObject::SQLFillUpdateStream( SQL, lastOne );

	fn_00404e8a( *SQL << "BiddingHasBegun=" << dc_biddingHasBegun << ", ItemName='", fn_006fc200( dc_itemName ) ) << "', ItemID=" << dc_itemID.GetObjectID() << ", ItemInfo=" << dc_itemInfo << ", AuctionValue=" << dc_auctionValue << ", AuctionRate=" << dc_auctionRate << ", TurnOpened=" << dc_turnOpened << ", TurnToClose=" << dc_turnToClose << ", CurrentBid=" << dc_currentBid << ", BidOwnerID=" << dc_bidOwnerID.GetObjectID() << ", TurnBidMade=" << dc_turnBidMade << ", BidMaximum=" << dc_bidMaximum;
}

// FUNCTION: STARFLEETOP 0x00545221
const char* tAuctionItem::SQLTableName() const
{
	return "BidItem";
}

// HYPOTHESIS: slot 9 of the table is SQLFieldNames, the virtual that follows SQLTableName in
// tDatabaseObject (as in tMetaMapDesc). The text (at 0x0085c284) is read from the exe.
// FUNCTION: STARFLEETOP 0x00545227
const char* tAuctionItem::SQLFieldNames() const
{
	return " ( ID, Locked, LockID, BiddingHasBegun, ItemName, ItemID, ItemInfo, AuctionValue, "
		"AuctionRate, TurnOpened, TurnToClose, CurrentBid, BidOwnerID, TurnBidMade, BidMaximum ) ";
}

// FUNCTION: STARFLEETOP 0x0054522d
int tAuctionItem::dc_PlaceBid( const nDatabase::tID& bidder, int turn, int32u bid, nDatabase::tID& owner, int32u* ownerMaximum )
{
	// MATCH-ONLY: a named tID in its own block; a temporary copies from the constructor's
	// return register, the original copies from the stack and destroys the tID at once.
	{
		nDatabase::tID none( 0 );
		owner = none;
	}

	if ( !bidder.IsValid() || fn_00545560( turn ) || ( dc_HasBiddingBegun() && bid <= fn_004b94dc() ) )
		return 0;

	if ( dc_HasBiddingBegun() )
	{
		if ( bid < dc_GetBidMaximum() )
		{
			if ( !( bidder != dc_GetBidOwnerID() ) )
				return 0;
			dc_SetCurrentBid( bid + 1 );
			owner = dc_GetBidOwnerID();
		}
		else if ( bid == dc_GetBidMaximum() )
		{
			dc_SetCurrentBid( bid );
		}
		else
		{
			if ( bidder != dc_GetBidOwnerID() )
				dc_SetCurrentBid( dc_GetBidMaximum() + 1 );
			owner = dc_GetBidOwnerID();
			*ownerMaximum = dc_GetBidMaximum();
			// The original's layout: the two "return 1" cases share one exit and this case runs on
			// into the code below.
			goto lead;
		}
		return 1;
	}

lead:
	dc_SetBiddingBegun( true );
	dc_SetBidOwnerID( bidder );
	fn_00420f2f( turn );
	fn_00420f3c( bid );
	return 2;
}

// HYPOTHESIS: withdraws the leading bid unless the given bidder holds it.
// FUNCTION: STARFLEETOP 0x00545385
bool tAuctionItem::dc_ClearBidUnlessOwner( const nDatabase::tID& bidder )	// the copy sent to a client hides the leader from the others
{
	if ( !dc_GetBidOwnerID().IsValid() || dc_GetBidOwnerID() == bidder )
		return false;

	dc_SetBidOwnerID( nDatabase::tID() );
	fn_00420f2f( 0 );
	fn_00420f3c( 0 );
	return true;
}

// FUNCTION: STARFLEETOP 0x00545401
bool tAuctionItem::dc_HasBiddingBegun() const	// the SQL field BiddingHasBegun
{
	return dc_biddingHasBegun;
}

// FUNCTION: STARFLEETOP 0x00545405
void tAuctionItem::dc_SetBiddingBegun( bool value )	// the SQL field BiddingHasBegun
{
	dc_biddingHasBegun = value;
}

// HYPOTHESIS: true when the given bidder holds the leading bid.
// FUNCTION: STARFLEETOP 0x0054540f
bool tAuctionItem::dc_IsLeadingBidder( const nDatabase::tID& bidder )
{
	return bidder.IsValid() && dc_GetBidOwnerID().IsValid() && bidder == dc_GetBidOwnerID();
}

// FUNCTION: STARFLEETOP 0x00545451
int32u tAuctionItem::dc_GetCostOfBid( int option, const nDatabase::tID& bidder )
{
	if ( dc_IsLeadingBidder( bidder ) )
		return dc_GetBidForOption( option, bidder ) - dc_GetBidMaximum();

	return dc_GetBidForOption( option, nDatabase::tID() );
}

// HYPOTHESIS: the three bid multipliers are doubles at fixed exe addresses.
extern double g_007b0c20;
extern double g_007b0c28;
extern double g_007b0c30;

// FUNCTION: STARFLEETOP 0x005454c1
int32u tAuctionItem::dc_GetBidForOption( int option, const nDatabase::tID& bidder )
{
	int32u bid;
	if ( dc_IsLeadingBidder( bidder ) )
		bid = dc_GetBidMaximum();
	else
		bid = fn_004b94dc();

	switch ( option )
	{
	case 0:
		if ( !dc_HasBiddingBegun() )
			bid = fn_004b94dc();
		break;
	case 2:
		bid += 5;
		break;
	case 3:
		bid += 10;
		break;
	case 4:
		bid = bid * g_007b0c20;
		break;
	case 5:
		bid = bid * g_007b0c28;
		break;
	case 6:
		bid = bid * g_007b0c30;
		break;
	default:
		bid += 1;
		break;
	}

	return bid;
}

// HYPOTHESIS: true once the auction has begun and the given turn reaches TurnToClose.
// FUNCTION: STARFLEETOP 0x00545560
bool tAuctionItem::fn_00545560( int arg )
{
	return dc_HasBiddingBegun() ? arg >= dc_turnToClose : 0;
}

// FUNCTION: STARFLEETOP 0x00545581
std::string tAuctionItem::dc_GetItemName() const	// the SQL field ItemName
{
	return dc_itemName;
}

// FUNCTION: STARFLEETOP 0x005455b7
const nDatabase::tID& tAuctionItem::dc_GetItemID() const	// the SQL field ItemID
{
	return dc_itemID;
}

// FUNCTION: STARFLEETOP 0x005455bb
const nDatabase::tID& tAuctionItem::dc_GetBidOwnerID() const	// the SQL field BidOwnerID
{
	return dc_bidOwnerID;
}

// FUNCTION: STARFLEETOP 0x005455c2
int32u tAuctionItem::dc_GetBidMaximum() const	// the SQL field BidMaximum
{
	return dc_bidMaximum;
}

// FUNCTION: STARFLEETOP 0x005455c9
void tAuctionItem::dc_SetTurnOpened( int32u value )	// the SQL field TurnOpened
{
	dc_turnOpened = value;
}

// FUNCTION: STARFLEETOP 0x005455d6
void tAuctionItem::dc_SetTurnToClose( int32u value )	// the SQL field TurnToClose
{
	dc_turnToClose = value;
}

// FUNCTION: STARFLEETOP 0x005455e3
void tAuctionItem::dc_SetCurrentBid( int32u value )	// the SQL field CurrentBid
{
	dc_currentBid = value;
}

// FUNCTION: STARFLEETOP 0x005455f0
void tAuctionItem::dc_SetBidOwnerID( const nDatabase::tID& id )	// the SQL field BidOwnerID
{
	dc_bidOwnerID = id;
}

// FUNCTION: STARFLEETOP 0x0054560f
template<>
tClassAllocator<tAuctionItem>::tClassAllocator()
{
	tDynamicAllocator::Instance()->mAddToAllocList( typeid( tAuctionItem ), this );
}

// MATCH-ONLY: the SDK's template mAllocate, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x0054564b
template<>
tAllocatedClass* tClassAllocator<tAuctionItem>::mAllocate()
{
	tAuctionItem* pClass = new tAuctionItem();

	pClass->mSetAllocatorID( fAllocID );

	return pClass;
}

// MATCH-ONLY: the SDK's template mAssignAllocID, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x00545697
template<>
void tClassAllocator<tAuctionItem>::mAssignAllocID( iAllocatorID allocID )
{
	fAllocID = allocID;
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005456e1
void fn_005456e1()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005456ed
void fn_005456ed()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005456f9
void fn_005456f9()
{
	atexit(fn_004bd431);
}

// The adjustor thunk of the deleting destructor, in the stream base's vftable.
// FUNCTION: STARFLEETOP 0x00545705 ??_EtAuctionItem@@W7AEPAXI@Z

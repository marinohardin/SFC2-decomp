//	tAuctionItem.h: tAuctionItem.
// Evidence:  class (RTTI; original file unknown)

#ifndef tAuctionItem_h
#define tAuctionItem_h 1

#include <string>
#include "Common/Database/DatabaseObject.h"
#include "Common/Database/DatabaseID.h"

class tShip;

// HYPOTHESIS: layout read from the constructor; the fields between the named ones are not
// identified yet.
class tAuctionItem : public nDatabase::tDatabaseObject
{
public:
	tAuctionItem();
	// HYPOTHESIS: the double is the item's price or bid; the ship is read from the call order.
	tAuctionItem( double arg5, tShip* ship );
	// No destructor is declared: the original's (0x00544c24) is the compiler's implicit one.
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );
	virtual void SQLFillInsertStream( std::stringstream* SQL, bool lastOne = false );
	virtual void SQLFillUpdateStream( std::stringstream* SQL, bool lastOne = false );
	virtual const char* SQLTableName() const;
	// The exe's vtable holds 0x00545227 in tDatabaseObject's SQLFieldNames slot; the slots
	// after it are the base's, so the class adds no virtual of its own.
	virtual const char* SQLFieldNames() const;
	// The two integer arguments are the item's info and its auction value; the function stores the value's
	// product with the double at +0x88 (fild, so auctionValue is a signed int).
	void dc_InitializeItem( const nDatabase::tID& id, std::string name, int info, int auctionValue, double auctionRate );
	// HYPOTHESIS: places a bid; returns 0 when refused, 1 when outbid, 2 when the bidder leads.
	int dc_PlaceBid( const nDatabase::tID& bidder, int turn, int32u bid, nDatabase::tID& owner, int32u* ownerMaximum );
	// HYPOTHESIS: small accessors read from their callers; 0x004b94dc, 0x00420f2f and 0x00420f3c
	// are bodies the linker shares with other classes' one-line members.
	bool dc_HasBiddingBegun() const;
	void dc_SetBiddingBegun( bool value );
	bool fn_00545560( int arg );
	std::string dc_GetItemName() const;
	const nDatabase::tID& dc_GetItemID() const;
	int32u fn_004b94dc() const;
	const nDatabase::tID& dc_GetBidOwnerID() const;
	int32u dc_GetBidMaximum() const;
	void dc_SetTurnOpened( int32u value );
	void dc_SetTurnToClose( int32u value );
	void dc_SetCurrentBid( int32u value );
	void dc_SetBidOwnerID( const nDatabase::tID& id );
	void fn_00420f2f( int value );
	void fn_00420f3c( int32u value );
	bool dc_ClearBidUnlessOwner( const nDatabase::tID& bidder );
	// HYPOTHESIS: returns bool; the caller 0x00545451 tests al.
	bool dc_IsLeadingBidder( const nDatabase::tID& bidder );
	// HYPOTHESIS: the first argument's type and meaning are unknown; it is passed through to
	// dc_GetBidForOption.
	int32u dc_GetCostOfBid( int option, const nDatabase::tID& bidder );
	int32u dc_GetBidForOption( int option, const nDatabase::tID& bidder );
protected:
	bool dc_biddingHasBegun;	// +0x48
	std::string dc_itemName;	// +0x4c
	nDatabase::tID dc_itemID;	// +0x5c
	int32s dc_itemInfo;	// +0x6c
	int32s dc_auctionValue;	// +0x70
	double dc_auctionRate;	// +0x78
	int32u dc_turnOpened;	// +0x80
	int32u dc_turnToClose;	// +0x84
	int32u dc_currentBid;	// +0x88
	nDatabase::tID dc_bidOwnerID;	// +0x8c
	int32u dc_turnBidMade;	// +0x9c
	int32u dc_bidMaximum;	// +0xa0
};

#endif

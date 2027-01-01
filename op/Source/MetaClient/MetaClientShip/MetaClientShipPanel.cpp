// Unit:      Source/MetaClient/MetaClientShip/MetaClientShipPanel.cpp
// Functions: 0x005f2356 to 0x005f2c39, 8 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)
#include "unsorted/logic_error.h"	// MATCH-ONLY: the exception classes' members are called, never emitted here
#define tMetaClientShipPanel_field_e0_bytes
#define DATABASEID_OUT_OF_LINE_COPY	// MATCH-ONLY: 0x005f2c39 calls the copy (0x00564909)
#include "unsorted/tMetaClientShipPanelCreator.h"
#include "unsorted/fn_004d2636_object.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_004d2797_owner.h"
#include "unsorted/tObject_0090b730.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Timer/Timer.h"
void fn_004d3306( long arg1 );
bool fn_004d31b2( long arg1, long arg2 );

struct fn_0060810e_entry;
fn_0060810e_entry* fn_00607dce();

// HYPOTHESIS: the names 0x004d31ed and 0x004d31b2 take for the panel's two layouts; the first pair
// is for state 5 of the object at 0x0090b730.
extern const char* g_00877f9c;
extern const char* g_00877fa0;
extern const char* g_00877fa4;
extern const char* g_00877fa8;

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release below, so the compiler knew Leave cannot throw; here that takes the throw().
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

// HYPOTHESIS: the object at +0x158, of which only a call through slot 5 of its vtable is seen.
class fn_005f2736_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
};

// HYPOTHESIS: the object at +0x158 is a tTimer and the one at +0x15c its callback: slot 1 takes a
// due time, a period, a callback and a context, as the tTimer overload the compiler puts there.
// FUNCTION: STARFLEETOP 0x005f2356
void tMetaClientShipPanel::fn_slot18( void )
{
	tOptex::tGuard guard( &field_b8 );

	tMetaClientPanel::fn_slot18();

	if( gObject_0090b730.fn_0060ca4f() == 5 )
	{
		reinterpret_cast< fn_004d2797_owner* >( field_e0 )->fn_004d2797( 0x11408, "BidButton0", 0 );
		reinterpret_cast< fn_004d2797_owner* >( field_e0 )->fn_004d2797( 0x11409, "BidButton1", 0 );
		reinterpret_cast< fn_004d2797_owner* >( field_e0 )->fn_004d2797( 0x1140a, "BidButton2", 0 );
		reinterpret_cast< fn_004d2797_owner* >( field_e0 )->fn_004d2797( 0x1140b, "BidButton3", 0 );

		field_160 = (long) g_00877f9c;
		field_164 = (long) g_00877fa0;

		fn_004d31ed( (const char*) field_160, 1, fn_00607dce(), fn_slot17(), fn_slot16() );
		fn_004d31b2( field_164, (long) fn_00607dce() );

		fBidListBox_Class = fn_004d3446( 0x11400 );
		fBidListBox_BPV = fn_004d3446( 0x11401 );
		fBidListBox_CurBid = fn_004d3446( 0x11402 );
		fBidListBox_YourBid = fn_004d3446( 0x11403 );
		fBidListBox_Closing = fn_004d3446( 0x11404 );

// The original's line numbers: validate() compiles them in.
#line 260
		validate( fBidListBox_Class );
		validate( fBidListBox_BPV );
		validate( fBidListBox_CurBid );
		validate( fBidListBox_YourBid );
		validate( fBidListBox_Closing );

		fBidListBox_Class->vfunction67( 1, 0 );
		fBidListBox_BPV->vfunction67( 1, 0 );
		fBidListBox_CurBid->vfunction67( 1, 0 );
		fBidListBox_YourBid->vfunction67( 1, 0 );
		fBidListBox_Closing->vfunction67( 1, 0 );
	}
	else
	{
		reinterpret_cast< fn_004d2797_owner* >( field_e0 )->fn_004d2797( 0x1140c, "BuyShip", 0 );

		field_160 = (long) g_00877fa4;
		field_164 = (long) g_00877fa8;

		fn_004d31ed( (const char*) field_160, 1, fn_00607dce(), fn_slot17(), fn_slot16() );
		fn_004d31b2( field_164, (long) fn_00607dce() );

		fBidListBox_Class = fn_004d3446( 0x11405 );
		fBidListBox_BPV = fn_004d3446( 0x11406 );
		fBidListBox_CurBid = fn_004d3446( 0x11407 );

		validate( fBidListBox_Class );
		validate( fBidListBox_BPV );
		validate( fBidListBox_CurBid );

		fBidListBox_Class->vfunction67( 1, 0 );
		fBidListBox_BPV->vfunction67( 1, 0 );
		fBidListBox_CurBid->vfunction67( 1, 0 );
	}

	reinterpret_cast< tTimer* >( field_158 )->StartTimer( 1, 10000, reinterpret_cast< tTimer::iTimerCallback* >( field_15c ), 0 );
}
#line 145"MetaClientShipPanel.cpp"

// FUNCTION: STARFLEETOP 0x005f2736
void tMetaClientShipPanel::fn_005f2736()
{
	tOptex::tGuard guard( &field_b8 );

	reinterpret_cast< fn_005f2736_object* >( field_158 )->vfunction5();
	reinterpret_cast< fn_004d2636_object* >( field_e0 )->fn_004d290d();
	fn_004d3306( field_160 );
	fn_004d3306( field_164 );
	fn_00607d61()->dc_ClearDropLists();
}

#include <string>
#include "Tiger/tstring.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tPanelMgr.h"
#include "unsorted/tAccessPointer_0060422e.h"

// The SDK's inline tOptex destructor, the body unsorted/tClientCharacter.cpp claims (0x004296c8).
// MATCH-ONLY: the SDK declares no throw(); the original sets no unwind state before the call.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0058F000.cpp does.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

// The first five messages are the buttons 0x005f2356 adds.
// FUNCTION: STARFLEETOP 0x005f27ad
void tMetaClientShipPanel::fn_005f27ad( c_0046aa10_message msg )
{
	tOptex::tGuard guard( &field_b8 );

	switch( msg.id )
	{
	case 0x1140c:
		fn_005f2c39( 0 );
		break;
	case 0x1140b:
		fn_005f2c39( 6 );
		break;
	case 0x1140a:
		fn_005f2c39( 5 );
		break;
	case 0x11409:
		fn_005f2c39( 3 );
		break;
	case 0x11408:
		fn_005f2c39( 2 );
		break;
	case 0x202:
		if( fn_005f2a9e( msg.m_04 ) && msg.m_0C == 6 && msg.m_08 > -1 )
		{
			field_d0->dc_OpenVesselLibrary( fBidListBox_Class->vfunction68()->mCharStr() );
		}
		break;
	}
}

// MATCH-ONLY: the exe folds the wrapper's Lock (0x0042c709), the pointer's operator* (0x00604259)
// and its Done (0x005f4352) with other instantiations; the casts name each by its one symbol.
// FUNCTION: STARFLEETOP 0x005f289f
void tMetaClientShipPanel::fn_slot15( void )
{
	tOptex::tGuard guard( &field_b8 );

	bool changed = false;
	tSingleAccessWrapper< std::vector< int > >::iPtr ships = ( (tSingleAccessWrapper< std::vector< int > >&)field_17c ).Lock();
	if( ( (fn_00556ae8_tree&)*(tAccessPointer< int, int >&)ships ).m_size != 0 )
	{
		changed = true;
		field_168 = (fn_00556ab0_Member&)*(tAccessPointer< int, int >&)ships;
		( (fn_00556ae8_tree&)*(tAccessPointer< int, int >&)ships ).dc_ClearAuctionItems();
	}
	( (tAccessPointer_0060422e&)ships ).Done();

	if( changed )
	{
		fn_005f2ea0();
	}
}

#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/nStoredProcedureArguments__tGetAuctionShipsRequest.h"
#include "unsorted/tObject_0092deb4.h"

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as above.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

// Asks for the ships on auction for the player's character.
// MATCH-ONLY: the cast names the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x005f294e
void tMetaClientShipPanel::fn_005f294e()
{
	tOptex::tGuard guard( &field_b8 );

	nStoredProcedureArguments::tGetAuctionShipsRequest request( fMyAddress, 2, ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );
// The original's line number: validate() compiles it in.
#line 407
	validate( fEconomyRelayID );
	( (nSwitch::tSwitch*)field_cc )->fn_00714020( fEconomyRelayID, 2, &request );
}
#line 269"MetaClientShipPanel.cpp"

// FUNCTION: STARFLEETOP 0x005f2a58
void tMetaClientShipPanel::fn_005f2a58( long unused )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005f294e();
}

#include "unsorted/tVisObject.h"

// Keeps the selection of the list box the message came from, for all of them.
// MATCH-ONLY: the casts name 0x0045f4c2 by the class it is claimed with.
// FUNCTION: STARFLEETOP 0x005f2a9e
bool tMetaClientShipPanel::fn_005f2a9e( long control )
{
	tOptex::tGuard guard( &field_b8 );

	if( control == (long) fBidListBox_Class )
		field_1c8 = fBidListBox_Class->vfunction70();
	else if( control == (long) fBidListBox_BPV )
		field_1c8 = fBidListBox_BPV->vfunction70();
	else if( control == (long) fBidListBox_CurBid )
		field_1c8 = fBidListBox_CurBid->vfunction70();
	else if( gObject_0090b730.fn_0060ca4f() == 5 )
	{
		if( control == (long) fBidListBox_YourBid )
			field_1c8 = fBidListBox_YourBid->vfunction70();
		else if( control == (long) fBidListBox_Closing )
			field_1c8 = fBidListBox_Closing->vfunction70();
		else
			return false;
	}
	else
		return false;

	if( !field_194.empty() )
	{
		field_1b8 = field_194.at( field_1c8 );
	}

	fBidListBox_Class->vfunction69( field_1c8 );
	fBidListBox_BPV->vfunction69( field_1c8 );
	fBidListBox_CurBid->vfunction69( field_1c8 );
	if( gObject_0090b730.fn_0060ca4f() == 5 )
	{
		fBidListBox_YourBid->vfunction69( field_1c8 );
		fBidListBox_Closing->vfunction69( field_1c8 );
	}

	( (tVisObject*) fBidListBox_Class )->fn_0045f4c2();
	( (tVisObject*) fBidListBox_BPV )->fn_0045f4c2();
	( (tVisObject*) fBidListBox_CurBid )->fn_0045f4c2();
	if( gObject_0090b730.fn_0060ca4f() == 5 )
	{
		( (tVisObject*) fBidListBox_YourBid )->fn_0045f4c2();
		( (tVisObject*) fBidListBox_Closing )->fn_0045f4c2();
	}

	fn_005f34de();
	return true;
}

#include "unsorted/fn_005598e2_tree.h"
#include "unsorted/nStoredProcedureArguments__tBidRequest.h"

// MATCH-ONLY: the SDK's operator->, which 0x005f2c39 expands once, with calls to its guard's
// constructor (0x0042a0e4) and destructor (0x00429a18): the forwarding calls take the compiler past
// its eight levels of inline expansion, as in unsorted/tMetaClientPlayerListPanel.cpp.
class fn_005f2c39_pointer : public tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >
{
public:
	__forceinline fn_0042a480_object* operator->()	{ return fn_access2(); }

protected:
	__forceinline fn_0042a480_object* fn_access2()	{ return fn_access3(); }
	__forceinline fn_0042a480_object* fn_access3()	{ return fn_access4(); }
	__forceinline fn_0042a480_object* fn_access4()	{ return fn_access5(); }
	__forceinline fn_0042a480_object* fn_access5()	{ return fn_access6(); }
	__forceinline fn_0042a480_object* fn_access6()	{ return fn_access7(); }
	__forceinline fn_0042a480_object* fn_access7()	{ return fn_access8(); }
	__forceinline fn_0042a480_object* fn_access8()
	{
		tOptex::tGuard guard( &fAccess );
		return fPointer;
	}
};

// MATCH-ONLY: the library map's find, which hands the key to its tree's.
inline fn_005598e2_tree::iterator fn_005f2c39_find( fn_005598e2_tree& tree, const nDatabase::tID& key )
{
	return tree.fn_0055973a( key );
}

// Bids for the selected ship, unless the character has three ships already.
// MATCH-ONLY: the casts name the folded operator* (0x00604259) and the tree's find (0x0055973a) by
// the symbols they are claimed with.
// FUNCTION: STARFLEETOP 0x005f2c39
void tMetaClientShipPanel::fn_005f2c39( long column )
{
	tOptex::tGuard guard( &field_b8 );

	std::vector< nDatabase::tID > ships;
	( (fn_005f2c39_pointer&)gObject_0092deb4->fn_004d16b2() )->FUN_0042ab25( ships );

	if( fBidListBox_Class && !field_194.empty() && ships.size() < 3 )
	{
		unsigned int selected = fBidListBox_Class->vfunction70();
		if( selected < field_194.size() )
		{
			if( fn_005f2c39_find( (fn_005598e2_tree&)field_168, field_194.at( selected ) )._Node() !=( (fn_005598e2_tree&)field_168 ).end()._Node() )
			{
				nStoredProcedureArguments::tBidRequest request( fMyAddress, 4, field_194.at( selected ),
					( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba(),
					( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa2b(), column );
// The original's line number: validate() compiles it in.
#line 573
				validate( fEconomyRelayID );
				( (nSwitch::tSwitch*)field_cc )->fn_00714020( fEconomyRelayID, 3, &request );
			}
		}
	}
}
#line 393"MetaClientShipPanel.cpp"

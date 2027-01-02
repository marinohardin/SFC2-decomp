// Unit:      unsorted/fn_005F2EA0.cpp
// Functions: 0x005f2ea0 to 0x005f2ea0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/logic_error.h"	// MATCH-ONLY: the exception classes' members are called, never emitted here
#include "unsorted/fn_00402fe2_sstream.h"
#include "Tiger/tstring.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_0042b0fd_owner.h"
#include "unsorted/fn_00547a28.h"
#include "unsorted/fn_006076f6_owner.h"
#include "unsorted/tAuctionItem.h"
#include "unsorted/tListBox_Base.h"
#include "unsorted/tMetaClientShipPanelCreator.h"	// tMetaClientShipPanel
#include "unsorted/tObject_0090b730.h"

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
// release, so the compiler knew Leave cannot throw; here that takes the throw().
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

// The string inserter (unsorted/fn_00404000.cpp), a getter the linker shares between classes
// (unsorted/fn_004B9000.cpp) and the clock's setter (unsorted/fn_005C7EAC.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
int __fastcall fn_004b94dc( void* self );
void __fastcall fn_005c7fc6( char* param_1, int, float param_2 );

// Declared only: the original calls the game's copies (0x0041a2f0, 0x0053f34e, 0x00461164,
// 0x0042d292 and 0x0042add2).
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( long _X );
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );
namespace std { template<> ostream& operator<<( ostream& _O, const char* _X ); }
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;
template<> void std::vector<nDatabase::tID>::push_back( const nDatabase::tID& _X );

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the first
// four streams' `vbase destructor' (0x00401fd2) is expanded and the fifth's stays a call, as in the
// original; what used that budget is not recovered.
inline int fn_005f2ea0_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// Fills the list boxes with the ships on auction, one line each, and selects the ship that was
// selected before.
// MATCH-ONLY: the casts name the folded and the library's functions by the classes they are
// claimed with.
// FUNCTION: STARFLEETOP 0x005f2ea0
void tMetaClientShipPanel::fn_005f2ea0()
{
	tOptex::tGuard guard( &field_b8 );

	if( !dc_IsEntered() )
		return;

	// MATCH-ONLY: the original calls 0x005c7fc6 as a member with one stack argument, as in
	// unsorted/fn_005E49E3.cpp.
	union
	{
		void (__fastcall* function)( char*, int, float );
		void (tCurrentTime::*member)( int32u );
	} setTurn;
	setTurn.function = ::fn_005c7fc6;

	tCurrentTime time = ( (fn_006076f6_owner*)this )->fn_006076f6();

	( (fn_0042b0fd_owner&)field_194 ).clear();
	field_1a4.fn_005f3da6();

	fBidListBox_Class->vfunction50();
	fBidListBox_BPV->vfunction50();
	fBidListBox_CurBid->vfunction50();
	if( gObject_0090b730.fn_0060ca4f() == 5 )
	{
		fBidListBox_YourBid->vfunction50();
		fBidListBox_Closing->vfunction50();
	}

	fn_00556ae8_tree& ships = (fn_00556ae8_tree&)field_168;
	for( fn_00556ae8_tree::iterator it( ships.m_head->left ); it != fn_00556ae8_tree::iterator( ships.m_head ); ( (fn_00557011_Iterator&)it ).dc_MoveToNext() )
	{
		// The node's value is the ship's ID and, at +0x20, its auction item.
		tAuctionItem& item = *(tAuctionItem*)( (char*)it.m_node + 0x20 );

		field_194.push_back( item.dc_GetItemID() );
		field_1a4.fn_005f3bf1( item.dc_GetItemID() ) = field_194.size() - 1;

		if( fBidListBox_Class )
		{
			std::stringstream stream;
			fn_00404e8a( stream, item.dc_GetItemName() );
			fBidListBox_Class->vfunction54( tString( stream.str().c_str() ), -1, 0, -1 );
		}
		if( fBidListBox_BPV )
		{
			std::stringstream stream;
			stream << (long)( (tListBox_Base&)item ).tListBox_Base::vfunction45();
			fBidListBox_BPV->vfunction54( tString( stream.str().c_str() ), -1, 0, -1 );
		}
		if( fBidListBox_CurBid )
		{
			std::stringstream stream;
			if( !item.dc_HasBiddingBegun() && gObject_0090b730.fn_0060ca4f() != 4 )
			{
				stream << "-";
			}
			else
			{
				stream << (int32u)::fn_004b94dc( &item );
			}
			fBidListBox_CurBid->vfunction54( tString( stream.str().c_str() ), -1, 0, -1 );
		}
		if( gObject_0090b730.fn_0060ca4f() == 5 )
		{
			if( fBidListBox_YourBid )
			{
				std::stringstream stream;
				if( item.dc_GetBidOwnerID().IsValid() )
				{
					stream << item.dc_GetBidMaximum();
				}
				else
				{
					stream << "-";
				}
				fBidListBox_YourBid->vfunction54( tString( stream.str().c_str() ), -1, 0, -1 );
			}
			if( fBidListBox_Closing )
			{
				std::stringstream stream;
				if( item.dc_HasBiddingBegun() )
				{
					( time.*setTurn.member )( ::fn_00547a28( &item ) );
					fn_00404e8a( stream, time.fn_005c7eb6() );
				}
				else
				{
					stream << "-";
				}
				fBidListBox_Closing->vfunction54( tString( stream.str().c_str() ), -1, 0, -1 );
			}
		}
	}

	if( field_168.field_10 > 0 )
	{
		fn_005f3dfb_tree::iterator selected = field_1a4.fn_005f3dba( field_1b8 );
		if( selected != field_1a4.end() )
		{
			field_1c8 = *(int*)( (char*)selected.node + 0x1c );
		}
		if( (unsigned int&)field_1c8 >= field_168.field_10 )
		{
			field_1c8 = field_168.field_10 - 1;
		}
		if( fBidListBox_Class && field_1c8 > -1 )
		{
			fBidListBox_Class->vfunction69( field_1c8 );
			fn_005f2a9e( (long)fBidListBox_Class );
		}
	}
	else
	{
		field_1c8 = -1;
	}

	fn_005f34de();
	fn_005f2ea0_budget( (const int*)this ); fn_005f2ea0_budget( (const int*)this );
	fn_005f2ea0_budget( (const int*)this ); fn_005f2ea0_budget( (const int*)this );
	fn_005f2ea0_budget( (const int*)this ); fn_005f2ea0_budget( (const int*)this );
	fn_005f2ea0_budget( (const int*)this ); fn_005f2ea0_budget( (const int*)this );
}

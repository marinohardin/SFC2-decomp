// Unit:      unsorted/fn_0058E2B1.cpp
// Functions: 0x0058e2b1 to 0x0058eff4, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: 0x0058ea51 sets no unwind state around the copy of its result (see tCurrentTime.h).
#define FN_0058EA51_NOTHROW_COPY
#define TSTORESSTATE_ITEM_RATE_SETTERS	// MATCH-ONLY: for 0x0058e5de (see tStoresState.h)
#include "Common/Thread/Optex.h"
#include <set>
#include <vector>
#include <map>
#include "Common/Thread/SingleAccessWrapper.h"
#define FN_0058CBA9_INLINE_INSERTS
#include "unsorted/fn_0058cba9_insert.h"
#include "unsorted/fn_005598ce_tree.h"	// the clear of the rates

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is 0x004296c8,
// claimed in tClientCharacter.cpp); with throw() no unwind state is set before the call.
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}
		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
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

#include "unsorted/fn_0058eab0_owner.h"
#include "Common/Settings.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/fn_0053434b_object.h"
#include "unsorted/fn_0058efb1_owner.h"
#include "unsorted/fn_0058d7fa_owner.h"
#include "unsorted/fn_005cf073_owner.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/fn_0058b434_owner.h"
#include "unsorted/tStoresState__tFighterInfo.h"
#include "unsorted/fn_00452a47_owner.h"
#include "unsorted/fn_0055a62f_tree.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();
// HYPOTHESIS: the year of the campaign's clock.
long __fastcall fn_005c7f5d( tCurrentTime* param_1 );

// FUNCTION: STARFLEETOP 0x0058e2b1
void fn_0058eab0_owner::fn_0058e2b1( std::vector< tShip >& ships, std::map< nDatabase::tID, double >& rates )
{
	tOptex::tGuard guard( &m_b8 );
	std::stringstream key;
	float difficultyRate;
	float repairRate;

	key << "Economy/Cost/Difficulty/" << (long)fn_0058eab0();
	fn_005d481f()->GetValue( key.str(), &difficultyRate );
	fn_005d481f()->GetValue( "Economy/Cost/Ship/SupplyDock/Repair", &repairRate );

	rates.clear();
	for( std::vector< tShip >::iterator ship = ships.begin(); ship != ships.end(); ++ship )
	{
		rates[ ship->GetID() ] = repairRate * difficultyRate;
	}
}

// HYPOTHESIS: the class rates are a std::vector< float >.
// MATCH-ONLY: declared as the vector whose folded destructor is claimed for 0x00571a7a.
// FUNCTION: STARFLEETOP 0x0058e3fd
void fn_0058eab0_owner::fn_0058e3fd( std::vector< tShip >& ships, std::map< nDatabase::tID, double >& rates )
{
	tOptex::tGuard guard( &m_b8 );
	fn_005717f7_vector classRates;
	std::stringstream key;
	float difficultyRate;
	float tradeInRate;

	key << "Economy/Cost/Difficulty/" << (long)fn_0058eab0();
	fn_005d481f()->GetValue( key.str(), &difficultyRate );
	fn_005d481f()->GetValue( "Economy/Cost/Ship/SupplyDock/TradeIn", &tradeInRate );
	fn_005d481f()->GetList( "Economy/Cost/Ship/ClassType", (std::vector< float >*)&classRates, NULL );

	rates.clear();
	for( std::vector< tShip >::iterator ship = ships.begin(); ship != ships.end(); ++ship )
	{
		float classRate = 1.0f;
		int classType = ship->fn_00546292();
		if( classType > -1 && classType < ( (std::vector< float >&)classRates ).size() )
		{
			classRate = ( (std::vector< float >&)classRates )[ classType ];
		}
		rates[ ship->GetID() ] = classRate * tradeInRate * difficultyRate;
	}
}

// The rates of each ship's stores: the settings' rates by the difficulty's, and the cost of each fighter
// the ship can carry.
// HYPOTHESIS: the map is keyed by the ships' IDs and holds tStoresState::tItemRates; the header's
// parameter type is the one the callers pass.
// MATCH-ONLY: the casts name the map's folded functions and the fighters' push_back as claimed.
// FUNCTION: STARFLEETOP 0x0058e5de
void fn_0058eab0_owner::fn_0058e5de( std::vector< tShip >& ships, std::map< std::string, float >& rates )
{
	tOptex::tGuard guard( &m_b8 );
	std::stringstream key;
	float difficultyRate;
	float missilesRate;
	float fightersRate;
	float shuttlesRate;
	float marinesRate;
	float minesRate;
	float sparePartsRate;

	key << "Economy/Cost/Difficulty/" << (long)fn_0058eab0();
	fn_005d481f()->GetValue( key.str(), &difficultyRate );
	fn_005d481f()->GetValue( "Economy/Cost/Ship/SupplyDock/Missiles", &missilesRate );
	fn_005d481f()->GetValue( "Economy/Cost/Ship/SupplyDock/Fighters", &fightersRate );
	fn_005d481f()->GetValue( "Economy/Cost/Ship/SupplyDock/Shuttles", &shuttlesRate );
	fn_005d481f()->GetValue( "Economy/Cost/Ship/SupplyDock/Marines", &marinesRate );
	fn_005d481f()->GetValue( "Economy/Cost/Ship/SupplyDock/Mines", &minesRate );
	fn_005d481f()->GetValue( "Economy/Cost/Ship/SupplyDock/SpareParts", &sparePartsRate );

	( (fn_0055a62f_tree&)rates ).fn_0055a5c9();
	for( std::vector< tShip >::iterator ship = ships.begin(); ship != ships.end(); ++ship )
	{
		tStoresState::tItemRates itemRates;
		itemRates.fn_004513b4( 1, missilesRate * difficultyRate );
		itemRates.fn_004513b4( 2, fightersRate * difficultyRate );
		itemRates.fn_004513b4( 3, shuttlesRate * difficultyRate );
		itemRates.fn_004513c3( 0, marinesRate * difficultyRate );
		itemRates.fn_004513c3( 1, minesRate * difficultyRate );
		itemRates.fn_004513c3( 2, sparePartsRate * difficultyRate );

		std::vector< tFighterSpecEntry > fighters;
		( (fn_0058b434_owner*)m_d0 )->fn_0058c202( *ship, fighters );
		for( std::vector< tFighterSpecEntry >::iterator fighter = fighters.begin(); fighter != fighters.end(); ++fighter )
		{
			( (fn_00452a47_owner*)&itemRates.m48 )->fn_00452a47( (int)&tStoresState::tFighterInfo( fighter->field_10, fighter->field_38 ) );
		}
		( (fn_0055a62f_tree&)rates ).fn_0055a54c( ship->GetID() ) = itemRates;
	}
}

// FUNCTION: STARFLEETOP 0x0058e9e7
void fn_0058eab0_owner::fn_0058e9e7( const tCurrentTime& time )
{
	tOptex::tGuard guard( &m_b8 );
	m_e8 = time;
	m_d0->fn_0058b484( m_e8 );
}

// FUNCTION: STARFLEETOP 0x0058ea51
tCurrentTime fn_0058eab0_owner::fn_0058ea51()
{
	tOptex::tGuard guard( &m_b8 );
	return m_e8;
}

// FUNCTION: STARFLEETOP 0x0058ea89
void fn_0058eab0_owner::fn_0058ea89( int value )
{
	tOptex::tGuard guard( &m_b8 );
	m_118 = value;
}

// FUNCTION: STARFLEETOP 0x0058eab0
int fn_0058eab0_owner::fn_0058eab0()
{
	tOptex::tGuard guard( &m_b8 );

	return m_118;
}

// Fills the two waiting lists with the ship entries of the class types 3 to 16 and with the fighter
// entries, the earliest year first.
// HYPOTHESIS: the class of the types' getter and of the year's getter, as in 0x0058c202.
// MATCH-ONLY: the casts name the folded getters, push_back and erase as claimed.
// FUNCTION: STARFLEETOP 0x0058ead3
void fn_0058d7fa_owner::fn_0058ead3()
{
	if( m_d0 != NULL )
	{
		std::vector< tSpecEntry >& ships = *(std::vector< tSpecEntry >*)( (fn_005cf073_owner*)m_d0 )->fn_005cf073();
		std::vector< tFighterSpecEntry >& fighters = (std::vector< tFighterSpecEntry >&)( (tMetaClientMapQueue*)m_d0 )->fn_0058c2e1();
		long year;

		fn_005717f7_vector waitingShips;
		if( !ships.empty() )
		{
			std::vector< tSpecEntry >::iterator ship;
			for( ship = ships.begin(); ship != ships.end(); ++ship )
			{
				if( ship->fn_00559cb4() > 2 && ship->fn_00559cb4() <= 16 )
				{
					year = ( (fn_0053434b_object*)ship )->fn_0053434b();
					break;
				}
			}
			for( ship = ships.begin(); ship != ships.end(); ++ship )
			{
				if( ship->fn_00559cb4() > 2 && ship->fn_00559cb4() <= 16 )
				{
					( (fn_00571a58_owner*)&waitingShips )->fn_00571a69( (int)&ship );
					if( ( (fn_0053434b_object*)ship )->fn_0053434b() < year )
					{
						year = ( (fn_0053434b_object*)ship )->fn_0053434b();
					}
				}
			}
		}
		while( !( (std::vector< void* >&)waitingShips ).empty() )
		{
			long next = year;
			std::vector< void* >::iterator i = ( (std::vector< void* >&)waitingShips ).begin();
			while( i != ( (std::vector< void* >&)waitingShips ).end() )
			{
				if( ( (fn_0053434b_object*)*i )->fn_0053434b() <= year )
				{
					( (fn_00571a58_owner*)&m_11c )->fn_00571a69( (int)i );
					i = ( (std::vector< void* >&)waitingShips ).erase( i );
				}
				else if( i != ( (std::vector< void* >&)waitingShips ).end() )
				{
					if( next == year )
					{
						next = ( (fn_0053434b_object*)*i )->fn_0053434b();
					}
					else if( ( (fn_0053434b_object*)*i )->fn_0053434b() < next )
					{
						next = ( (fn_0053434b_object*)*i )->fn_0053434b();
					}
					++i;
				}
			}
			year = next;
		}

		fn_005717f7_vector waitingFighters;
		if( !fighters.empty() )
		{
			year = fighters.begin()->field_40;
			for( std::vector< tFighterSpecEntry >::iterator fighter = fighters.begin(); fighter != fighters.end(); ++fighter )
			{
				( (fn_0058efb1_owner*)&waitingFighters )->fn_0058efb1( (int)&fighter );
				if( fighter->field_40 < year )
				{
					year = fighter->field_40;
				}
			}
		}
		while( !( (std::vector< void* >&)waitingFighters ).empty() )
		{
			long next = year;
			std::vector< void* >::iterator i = ( (std::vector< void* >&)waitingFighters ).begin();
			while( i != ( (std::vector< void* >&)waitingFighters ).end() )
			{
				if( ( (tFighterSpecEntry*)*i )->field_40 <= year )
				{
					( (fn_0058efb1_owner*)&m_12c )->fn_0058efb1( (int)i );
					i = ( (std::vector< void* >&)waitingFighters ).erase( i );
				}
				else if( i != ( (std::vector< void* >&)waitingFighters ).end() )
				{
					if( next == year )
					{
						next = ( (tFighterSpecEntry*)*i )->field_40;
					}
					else if( ( (tFighterSpecEntry*)*i )->field_40 < next )
					{
						next = ( (tFighterSpecEntry*)*i )->field_40;
					}
					++i;
				}
			}
			year = next;
		}
	}
}

// Moves the ship and fighter entries whose year has come from the waiting lists to the new ones.
// HYPOTHESIS: the lists hold pointers to tSpecEntry (year at +0x44) and tFighterSpecEntry (+0x40).
// MATCH-ONLY: the casts name the folded push_back and erase of the pointer vectors as claimed.
// FUNCTION: STARFLEETOP 0x0058ed28
void fn_0058eab0_owner::fn_0058ed28()
{
	tOptex::tGuard guard( &m_b8 );

	void** ship = m_11c.m_first;
	while( ship != m_11c.m_last )
	{
		long year = fn_005c7f5d( &m_e8 );
		if( ( (fn_0053434b_object*)*ship )->fn_0053434b() <= year )
		{
			( (fn_00571a58_owner*)&m_13c )->fn_00571a69( (int)ship );
			ship = ( (std::vector< void* >&)m_11c ).erase( ship );
		}
		else
		{
			++ship;
		}
	}

	void** fighter = m_12c.m_first;
	while( fighter != m_12c.m_last )
	{
		if( *(long*)( (char*)*fighter + 0x40 ) <= fn_005c7f5d( &m_e8 ) )
		{
			( (fn_0058efb1_owner*)&m_14c )->fn_0058efb1( (int)fighter );
			fighter = ( (std::vector< void* >&)m_12c ).erase( fighter );
		}
		else
		{
			++fighter;
		}
	}
}

#include "unsorted/fn_0058edf6_list.h"
// The class is in that header; empty lines keep the line numbers.










// HYPOTHESIS: the receiver is a library vector; 0x0058caac, claimed in unsorted/fn_0058C000.cpp, is its
// push_back, and the pointers name the values. The element's class is not recovered (see there).
class fn_0058caac_elem;
template<> void std::vector< fn_0058caac_elem * >::push_back( fn_0058caac_elem * const& _X );

#include "unsorted/fn_0058edf6_owner.h"
// The class is in that header; empty lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x0058edf6
void fn_0058edf6_owner::fn_0058edf6( std::vector< fn_0058caac_elem * > * a1 )
{
	tOptex::tGuard guard( &m_b8 );

	for( void ** it = m_13c.m_4; it != m_13c.m_8; ++it )
	{
		a1->push_back( *(fn_0058caac_elem * const *)*it );
	}
	m_13c.fn_005ff7ac();
}

#include "unsorted/fn_0058ee60_list.h"
// The class is in that header; empty lines keep the line numbers.










// HYPOTHESIS: the receiver is a library vector; 0x0058cb98, claimed in unsorted/fn_0058C000.cpp, is its
// push_back, and the pointers name the values. The element's class is not recovered (see there).
class fn_0058cb98_elem;
template<> void std::vector< fn_0058cb98_elem * >::push_back( fn_0058cb98_elem * const& _X );

#include "unsorted/fn_0058ee60_owner.h"
// The class is in that header; empty lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x0058ee60
void fn_0058ee60_owner::fn_0058ee60( std::vector< fn_0058cb98_elem * > * a1 )
{
	tOptex::tGuard guard( &m_b8 );

	for( void ** it = m_14c.m_4; it != m_14c.m_8; ++it )
	{
		a1->push_back( *(fn_0058cb98_elem * const *)*it );
	}
	m_14c.fn_005ff7ac();
}

#include "unsorted/fn_0058eeca_owner.h"
// The class is in that header; empty lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x0058eeca
int *fn_0058eeca_owner::fn_0058eeca()
{
	tOptex::tGuard guard( &m_b8 );

	return &m_15c;
}

#include "unsorted/fn_0058f576_insert.h"



// The game's out-of-line copy of the library's map::operator[] (<map>), here for wrapped objects by a number.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0058eeed
template<> tSingleAccessWrapper<tObject_005391b0> & std::map< int, tSingleAccessWrapper<tObject_005391b0>, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::operator[]( const int & _Kv )
{
	iterator _P = insert( value_type( _Kv, tSingleAccessWrapper<tObject_005391b0>() ) ).first;
	return ( *_P ).second;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
tSingleAccessWrapper<tObject_005391b0> & fn_0058eeed_use( std::map< int, tSingleAccessWrapper<tObject_005391b0>, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > > * objects, int key )
{
	return ( *objects )[ key ];
}

// HYPOTHESIS: the tree's key type is not known; a stand-in element stands for it (0x0058eff4 is its range erase).
#include "unsorted/fn_0058ef73_elem.h"









// FUNCTION: STARFLEETOP 0x0058ef73
template<> std::_Tree<fn_0058ef73_elem, fn_0058ef73_elem, std::set<fn_0058ef73_elem>::_Kfn, std::less<fn_0058ef73_elem>, std::allocator<fn_0058ef73_elem> >::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

#include "unsorted/fn_0058efab_owner.h"
// The class is in the header above; empty lines keep the line numbers.







// FUNCTION: STARFLEETOP 0x0058efab
char * fn_0058efab_owner::fn_0058efab()
{
	return m_0 + 0xc;
}

void fn_emit_0058ef73( fn_0058ef73_tree* tree ) { tree->~fn_0058ef73_tree(); }	// MATCH-ONLY: makes VC6 emit the destructor above out of line

// HYPOTHESIS: the wrapper's destructor is that of the SDK's tSingleAccessWrapper<tObject_005391b0>.
inline fn_0058efc2_wrapper::~fn_0058efc2_wrapper()
{
	((tSingleAccessWrapper<tObject_005391b0>*)this)->Delete();
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
// The class is in unsorted/fn_0058efb1_owner.h.

// FUNCTION: STARFLEETOP 0x0058efb1
int fn_0058efb1_owner::fn_0058efb1(int a1)
{
	return fn_0058f3a6(m_8, 1, a1);
}

// FUNCTION: STARFLEETOP 0x0058efc2
fn_0058efc2_value::~fn_0058efc2_value()
{
}

// The tree's range erase (0x0058eff4), which its destructor calls, is in unsorted/fn_0058ef73_elem.h.

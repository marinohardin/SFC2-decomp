// Unit:      Meta/Servers/Ship/ShipRelayS.cpp
// Functions: 0x0058e19a to 0x0058e19a, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include <map>
#include <vector>

#include "Common/Exceptions/Validate.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_0058d7fa_owner.h"
#include "unsorted/fn_0058efab_owner.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tShipYard.h"

// Inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is claimed in
// tClientCharacter.cpp.
// MATCH-ONLY: the original sets no unwind state before the guard's release; the SDK declares no
// throw().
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

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: the wrapped vector by a name of its own: named as the claim of the pointer's destructor
// (0x0042c75e) names it, VC6 would emit a second, different copy of that destructor here.
struct fn_0042c75e_value;

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer<fn_0042c75e_value, tSingleAccessWrapper<fn_0042c75e_value> >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// The find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
typedef std::map< long, float >::_Imp fn_0053aa7a_tree;
template<> fn_0053aa7a_tree::iterator fn_0053aa7a_tree::find( const long& _Kv );

// Hands the ship and the parameters to the race's ship yard; false when the race has none.
// HYPOTHESIS: the parameter types and the names of the last two.
// MATCH-ONLY: the exe folds the map's find, the iterator's operator*, the wrapper's Lock
// (0x0042c709) and the pointer's operator* (0x00604259); the casts name each by its one symbol.
// The copy of the parameters is written out for the same reason: its constructor (0x00557912) is
// claimed with an int that holds the source's address.
// FUNCTION: STARFLEETOP 0x0058e19a
bool fn_0058d7fa_owner::fn_0058e19a( long race, tShip& ship, tMetaSpecLoader::tCreateShipParams params )
{
	tOptex::tGuard guard( &field_b8 );

#line 220
	validate( ( race >= kFirstRace ) && ( race < kNumberOfRaces ) );
#line 76 "ShipRelayS.cpp"

	fn_0053aa7a_tree::iterator yard = ( (fn_0053aa7a_tree&)m_d4 ).find( race );
	if( yard != ( (fn_0053aa7a_tree&)m_d4 ).end() )
	{
		return ( (tShipYard&)*(tAccessPointer< int, int >&)( (tSingleAccessWrapper< fn_0042c75e_value >&)*( ( (fn_0058efab_owner&)yard ).fn_0058efab() + 4 ) ).Lock() )
			.fn_0058fe2b( ship, tMetaSpecLoader::tCreateShipParams( (int)&params ) );
	}

	return false;
}

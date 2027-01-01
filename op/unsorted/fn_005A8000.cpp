// Unit:      unsorted/fn_005A8000.cpp
// Functions: 0x005a8000 to 0x005a8285, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00402fe2_sstream.h"
#include <string>
#include <vector>

#include "Common/Settings.h"
#include "Common/Thread/Optex.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00571b81_vector.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// MATCH-ONLY: the SDK's inline tOptex::Leave with its body in view (the game's copy is 0x004297fa,
// claimed in tClientCharacter.cpp). 0x005a804a and 0x005a816f set no unwind state before the
// guard's release, so the compiler knew Leave cannot throw; here that takes the throw().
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

// HYPOTHESIS: returns -1; what the value stands for is not known.
// FUNCTION: STARFLEETOP 0x005a8000
int32 tEconomyRelayS::fn_005a8000()
{
	return -1;
}

// FUNCTION: STARFLEETOP 0x005a8004
int32 tEconomyRelayS::fn_005a8004()
{
	tOptex::tGuard guard( &field_b8 );

	return field_d0;
}

// HYPOTHESIS: the owner is unknown; the optex at +0xb8 guards the access below.
class fn_005a8027_owner
{
public:
	int fn_005a8027();

	char	pad00[0xb8];
	tOptex	m_b8;
	char	padcc[0x8];
	int	m_d4;
};

// FUNCTION: STARFLEETOP 0x005a8027
int fn_005a8027_owner::fn_005a8027()
{
	tOptex::tGuard guard( &m_b8 );

	return m_d4;
}

// MATCH-ONLY: the cast names 0x005a8027, claimed on a placeholder class.
// FUNCTION: STARFLEETOP 0x005a804a
float tEconomyRelayS::fn_005a804a()
{
	tOptex::tGuard guard( &field_b8 );

	float difficultyCost = 1.0f;
	float minimumBidFactor = 1.0f;

	std::stringstream key;
	key << "Economy/Cost/Difficulty/" << (long)( (fn_005a8027_owner*)this )->fn_005a8027();
	fn_005d481f()->GetValue( key.str(), &difficultyCost );
	fn_005d481f()->GetValue( "Economy/Auction/Ship/MinimumBidFactor", &minimumBidFactor );

	return difficultyCost * minimumBidFactor;
}

// MATCH-ONLY: calls the vector's copy constructor by the name its folded body is claimed under.
template<> inline std::vector< float >::vector( const std::vector< float >& _X )
{
	( (fn_00571b81_vector*)this )->fn_00571b81_vector::fn_00571b81_vector( (const fn_00571b81_vector&)_X );
}

// MATCH-ONLY: the local list is declared as fn_005717f7_vector for the name of its destructor
// (0x00571a7a); the casts name the library vector it stands for.
// FUNCTION: STARFLEETOP 0x005a816f
std::vector< float > tEconomyRelayS::fn_005a816f()
{
	tOptex::tGuard guard( &field_b8 );

	fn_005717f7_vector costs;
	fn_005d481f()->GetList( "Economy/Cost/Ship/ClassType", (std::vector< float >*)&costs, NULL );

	return (std::vector< float >&)costs;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005a826d
void fn_005a826d()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005a8279
void fn_005a8279()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005a8285
void fn_005a8285()
{
	atexit(fn_004bd431);
}

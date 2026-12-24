// Unit:      unsorted/fn_005B7000.cpp
// Functions: 0x005b74b8 to 0x005b7c89, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/tMetaMapHex.h"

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

#include <vector>
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tCampaignInfo.h"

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

// HYPOTHESIS: the owner is unknown; a tCampaignInfo behind a single-access wrapper at +0x5f4, guarded
// by the optex at +0x18, is assigned.
class fn_005b74b8_owner
{
public:
	void fn_005b74b8(const tCampaignInfo & a1);
	tSingleAccessWrapper< std::vector< int > >::iPtr fn_005b752d();

	char	pad00[0x18];
	tOptex	m_18;
	char	pad_18[0x5f4 - 0x18 - 0x14];
	tSingleAccessWrapper< std::vector< int > >	m_5f4;
};

// The exe folds the wrapper's Lock (0x0042c709) and the pointer's operator* (0x00604259); the calls
// name the instances those are claimed as.
// FUNCTION: STARFLEETOP 0x005b74b8
void fn_005b74b8_owner::fn_005b74b8(const tCampaignInfo & a1)
{
	tOptex::tGuard guard( &m_18 );
	(tCampaignInfo &)*(tAccessPointer< int, int > &)m_5f4.Lock() = a1;
}

// FUNCTION: STARFLEETOP 0x005b752d
tSingleAccessWrapper< std::vector< int > >::iPtr fn_005b74b8_owner::fn_005b752d()
{
	return m_5f4.Lock();
}

#include "unsorted/fn_005b76c9_class.h"

// FUNCTION: STARFLEETOP 0x005b75d2
void fn_005b76c9_class::fn_005b75d2( int32 a, int32 b )
{
	m_18.Enter();
	m_40 = a;
	m_44 = b;
	m_18.Leave();
}

// FUNCTION: STARFLEETOP 0x005b76c9
void fn_005b76c9_class::fn_005b76c9()
{
	tOptex::tGuard guard( &m_18 );

	m_2c = true;
	m_a8->vfunction7();
	m_5ec->vfunction1( 1000, 1000, m_5f0, 0 );
}

// HYPOTHESIS: the owner is unknown; the optex at +0x18 guards the bool at +0x2c.
class fn_005b7740_owner
{
public:
	bool fn_005b7740();

	char	pad00[0x18];
	tOptex	m_18;
	bool	m_2c;
};

// FUNCTION: STARFLEETOP 0x005b7740
bool fn_005b7740_owner::fn_005b7740()
{
	m_18.Enter();
	bool result = m_2c;
	m_18.Leave();
	return result;
}

#include "unsorted/fn_005b776b_owner.h"
// The class is in the header above; empty lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x005b776b
int *fn_005b776b_owner::fn_005b776b()
{
	tOptex::tGuard guard( &m_18 );

	return &m_d0;
}

// HYPOTHESIS: the owner is unknown; the optex at +0x18 guards the access below.
class fn_005b778b_owner
{
public:
	void fn_005b778b();

	char	pad00[0x18];
	tOptex	m_18;
};

// FUNCTION: STARFLEETOP 0x005b778b
void fn_005b778b_owner::fn_005b778b()
{
	tOptex::tGuard guard( &m_18 );
}

// HYPOTHESIS: the owner is unknown; a grid of tMetaMapHex in a vector at +0x30, rows of m_40 hexes, guarded by the optex at +0x18; returns the hex of a column and a row.
class fn_005b77ce_owner
{
public:
	tMetaMapHex fn_005b779f(const tHexPoint & point);
	tMetaMapHex fn_005b77ce(int col, int row);

	char	pad00[0x18];
	tOptex	m_18;
	char	pad2c[0x4];
	std::vector< tMetaMapHex >	m_30;
	int	m_40;
};

// FUNCTION: STARFLEETOP 0x005b779f
tMetaMapHex fn_005b77ce_owner::fn_005b779f(const tHexPoint & point)
{
	return fn_005b77ce( point.fn_0055f269(), point.fn_005e8f21() );
}

// FUNCTION: STARFLEETOP 0x005b77ce
tMetaMapHex fn_005b77ce_owner::fn_005b77ce(int col, int row)
{
	tOptex::tGuard guard( &m_18 );

	int index = col + m_40 * row;
	int count = (int)m_30.size();
	tMetaMapHex hex( false );
	if( index > -1 && index < count )
		hex = m_30[ index ];
	else
		hex = *m_30.begin();
	return hex;
}

#include "unsorted/fn_005b789c_owner.h"











// FUNCTION: STARFLEETOP 0x005b789c
int fn_005b789c_owner::fn_005b789c()
{
	tOptex::tGuard guard( &m_18 );

	return m_40;
}

#include "unsorted/fn_005b78b9_owner.h"











// FUNCTION: STARFLEETOP 0x005b78b9
int fn_005b78b9_owner::fn_005b78b9()
{
	tOptex::tGuard guard( &m_18 );

	return m_44;
}

// FUNCTION: STARFLEETOP 0x005b78d6
bool fn_005b76c9_class::fn_005b78d6( std::string name )
{
	tOptex::tGuard guard( &m_18 );

	m_48 = name;
	return true;
}

// Unit:      unsorted/fn_005DB000.cpp
// Functions: 0x005db0a9 to 0x005dbfc3, 23 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <algorithm>
#include <vector>

#include "Common/Log/LogStream.h"
#include "Common/Settings.h"
#include "Common/Thread/Optex.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/fn_0057a4ab_Ostream.h"
#include "unsorted/fn_005db2da_owner.h"
#include "unsorted/tCampaignInfo.h"
#include "unsorted/tClientSettings.h"
#include "unsorted/tServerListAquisition.h"

// HYPOTHESIS: free functions on one pointer; its type is unknown.
void fn_006cbb10( void* object );
void fn_006cb530( void* object );
struct fn_006cc070_owner;
int fn_006cc480( fn_006cc070_owner* owner );
int fn_006cb570( int a1, int a2 );
// HYPOTHESIS: the parameter types follow the one call in 0x005db155.
void fn_006cb930( void* object, int a2, int a3, int a4, int a5 );

tClientSettings* fn_006072a1();
// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// MATCH-ONLY: inline in the SDK, as in unsorted/fn_005DA7AE.cpp, for 0x005db0a9; the header cannot
// define it while unsorted/tClientCharacter.cpp claims its out-of-line copy (0x00429a18).
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The SDK's inline tOptex destructor, as in unsorted/fn_00461000.cpp. The original sets no unwind
// state before 0x005db0a9 calls it.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store.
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

// HYPOTHESIS: the owner and the types of the four arguments are unknown.
class fn_005db409_owner
{
public:
	void fn_005db409( int, int, int, int );
};

struct fn_006cc530_record;
unsigned long fn_006cc900( fn_006cc530_record* record );

// HYPOTHESIS: a wrapper whose first member is a server entry, followed by a campaign info
// (0x005db873 constructs the member at +4, 0x005db882 destroys it). It may be the class of
// the argument of 0x0046062e, which calls 0x005db919 beside this.
class fn_005db910_owner
{
public:
	fn_005db910_owner();
	~fn_005db910_owner();
	unsigned long fn_005db910();

	fn_006cc530_record*	m_00;
	tCampaignInfo	m_04;
};

// HYPOTHESIS: a vector element of 0x16c bytes, copied by the _Construct at 0x005dc089. It is the
// class above under a second name: 0x005db1d5 fills the vector with that class's default.
struct fn_005dc089_elem
{
	fn_005dc089_elem( const fn_005dc089_elem& source );
	// The class above's own assignment, which keeps the vector's erase out of line.
	fn_005dc089_elem& operator=( const fn_005dc089_elem& source )
	{
		(fn_005db910_owner&)*this = (const fn_005db910_owner&)source;
		return *this;
	}
	char field_00[0x16c];
};

// The library's functions for this element that are called out of line: _Construct (0x005dc089),
// unique (0x005dc040) and _Sort_0 (0x005dc123, the body of std::sort).
namespace std
{
template<> void _Construct( fn_005dc089_elem* _P, const fn_005dc089_elem& _V );
template<> fn_005dc089_elem* unique( fn_005dc089_elem* _F, fn_005dc089_elem* _L );
template<> void _Sort_0( fn_005dc089_elem* _F, fn_005dc089_elem* _L, fn_005dc089_elem* );
}

// The library's insert (0x005dbd12) and range erase (0x005dbfc3) for its vector, and the copy
// constructor and resize defined below.
template<> void std::vector< fn_005dc089_elem >::insert( fn_005dc089_elem* _P, unsigned int _M, const fn_005dc089_elem& _X );
template<> fn_005dc089_elem* std::vector< fn_005dc089_elem >::erase( fn_005dc089_elem* _F, fn_005dc089_elem* _L );
template<> std::vector< fn_005dc089_elem >::vector( const std::vector< fn_005dc089_elem >& _X );
template<> void std::vector< fn_005dc089_elem >::resize( size_type _N, const fn_005dc089_elem& _X );

// MATCH-ONLY: the vector's destructor is claimed on fn_00460c1d_class (0x00460c1d); 0x005db1d5
// calls it by that name.
template<> inline std::vector< fn_005dc089_elem >::~vector()
{
	((fn_00460c1d_class*)this)->~fn_00460c1d_class();
}

// FUNCTION: STARFLEETOP 0x005db0a9
tServerListAquisition::~tServerListAquisition()
{
	tOptex::tGuard guard( &m_40 );

	delete m_58;
	m_58 = 0;
	delete m_54;
	m_54 = 0;
	fn_006cb530( m_00 );
	fn_006cb530( m_04 );
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets an unwind state before the guard's
// release in 0x005db0a9 but none in 0x005db155 and 0x005db1d5: by then the compiler has compiled
// this body and knows that it cannot throw.
inline void tOptex::Leave()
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

// Empties the list and starts both queries again.
// FUNCTION: STARFLEETOP 0x005db155
void tServerListAquisition::fn_005db155()
{
	tOptex::tGuard guard( &m_40 );

	std::vector< fn_005dc089_elem >& servers = (std::vector< fn_005dc089_elem >&)m_08;
	servers.erase( servers.begin(), servers.end() );
	fn_006cc480( (fn_006cc070_owner*)m_04 );
	fn_006cc480( (fn_006cc070_owner*)m_00 );
	m_1c = false;
	m_1d = false;
	m_5c = 1;
	fn_006cb570( (int)m_00, 1 );
	fn_006cb930( m_04, 1, m_18, m_18, 1 );
}

// Returns a copy of the list, sorted and without duplicates. The casts name the callees by the
// classes they are claimed on.
// FUNCTION: STARFLEETOP 0x005db1d5
std::vector< fn_005dc089_elem > tServerListAquisition::fn_005db1d5()
{
	tOptex::tGuard guard( &m_40 );

	std::vector< fn_005dc089_elem > servers( (const std::vector< fn_005dc089_elem >&)m_08 );
	std::sort( servers.begin(), servers.end() );
	fn_005dc089_elem* last = std::unique( servers.begin(), servers.end() );
	servers.resize( last - servers.begin(), (const fn_005dc089_elem&)fn_005db910_owner() );
	(std::ostream&)((fn_0057a4ab_Ostream&)( nLog::info << "There are " )).fn_0057a4ab( servers.size() )
		<< " unique server infos" << nLog::report;
	return servers;
}

// FUNCTION: STARFLEETOP 0x005db2da
bool fn_005db2da_owner::fn_005db2da()
{
	m_40.Enter();
	bool result = true;
	if (m_5c != 1)
		result = false;
	m_40.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005db300
void tServerListAquisition::fn_005db300()
{
	tSettings* clientSettings = fn_006072a1();
	clientSettings->GetValue( "GameSpy/Connection/Port", &m_18 );

	tSettings* settings = fn_005d481f();
	settings->GetValue( "GameSpy/ServerInfo/GameName", &m_20 );
	settings->GetValue( "GameSpy/ServerInfo/EngineName", &m_30 );
}

// HYPOTHESIS: the argument is unread.
// FUNCTION: STARFLEETOP 0x005db4c7
void fn_005db2da_owner::fn_005db4c7( void* unused )
{
	m_40.Enter();
	fn_006cbb10( m_00 );
	fn_006cbb10( m_04 );
	m_40.Leave();
}

// HYPOTHESIS: the third argument is the object; the fourth and fifth are passed on.
// FUNCTION: STARFLEETOP 0x005db4f2
void fn_005db4f2( int a1, int a2, fn_005db409_owner* a3, int a4, int a5 )
{
	a3->fn_005db409( a1, a2, a4, a5 );
}

// FUNCTION: STARFLEETOP 0x005db50b
void fn_005db50b( int a1, int a2, fn_005db409_owner* a3, int a4, int a5 )
{
	a3->fn_005db409( a1, a2, a4, a5 );
}

// FUNCTION: STARFLEETOP 0x005db873
fn_005db910_owner::fn_005db910_owner()
{
}

// FUNCTION: STARFLEETOP 0x005db882
fn_005db910_owner::~fn_005db910_owner()
{
}

// HYPOTHESIS: returns the entry's address.
// FUNCTION: STARFLEETOP 0x005db910
unsigned long fn_005db910_owner::fn_005db910()
{
	return fn_006cc900( m_00 );
}

// MATCH-ONLY: the library's copy constructor of this vector, written out so that it has a
// definition to carry its address.
// FUNCTION: STARFLEETOP 0x005dbc24
template<>
std::vector< fn_005dc089_elem >::vector( const std::vector< fn_005dc089_elem >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void*)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
#pragma inline_depth(0)
void fn_005dbc24_use( const std::vector< fn_005dc089_elem >& v )
{
	std::vector< fn_005dc089_elem > copy( v );
}
#pragma inline_depth()

// The library's vector::resize for the same vector.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005dbc8f
template<> void std::vector< fn_005dc089_elem >::resize( size_type _N, const fn_005dc089_elem& _X )
{
	if (size() < _N)
		insert( end(), _N - size(), _X );
	else if (_N < size())
		erase( begin() + _N, end() );
}

// MATCH-ONLY: never called; makes VC6 emit the resize above out of line.
void fn_005dbc8f_use( std::vector< fn_005dc089_elem >* v, const fn_005dc089_elem& value )
{
	v->resize( 0, value );
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005dbd01_owner
{
public:
	int fn_005dbd01(int a1);
	int fn_005dbd12(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x005dbd01
int fn_005dbd01_owner::fn_005dbd01(int a1)
{
	return fn_005dbd12(m_8, 1, a1);
}

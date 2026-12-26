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
#include "unsorted/fn_0043bb7d_owner.h"
#include "unsorted/fn_00549df6_owner.h"
#include "unsorted/fn_0054a068_owner.h"
#include "unsorted/fn_0054a64b_owner.h"
#include "unsorted/fn_0054a658_owner.h"
#include "unsorted/fn_0054a672_owner.h"
#include "unsorted/fn_0057a4ab_Ostream.h"
#include "unsorted/fn_005db2da_owner.h"
#include "unsorted/nAsyncShipProcedures__tTradeInShip.h"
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

// HYPOTHESIS: tServerListAquisition (unsorted/tServerListAquisition.h) under the name the two
// callbacks below were claimed with; the layouts agree. The types of the four arguments are unknown.
class fn_005db409_owner
{
public:
	void fn_005db409( int, int, int, int );

	void*	m_00;
	void*	m_04;
	char	m_08[0x14];
	bool	m_1c;
	bool	m_1d;
	char	pad1e[0x22];
	tOptex	m_40;
	char	pad54[0x08];
	int		m_5c;
};

struct fn_006cc530_record;
unsigned long fn_006cc900( fn_006cc530_record* record );
struct fn_006cc0f0_server;
int fn_006cc910( fn_006cc0f0_server* server );
char* fn_006cc8f0( fn_006cc0f0_server* server );
char* fn_006cc920( fn_006cc0f0_server* server, char* key, char* fallback );
int fn_006cc9e0( fn_006cc0f0_server* server, char* key, int fallback );

#include "unsorted/fn_005db910_owner.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005dbd01_owner
{
public:
	int fn_005dbd01(int a1);
	int fn_005dbd12(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

#include "unsorted/fn_005dc089_elem.h"

void fn_005dc089( fn_005dc089_value* dest, const fn_005dc089_value& src );

// The library's functions for this element that are called out of line: _Construct (0x005dc089),
// unique (0x005dc040) and _Sort_0 (0x005dc123, the body of std::sort).
namespace std
{
template<> inline void _Construct( fn_005dc089_elem* _P, const fn_005dc089_elem& _V )
{
	fn_005dc089( (fn_005dc089_value*)_P, (const fn_005dc089_value&)_V );
}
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

// The callback of both queries. HYPOTHESIS: the first argument is the query, the second says what
// happened (1: its state changed, 2: it found a server) and the third is the server's entry.
// FUNCTION: STARFLEETOP 0x005db409
void fn_005db409_owner::fn_005db409( int a1, int a2, int a3, int )
{
	tOptex::tGuard guard( &m_40 );

	if( a2 == 2 )
	{
		((fn_005dbd01_owner*)m_08)->fn_005dbd01( (int)&fn_005db910_owner( (fn_006cc530_record*)a3 ) );
	}
	else if( a2 == 1 )
	{
		switch( fn_006cc900( (fn_006cc530_record*)a1 ) )
		{
		case 1:
			m_5c = 1;
			break;
		case 2:
			m_5c = 1;
			break;
		case 3:
			m_5c = 1;
			break;
		case 0:
			if( (void*)a1 == m_00 )
				m_1c = true;
			else if( (void*)a1 == m_04 )
				m_1d = true;
			if( m_1d && m_1c )
				m_5c = 0;
			break;
		}
	}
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

// Fills the campaign info from the server's keys. The casts name the callees by the classes they
// are claimed on; 0x005d0311 is an empty function that several classes share.
// FUNCTION: STARFLEETOP 0x005db524
fn_005db910_owner::fn_005db910_owner( fn_006cc530_record* const& record )
	: m_00( record )
{
	m_04.fn_00549e03( fn_005db88a() );
	m_04.fn_00549e1a( std::string( fn_006cc920( (fn_006cc0f0_server*)m_00, "mapname", "" ) ) );
	m_04.fn_00549f3a( std::string( fn_006cc920( (fn_006cc0f0_server*)m_00, "gametype", "" ) ) );
	((nAsyncShipProcedures::tTradeInShip*)&m_04)->fn_005d0311( (const nDataStore::tBuffer*)&std::string( fn_006cc920( (fn_006cc0f0_server*)m_00, "gamemode", "" ) ) );
	m_04.fn_00549f51( std::string( fn_006cc920( (fn_006cc0f0_server*)m_00, "racelist", "" ) ) );
	m_04.fn_0054a04e( std::string( fn_006cc920( (fn_006cc0f0_server*)m_00, "password", "" ) ) );
	((nAsyncShipProcedures::tTradeInShip*)&m_04)->fn_005d0311( (const nDataStore::tBuffer*)&std::string( "" ) );
	((fn_0043bb7d_owner*)&m_04)->fn_0043bb7d( fn_006cc9e0( (fn_006cc0f0_server*)m_00, "numloggedonplayers", 0 ) );
	((fn_0054a64b_owner*)&m_04)->fn_0054a64b( fn_006cc9e0( (fn_006cc0f0_server*)m_00, "maxnumloggedonplayers", 0 ) );
	((fn_0054a068_owner*)&m_04)->fn_0054a068( fn_006cc9e0( (fn_006cc0f0_server*)m_00, "numplayers", 0 ) );
	((fn_00549df6_owner*)&m_04)->fn_00549df6( fn_006cc9e0( (fn_006cc0f0_server*)m_00, "maxnumplayers", 0 ) );
	((fn_0054a658_owner*)&m_04)->fn_0054a658( std::string( fn_006cc920( (fn_006cc0f0_server*)m_00, "serverver", "" ) ) );
	((fn_0054a672_owner*)&m_04)->fn_0054a672( std::string( fn_006cc920( (fn_006cc0f0_server*)m_00, "validclientver", "" ) ) );
}

// FUNCTION: STARFLEETOP 0x005db873
fn_005db910_owner::fn_005db910_owner()
{
}

// FUNCTION: STARFLEETOP 0x005db882
fn_005db910_owner::~fn_005db910_owner()
{
}

// FUNCTION: STARFLEETOP 0x005db88a
std::string fn_005db910_owner::fn_005db88a()
{
	return fn_006cc920( (fn_006cc0f0_server*)m_00, "hostname", "No name for server" );
}

// FUNCTION: STARFLEETOP 0x005db8d3
std::string fn_005db910_owner::fn_005db8d3()
{
	return fn_006cc8f0( (fn_006cc0f0_server*)m_00 );
}

// HYPOTHESIS: returns the entry's address.
// FUNCTION: STARFLEETOP 0x005db910
unsigned long fn_005db910_owner::fn_005db910()
{
	return fn_006cc900( m_00 );
}

// FUNCTION: STARFLEETOP 0x005db919
unsigned long fn_005db910_owner::fn_005db919()
{
	return fn_006cc910( (fn_006cc0f0_server*)m_00 );
}

// FUNCTION: STARFLEETOP 0x005db922
bool fn_005db910_owner::fn_005db922( fn_005db910_owner& other )
{
	if( fn_005db88a() == other.fn_005db88a()
		&& fn_005db8d3() == other.fn_005db8d3()
		&& fn_005db910() == other.fn_005db910()
		&& fn_005db919() == other.fn_005db919()
		&& m_04.fn_0054a075( *other.fn_0060a827() ) )
	{
		return true;
	}
	return false;
}

// Orders two servers by name, by the next text, by the two numbers, then by the campaign info.
// FUNCTION: STARFLEETOP 0x005dba35
bool fn_005db910_owner::fn_005dba35( fn_005db910_owner& other )
{
	if( fn_005db88a() != other.fn_005db88a() )
	{
		if( fn_005db88a() < other.fn_005db88a() )
			return true;
		return false;
	}
	if( fn_005db8d3() != other.fn_005db8d3() )
	{
		if( fn_005db8d3() < other.fn_005db8d3() )
			return true;
		return false;
	}
	if( fn_005db910() != other.fn_005db910() )
	{
		if( fn_005db910() < other.fn_005db910() )
			return true;
		return false;
	}
	if( fn_005db919() != other.fn_005db919() )
	{
		if( fn_005db919() < other.fn_005db919() )
			return true;
		return false;
	}
	if( !m_04.fn_0054a075( *other.fn_0060a827() ) )
	{
		if( m_04.fn_0054a27f( *other.fn_0060a827() ) )
			return true;
		return false;
	}
	return false;
}

// MATCH-ONLY: the library's copy constructor of this vector,written out so that it has a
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

// FUNCTION: STARFLEETOP 0x005dbd01
int fn_005dbd01_owner::fn_005dbd01(int a1)
{
	return fn_005dbd12(m_8, 1, a1);
}

// The library's vector::insert( iterator, size_type, const T& ), which the push_back above calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005dbd12
template<> void std::vector< fn_005dc089_elem >::insert( fn_005dc089_elem* _P, unsigned int _M, const fn_005dc089_elem& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		std::fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		std::copy_backward( _P, _Last - _M, _Last );
		std::fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// The library's range erase for the same vector.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005dbfc3
template<> fn_005dc089_elem* std::vector< fn_005dc089_elem >::erase( fn_005dc089_elem* _F, fn_005dc089_elem* _L )
{
	iterator _S = std::copy( _L, end(), _F );
	_Destroy( _S, end() );
	_Last = _S;
	return (_F);
}

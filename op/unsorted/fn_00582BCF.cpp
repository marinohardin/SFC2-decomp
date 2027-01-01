// Unit:      unsorted/fn_00582BCF.cpp
// Functions: 0x00582bcf to 0x00582dfd, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The class is in unsorted/tMissionMatcherCtlrS.h; empty lines keep the line numbers.
#include "unsorted/tMissionMatcherCtlrS.h"








// FUNCTION: STARFLEETOP 0x00582bcf
void tMissionMatcherCtlrS::fn_00582bcf()
{
	tOptex::tGuard guard( &field_08 );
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

#include "Common/Log/LogStream.h"
#include "unsorted/fn_00585ccc_owner.h"

// MATCH-ONLY: the cast names the class the settings' string getter is claimed on.
// FUNCTION: STARFLEETOP 0x00582be3
void tMissionMatcherCtlrS::fn_00582be3(int param_1, tMissionMatcherRelayS* relay)
{
	tOptex::tGuard guard( &field_08 );
	field_1e0 = (int)relay;
	std::string unused;
	field_1c.fn_00583c5c();
	fn_00582dfd( ( (fn_00585ccc_owner&)field_1c ).fn_00585ccc() );
	switch( param_1 )
	{
	default:
		nLog::error << "Undefined Startup Mode requested for the MissionMatcherCtlrS::Init() setting mode to fSimState = eManyCharacter." << nLog::report;
	case 2:
		field_1dc = 2;
		break;
	case 1:
		field_1dc = 1;
		break;
	case 0:
		field_1dc = 0;
		break;
	}
	nLog::info << "Mission Matcher Ctrl Initialized" << nLog::report;
}

#include "unsorted/fn_00582ccb_owner.h"
// The class is in unsorted/fn_00582ccb_owner.h; empty lines keep the line numbers.





#include "unsorted/tAccessPointer_0060422e.h"
// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol.
template<> inline void tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::Done()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// The exe folds the wrapper's Lock (0x0042c709) and the pointer's operator* (0x00604259); the calls
// name the instances those are claimed as.
// FUNCTION: STARFLEETOP 0x00582ccb
void fn_00582ccb_owner::fn_00582ccb(const tCampaignInfo & a1)
{
	tOptex::tGuard guard( &m_08 );
	(tCampaignInfo &)*(tAccessPointer< int, int > &)m_224.Lock() = a1;
}

// FUNCTION: STARFLEETOP 0x00582d40
tSingleAccessWrapper< std::vector< int > >::iPtr fn_00582ccb_owner::fn_00582d40()
{
	return m_224.Lock();
}

#include "unsorted/tCurrentTime.h"

// The class is in unsorted/fn_00582dab_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_00582dab_owner.h"












// HYPOTHESIS: the setter of the clock position fn_00582dab returns.
// FUNCTION: STARFLEETOP 0x00582d5d
void fn_00582dab_owner::fn_00582d5d( tCurrentTime time )
{
	m_08.Enter();
	m_1f4 = time;
	m_08.Leave();
}

// FUNCTION: STARFLEETOP 0x00582dab
tCurrentTime fn_00582dab_owner::fn_00582dab()
{
	tOptex::tGuard guard( &m_08 );
	return m_1f4;
}

#include "unsorted/fn_00402fe2_sstream.h"
#include "unsorted/fn_00529d55_elem.h"

// The string inserter (unsorted/fn_00404000.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// Claimed in unsorted/fn_0042D000.cpp (0x0042d292).
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;

// MATCH-ONLY: the vector's one-element insert, claimed in unsorted/fn_00583000.cpp, by a name of its own: named as the library's, VC6 would emit second copies here.
struct fn_005832b9_owner { fn_0053d60f_arg* fn_005832b9( fn_0053d60f_arg* _P, const fn_0053d60f_arg& _X ); void push_back( const fn_0053d60f_arg& _X ) { fn_005832b9( ( (std::vector< fn_0053d60f_arg >*)this )->end(), _X ); } };

// The version a mission script is asked for and must answer with.
extern const float g_007b30dc;

// MATCH-ONLY: the SDK's operator-> of the access pointer. The original expands it but calls its
// guard's constructor (0x0042a0e4) and destructor (0x00429a18), which the compiler does past its
// eight levels of inline expansion, hence the forwarding calls (as in unsorted/fn_0060583C.cpp).
class fn_00582dfd_pointer : public tAccessPointer_0060422e
{
public:
	__forceinline tCampaignInfo* fn_access1()	{ return fn_access2(); }
	__forceinline tCampaignInfo* fn_access2()	{ return fn_access3(); }
	__forceinline tCampaignInfo* fn_access3()	{ return fn_access4(); }
	__forceinline tCampaignInfo* fn_access4()	{ return fn_access5(); }
	__forceinline tCampaignInfo* fn_access5()	{ return fn_access6(); }
	__forceinline tCampaignInfo* fn_access6()	{ return fn_access7(); }
	__forceinline tCampaignInfo* fn_access7()	{ return fn_access8(); }
	__forceinline tCampaignInfo* fn_access8()
	{
		tOptex::tGuard guard( &field_00 );
		return (tCampaignInfo*)field_14;
	}
};

// MATCH-ONLY: a copy of the record; its constructor (0x00529d55) and its destructor (0x00529e92)
// are claimed under two class names.
struct fn_00582dfd_record
{
	fn_00582dfd_record( const fn_0053d60f_arg& source ) { ( (fn_00529d55_elem*)this )->fn_00529d55_elem::fn_00529d55_elem( (const fn_00529d55_elem&)source ); }
	~fn_00582dfd_record() { ( (fn_00529e49_owner*)this )->fn_00529e49_owner::~fn_00529e49_owner(); }

	char field_00[sizeof( fn_0053d60f_arg )];
};

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the
// vector's push_back and the second stream's `vbase destructor' (0x00401fd2) are expanded, as in
// the original; what used that budget there is not recovered.
inline int fn_00582dfd_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// MATCH-ONLY: the first stream, inside eight classes that add nothing. Its `vbase destructor' stays a
// call in the original; here the calls above would have it expanded too, and past its eight levels
// of inline expansion the compiler leaves it a call (as with the guard in fn_00582dfd_pointer).
template< int tDepth > struct fn_00582dfd_stream
{
	__forceinline fn_00582dfd_stream() {}
	__forceinline ~fn_00582dfd_stream() {}

	fn_00582dfd_stream< tDepth - 1 > fStream;
};
template<> struct fn_00582dfd_stream< 0 >
{
	__forceinline fn_00582dfd_stream() {}
	__forceinline ~fn_00582dfd_stream() {}

	std::stringstream fStream;
};

// Loads the mission scripts of a folder and keeps the record of each one whose file the campaign
// lists.
// HYPOTHESIS: the meanings of the record's number at +0x44 (0 and 1 are taken) and of the campaign's
// strings at +0x98 (the script files).
// FUNCTION: STARFLEETOP 0x00582dfd
bool tMissionMatcherCtlrS::fn_00582dfd(std::string path)
{
	typedef const fn_0053d60f_arg* ( *tMissionSpecEntry )( float version );

	tOptex::tGuard guard( &field_08 );
	fn_00582dfd_stream< 7 > pattern;
	fn_00404e8a( (std::stringstream&)pattern, path ) << "*.scr";
	WIN32_FIND_DATAA found;
	HANDLE find = ::FindFirstFileA( ( (std::stringstream&)pattern ).str().c_str(), &found );
	if( find != INVALID_HANDLE_VALUE )
	{
		do
		{
			if( found.dwFileAttributes & ~FILE_ATTRIBUTE_DIRECTORY )
			{
				std::stringstream file;
				fn_00404e8a( file, path ) << found.cFileName;
				std::string fileName = file.str();
				HMODULE module = ::LoadLibraryA( fileName.c_str() );
				if( !module )
					continue;
				tMissionSpecEntry entry = (tMissionSpecEntry)::GetProcAddress( module, "MissionSpecEntry" );
				if( !entry )
					continue;
				const fn_0053d60f_arg* info = entry( g_007b30dc );
				if( !info || info->field_00 != g_007b30dc )
					continue;
				if( *(const int*)info->field_44 == 0 || *(const int*)info->field_44 == 1 )
				{
					tSingleAccessWrapper< std::vector< int > >::iPtr campaign = ( (tSingleAccessWrapper< std::vector< int > >&)field_224 ).Lock();
					std::string name( found.cFileName );
					for( std::vector< std::string >::iterator i = ( (fn_00582dfd_pointer&)campaign ).fn_access1()->m_98.begin(); i != ( (fn_00582dfd_pointer&)campaign ).fn_access1()->m_98.end(); ++i )
					{
						if( *i == name )
						{
							fn_00582dfd_record record( *info );
							( (fn_0053d60f_arg&)record ).field_04 = name;
							( (fn_005832b9_owner&)field_1e4 ).push_back( (const fn_0053d60f_arg&)record );
							break;
						}
					}
					( (tAccessPointer_0060422e&)campaign ).Done();
				}
				::FreeLibrary( module );
				fn_00582dfd_budget( (const int*)this ); fn_00582dfd_budget( (const int*)this ); fn_00582dfd_budget( (const int*)this ); fn_00582dfd_budget( (const int*)this );
				fn_00582dfd_budget( (const int*)this ); fn_00582dfd_budget( (const int*)this ); fn_00582dfd_budget( (const int*)this ); fn_00582dfd_budget( (const int*)this );
				fn_00582dfd_budget( (const int*)this ); fn_00582dfd_budget( (const int*)this ); fn_00582dfd_budget( (const int*)this ); fn_00582dfd_budget( (const int*)this );
			}
		} while( ::FindNextFileA( find, &found ) );
		::FindClose( find );
	}
	return true;
}

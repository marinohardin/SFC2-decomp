#include <sstream>
#include <string>

#include "Common/Log/LogStream.h"
#include "Common/Thread/Optex.h"
#include "unsorted/tCurrentTime.h"
#include "Tiger/tstring.h"
#include "unsorted/tVisObject.h"

void fn_0060d7c6();
bool fn_0046a62d( char* name );
void fn_004d353e( long arg1, long arg2 );
extern std::string g_00c394d0; // HYPOTHESIS: the control group name, defined in fn_005ED8E5.cpp
extern std::string g_00c394c0; // HYPOTHESIS: the control name, defined in fn_005ED8E5.cpp
extern std::string g_00c394b0; // HYPOTHESIS: the timer group name, defined in fn_005ED8E5.cpp
extern std::string g_00c39490; // HYPOTHESIS: the timer name, defined in fn_005ED8E5.cpp

// HYPOTHESIS: the class of the sub-object at +0x18 is not identified; 0x0045bd12 copies another one
// into it or reads one, going by its single pointer argument.
class fn_0045bd12_owner
{
public:
	void fn_0045bd12( const fn_0045bd12_owner* other );
};

#include "unsorted/fn_00534f60_owner.h"
// The declaration that stood here is in that header; the blank lines keep this unit's
// line numbers.




extern fn_00534f60_owner g_00c2f468;

// HYPOTHESIS: the class of the members below is not identified (no name or vftable is tied
// to them). It may be tMatchedMission, whose 0x005ee5d4 (hypothesised) follows in this page.
// Only the offsets they use are laid out; member names and types are not recovered. That the
// members from 0x005ee872 on belong to it rests on the optex and the offsets fitting.
class fn_005ee1f6_owner
{
public:
	bool fn_005ee15c( void* argument );
	bool fn_005ee1a9( void* argument );
	// HYPOTHESIS: the argument's type is not identified; only its sub-object at +0x18 is used.
	void fn_005ee800( void* argument, bool flag );
	void fn_005ee894();
	void fn_005ef111( int state );
	unsigned char fn_005ee1f6();
	std::string fn_005ee218();
	unsigned char fn_005ee289();
	long fn_005ee2ab();
	unsigned char* fn_005ee30a();
	void fn_005ee757();
	void fn_005ee7b7();
	unsigned char fn_005ee872();
	void fn_005eeca9( unsigned char value );
	unsigned char fn_005eecb6();
	void fn_005eed93();
	void fn_005eeda7();
	void fn_005eee39( long value );
	void fn_005eeee1( long value );
	void fn_005eef89();

	unsigned char	f_00[ 0x04 ];
	unsigned char	f_04;
	unsigned char	f_05;
	unsigned char	f_06[ 0x44 - 0x06 ];
	unsigned char	f_44;
	unsigned char	f_45[ 0x78 - 0x45 ];
	unsigned char	f_78[ 0x8c - 0x78 ];
	std::string		f_8c;
	unsigned char	f_9c[ 0xb4 - 0x9c ];
	unsigned char	f_b4[ 0x14c - 0xb4 ];
	std::string		f_14c;
	std::string		f_15c;
	std::string		f_16c;
	unsigned char	f_17c[ 0x198 - 0x17c ];
	unsigned char	f_198;
	tOptex			f_19c;
};

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in tClientCharacter.cpp. With the body in view the compiler knows Leave cannot throw, so
// the guard's release sets no unwind state first.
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
				::SetEvent( fEvent );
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

// FUNCTION: STARFLEETOP 0x005ee15c
bool fn_005ee1f6_owner::fn_005ee15c( void* argument )
{
	tOptex::tGuard guard( &f_19c );
	fn_005ee800( argument, true );
	return true;
}

// FUNCTION: STARFLEETOP 0x005ee1a9
bool fn_005ee1f6_owner::fn_005ee1a9( void* argument )
{
	tOptex::tGuard guard( &f_19c );
	fn_005ee800( argument, false );
	return true;
}

// FUNCTION: STARFLEETOP 0x005ee1f6
unsigned char fn_005ee1f6_owner::fn_005ee1f6()
{
	f_19c.Enter();
	unsigned char result = f_04;
	f_19c.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005ee218
std::string fn_005ee1f6_owner::fn_005ee218()
{
	tOptex::tGuard guard( &f_19c );
	return f_8c;
}

// FUNCTION: STARFLEETOP 0x005ee289
unsigned char fn_005ee1f6_owner::fn_005ee289()
{
	f_19c.Enter();
	unsigned char result = f_44;
	f_19c.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005ee2ab
long fn_005ee1f6_owner::fn_005ee2ab()
{
	tOptex::tGuard guard( &f_19c );
	// HYPOTHESIS: the type at +0x78 is not identified; the symbol table names its accessor
	// 0x0055f269 under tCurrentTime.
	tCurrentTime* time = reinterpret_cast<tCurrentTime*>( f_78 );
	return ( time->fn_0055f269() * time->fn_0055f269() ) % 5;
}

// FUNCTION: STARFLEETOP 0x005ee30a
unsigned char* fn_005ee1f6_owner::fn_005ee30a()
{
	f_19c.Enter();
	unsigned char* result = f_b4;
	f_19c.Leave();
	// MATCH-ONLY: two returns keep the address in a register across Leave (add esi, 0xb4); one
	// return recomputes it after the call. The original's real shape is not recovered.
	if ( result )
		return result;
	return result;
}

// HYPOTHESIS: a __stdcall free function, or a member that does not use this; the type of the
// object whose byte at +0x33 it clears is not identified.
// FUNCTION: STARFLEETOP 0x005ee4bf
void __stdcall fn_005ee4bf( unsigned char* object, bool clear )
{
	if ( object != 0 && clear )
	{
		object[ 0x33 ] = 0;
	}
}

// HYPOTHESIS: the log text names tMissionCtrlC::StartMultiplayerGame(), so this may be that
// member and the class here tMissionCtrlC.
// FUNCTION: STARFLEETOP 0x005ee757
void fn_005ee1f6_owner::fn_005ee757()
{
	tOptex::tGuard guard( &f_19c );
	fn_0060d7c6();
	nLog::info << "MNE: tMissionCtrlC::StartMultiplayerGame() -> To Briefing Screen" << nLog::report;
	fn_0046a62d( "RunCampaign" );
}

// FUNCTION: STARFLEETOP 0x005ee7b7
void fn_005ee1f6_owner::fn_005ee7b7()
{
	tOptex::tGuard guard( &f_19c );
	fn_0060d7c6();
	fn_0046a62d( "RunCampaign" );
}

// FUNCTION: STARFLEETOP 0x005ee800
void fn_005ee1f6_owner::fn_005ee800( void* argument, bool flag )
{
	tOptex::tGuard guard( &f_19c );
	f_04 = 1;
	reinterpret_cast<fn_0045bd12_owner*>( &f_06[ 0x18 - 0x06 ] )->fn_0045bd12(
		reinterpret_cast<fn_0045bd12_owner*>( static_cast<unsigned char*>( argument ) + 0x18 ) );
	g_00c2f468.fn_00534f60();
	f_05 = flag;
	fn_005ee894();
	fn_005ef111( 2 );
}

// FUNCTION: STARFLEETOP 0x005ee872
unsigned char fn_005ee1f6_owner::fn_005ee872()
{
	f_19c.Enter();
	unsigned char result = f_05;
	f_19c.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005eeca9
void fn_005ee1f6_owner::fn_005eeca9( unsigned char value )
{
	f_198 = value;
}

// FUNCTION: STARFLEETOP 0x005eecb6
unsigned char fn_005ee1f6_owner::fn_005eecb6()
{
	return f_198;
}

// FUNCTION: STARFLEETOP 0x005eed93
void fn_005ee1f6_owner::fn_005eed93()
{
	f_14c.erase();
}

// FUNCTION: STARFLEETOP 0x005eeda7
void fn_005ee1f6_owner::fn_005eeda7()
{
	tOptex::tGuard guard( &f_19c );
	// MATCH-ONLY: the claim at 0x004d353e is declared void; its result is reached through a cast.
	tVisObject* object = ( (tVisObject* (*)( long, long )) fn_004d353e )( (long) g_00c394d0.c_str(), (long) g_00c394c0.c_str() );
	if ( object )
	{
		object->vfunction24( tString( f_14c ) );
	}
}

// FUNCTION: STARFLEETOP 0x005eee39
void fn_005ee1f6_owner::fn_005eee39( long value )
{
	tOptex::tGuard guard( &f_19c );
	std::stringstream stream;
	stream << value;
	f_15c = stream.str();
}

// FUNCTION: STARFLEETOP 0x005eeee1
void fn_005ee1f6_owner::fn_005eeee1( long value )
{
	tOptex::tGuard guard( &f_19c );
	std::stringstream stream;
	stream << value;
	f_16c = stream.str();
}

// FUNCTION: STARFLEETOP 0x005eef89
void fn_005ee1f6_owner::fn_005eef89()
{
	tOptex::tGuard guard( &f_19c );
	// MATCH-ONLY: the claim at 0x004d353e is declared void; its result is reached through a cast.
	tVisObject* object = ( (tVisObject* (*)( long, long )) fn_004d353e )( (long) g_00c394b0.c_str(), (long) g_00c39490.c_str() );
	if ( object )
	{
		object->vfunction24( tString( f_15c ) );
	}
}

// Unit:      unsorted/fn_005ED8E5.cpp
// Functions: 0x005ed8e5 to 0x005edfc5, 25 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include <string>
#include "Common/Settings.h"
#include "unsorted/fn_005edda5_object.h"
#include "unsorted/fn_005ee1f6_owner.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tMissionRelayCreator.h"
#include "unsorted/tRelay.h"
#include "unsorted/tWinClock.h"

// HYPOTHESIS: returns the server settings; the name is not known.
tSettings *fn_005d481f();

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is 0x004296c8,
// claimed in tClientCharacter.cpp). 0x005edda5 sets no unwind state before the call, so the compiler
// knew it cannot throw; here that takes the throw().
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

// MATCH-ONLY: the SDK's inline guard destructor, which Optex.h only declares.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: a global std::string at 0x00c394f8; its name is not known.
// FUNCTION: STARFLEETOP 0x005ed918
// FUNCTION: STARFLEETOP 0x005ed8e5
std::string g_00c394f8 = "MissionRelayNameC";

// HYPOTHESIS: a global std::string at 0x00c394e8; its name is not known.
// FUNCTION: STARFLEETOP 0x005ed96e
// FUNCTION: STARFLEETOP 0x005ed93b
std::string g_00c394e8 = "MetaGameSession";

// HYPOTHESIS: a global std::string at 0x00c394d0; its name is not known.
// FUNCTION: STARFLEETOP 0x005ed9d4
// FUNCTION: STARFLEETOP 0x005ed9a1
std::string g_00c394d0 = "PreBriefingText";

// HYPOTHESIS: a global std::string at 0x00c394c0; its name is not known.
// FUNCTION: STARFLEETOP 0x005eda3a
// FUNCTION: STARFLEETOP 0x005eda07
std::string g_00c394c0 = "PreBriefingTextBox";

// HYPOTHESIS: a global std::string at 0x00c394b0; its name is not known.
// FUNCTION: STARFLEETOP 0x005edaa0
// FUNCTION: STARFLEETOP 0x005eda6d
std::string g_00c394b0 = "Briefing_Timer_A";

// HYPOTHESIS: a global std::string at 0x00c394a0; its name is not known.
// FUNCTION: STARFLEETOP 0x005edb06
// FUNCTION: STARFLEETOP 0x005edad3
std::string g_00c394a0 = "Briefing_Timer_B";

// HYPOTHESIS: a global std::string at 0x00c39490; its name is not known.
// FUNCTION: STARFLEETOP 0x005edb6c
// FUNCTION: STARFLEETOP 0x005edb39
std::string g_00c39490 = "CountdownTimerA";

// HYPOTHESIS: a global std::string at 0x00c39480; its name is not known.
// FUNCTION: STARFLEETOP 0x005edbd2
// FUNCTION: STARFLEETOP 0x005edb9f
std::string g_00c39480 = "CountdownTimerB";

// HYPOTHESIS: a global at 0x00c39478 whose constructor clears a byte at +0
// and a word at +4; its class, member types and name are not known.
class fn_005edc05_Object {
public:
    fn_005edc05_Object() : field_0(false), field_4(0) {}

    bool field_0;
    long field_4;
};

// FUNCTION: STARFLEETOP 0x005edc05
fn_005edc05_Object g_00c39478;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x005edc20 is not defined in a unit yet.
void fn_005edc20();

// FUNCTION: STARFLEETOP 0x005edc14
void fn_005edc14()
{
	atexit(fn_005edc20);
}

// HYPOTHESIS: the 0x1b0-byte object 0x005edca8 constructs; it is handed out as a tMatchedMission.
class fn_005edca8_class : public tMatchedMission
{
public:
	fn_005edca8_class();

	char field_134[0x1b0 - 0x134];
};

// HYPOTHESIS: g_00c39478, declared above by its fields, is the std::auto_ptr that owns the object.
// FUNCTION: STARFLEETOP 0x005edc3b
tMatchedMission *fn_005edc3b()
{
	if ( reinterpret_cast<std::auto_ptr<fn_005edca8_class> &>( g_00c39478 ).get() == 0 )
		reinterpret_cast<std::auto_ptr<fn_005edca8_class> &>( g_00c39478 ) = std::auto_ptr<fn_005edca8_class>( new fn_005edca8_class );
	return reinterpret_cast<std::auto_ptr<fn_005edca8_class> &>( g_00c39478 ).get();
}

// HYPOTHESIS: the object 0x005edc3b makes; that function names it fn_005edca8_class, a
// tMatchedMission, but the mission lies at +0x18 here, so it is no base.
// FUNCTION: STARFLEETOP 0x005edca8
fn_005edda5_object::fn_005edda5_object()
	: field_04( false ),
	field_17c( 0 ),
	field_188( 30000 ),
	field_18c( 30000 ),
	field_19c( fn_005d4c97()->DefaultThreadObjectUse() )
{
	field_00 = 0;
	field_190 = new tWinClock;
	field_194 = field_190->GetCurrentSystemTime();
	field_198 = false;
}

// FUNCTION: STARFLEETOP 0x005edda5
fn_005edda5_object::~fn_005edda5_object()
{
	tOptex::tGuard guard( &field_19c );
	if ( field_00 )
	{
		delete field_00;
		field_00 = 0;
	}
	if ( field_190 )
	{
		delete field_190;
		field_190 = 0;
	}
}

// HYPOTHESIS: the object 0x005edc3b returns holds the mission relay at +0 and its lock at +0x19c,
// past tMatchedMission's members.
// FUNCTION: STARFLEETOP 0x005ede6f
void tMatchedMission::fn_005ede6f()
{
	tOptex::tGuard guard( reinterpret_cast<tOptex*>( reinterpret_cast<char*>( this ) + 0x19c ) );
	{
		tMissionRelayCreator creator( this );
		*reinterpret_cast<tRelay**>( this ) = static_cast<tRelay*>( creator.vfunction2() );
	}
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005eded0
void tMatchedMission::fn_005eded0()
{
	tOptex::tGuard guard( reinterpret_cast<tOptex*>( reinterpret_cast<char*>( this ) + 0x19c ) );
	tRelay*& relay = *reinterpret_cast<tRelay**>( this );
	if ( relay )
	{
		delete relay;
		relay = 0;
	}
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005edf1d
void fn_005ee1f6_owner::fn_005edf1d()
{
	tOptex::tGuard guard( &f_19c );
	if ( !f_04 )
	{
		guard.Leave();
		return;
	}
	long value;
	fn_005d481f()->GetValue( "ServerSetup/Settings/SinglePlayer", &value );
	if ( value == 0 )
		fn_005ee757();
	else
		fn_005ee7b7();
	guard.Leave();
}

#include "unsorted/fn_0052db22_owner.h"
#include "unsorted/fn_0053cf1f_owner.h"
#include "unsorted/fn_005f0775_owner.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMissionCompleteResults.h"
#include "unsorted/tMissionRelayC.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tTeamMissionCompleteResults.h"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the range erase is written out in unsorted/fn_0053CD72.cpp (0x0053cf30).
template<> std::vector< tObject_0053d20b >::iterator std::vector< tObject_0053d20b >::erase( iterator first, iterator last );

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_005C68CE.cpp does.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Restated as in unsorted/fn_005EE000.cpp:
// 0x005edfc5 sets no unwind state before the guard's release, so the compiler knew Leave cannot
// throw.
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

// HYPOTHESIS: takes no argument; its result is not used here.
void fn_0052c643();

// HYPOTHESIS: puts a result for every team of the mission into the relay's results, with what the
// global object at 0x0096ed60 recorded for the team (its first member, a vector), and has the relay
// send them; the flag says that a record has its last byte set and the one before it clear.
// MATCH-ONLY: the casts reach the classes the callees are claimed on.
// FUNCTION: STARFLEETOP 0x005edfc5
void tMatchedMission::fn_005edfc5()
{
	fn_005edda5_object* self = reinterpret_cast<fn_005edda5_object*>( this );
	tOptex::tGuard guard( &self->field_19c );
	{
		tSingleAccessWrapper< std::vector< int > >::iPtr results = ( (fn_005f0775_owner*)self->field_00 )->fn_005f0775();
		bool flag = false;
		( (tMissionCompleteResults&)*(tAccessPointer< int, int >&)results ).m_20.clear();

		tTeamMissionCompleteResults result;
		for( std::vector< tPlayingTeamInfo >::iterator team = self->field_18.field_9c.begin(); team != self->field_18.field_9c.end(); ++team )
		{
			result.field_0x20 = team->field_0x3c;
			result.field_0xc = team->field_0x28;
			result.field_0x10 = team->field_0x2c;

			bool found = false;
			fn_0052db22_owner& records = (fn_0052db22_owner&)gObject_0096ed60;
			fn_0052db22_elem* record;
			for( record = records.m_4; record != records.m_8; ++record )
			{
				if( record->m_00 == result.field_0xc )
				{
					found = true;
					break;
				}
			}
			fn_0052c643();
			if( found )
			{
				result.field_0x30 = record->m_04;
				result.field_0x34 = record->m_08;
				result.field_0x38 = record->m_0c;
				result.field_0x4c = record->m_10;
				result.field_0x3c = record->m_14;
				result.field_0x50 = record->m_24;
				result.field_0x54 = record->m_28;
				if( record->m_2d && !record->m_2c )
					flag = true;
			}
			( (fn_0053cf1f_owner&)( (tMissionCompleteResults&)*(tAccessPointer< int, int >&)results ).m_20 ).fn_0053cf1f( (int)&result );
		}
		( (tAccessPointer_0060422e&)results ).Done();
		self->field_04 = false;
		( (tMissionRelayC*)self->field_00 )->fn_005f04b2( flag );
	}
}

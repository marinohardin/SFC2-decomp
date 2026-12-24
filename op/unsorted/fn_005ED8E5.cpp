// Unit:      unsorted/fn_005ED8E5.cpp
// Functions: 0x005ed8e5 to 0x005edfc5, 25 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include <string>
#include "unsorted/tMatchedMission.h"
#include "unsorted/tMissionRelayCreator.h"
#include "unsorted/tRelay.h"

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

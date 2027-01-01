//	fn_00478000.cpp: functions by 4 KB page, 0x0047835f to 0x00478f66.
// Evidence:  page (original file unknown)

#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include <map>
#include <string>
#include "unsorted/fn_00406003_append.h"
#include <time.h>
#include "unsorted/fn_004d290d_object.h"

#include "unsorted/tState_CampaignSelector.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tState_PersonalCampaignSetup.h"
#include "unsorted/fn_00478db4_owner.h"

void fn_00460175();

namespace tState_Namespace_CampaignSelector
{

// FUNCTION: STARFLEETOP 0x0047835f
void tState_CampaignSelector::vfunction15(c_0046aa10_message *param_1)
{
	switch (param_1->m_04)
	{
	case 0x103:
		param_1->id = 0x102;
		break;
	}
}

}

// HYPOTHESIS: seven pairs of a control name and its group, then the name "CharacterName".
extern const char *g_008496a8[];
extern const char *g_008496e0[];
// "RaceInfoText", an array in the read-only data directly before this state's vtable (0x0079f484);
// the string literals are in the writable data.
extern const char g_0079f470[];

namespace tState_Namespace_Race
{

// FUNCTION: STARFLEETOP 0x00478375
void tState_PersonalCampaignSetup::fn_00478375()
{
	for (const char **p = g_008496a8; (int)p < (int)(g_008496a8 + 14); p += 2)
		fn_004d35e3( p[0], p[1], 0 );

	fn_004d35ac( new tValueI<tString>, "VersionString" );

	// HYPOTHESIS: slot 5 returns a tString by reference (the original hands its result straight to
	// tString::operator=); the shared header still declares it const char *.
	field_20 = *(const tString *)gObject_0092deb4->vfunction5();
	fn_004d35ac( &field_20, g_008496e0[0] );
	fn_004d35ac( &field_a0, "RacePortrait" );
	fn_004d35ac( &field_a0, "RaceLogo" );
	fn_004d35ac( new tValueI<tString>, g_0079f470 );
}

// HYPOTHESIS: unbinds what 0x00478375 binds; it reads no `this`, so it is written as a free
// function.
void fn_00478485();

// FUNCTION: STARFLEETOP 0x00478485
void fn_00478485()
{
	for (int i = 0; i < 7; i++)
		fn_004d35fa( g_008496a8[i * 2 + 1] );

	delete fn_004d35bf( "VersionString", false );

	for (int j = 0; j < 3; j++)
		fn_004d35bf( g_008496e0[j], false );

	fn_004d35bf( "RaceLogo", false );
	fn_004d35bf( "RacePortrait", false );
	delete fn_004d35bf( g_0079f470, false );
}

}

// FUNCTION: STARFLEETOP 0x00478507
bool fn_00478db4_owner::fn_00478507()
{
	c_0046aa10_message msg;
	while ( fn_0046aa10( &msg ) )
	{
		if ( msg.id == 0x10007 )
		{
			m_13c = 0;
			fn_00479149();
			// MATCH-ONLY: 0x00460175 reads no `this`, but the original passes it in ecx.
			( (void (__fastcall *)( void * ))::fn_00460175 )( this );
			return true;
		}
	}
	return false;
}

#include "unsorted/tValueBase.h"
#include "unsorted/fn_0047da06_slots.h"
#include "unsorted/fn_0047da06_elem.h"

extern fn_0047da06_elem * g_00898c24;
extern int g_008496ec[];
void fn_004be81f(int arg);

// HYPOTHESIS: the owner is unknown; the value and the number after it are laid out as in
// 0x0047da06.
class fn_004785e4_owner
{
public:
	void fn_004785e4(int a1);

	char	pad00[0xa0];
	tValue<int>	m_a0;
	int	m_bc;
};

// The tree of a std::map<long, long>; its find is defined with 0x0047936e.
typedef std::map<long, long>::_Imp fn_004793a8_tree;
template<> fn_004793a8_tree::iterator fn_004793a8_tree::find( const long& _Kv );

namespace tState_Namespace_Race
{

// Steps to the next race (1 to 18) that field_c0 holds, forwards or backwards; zero keeps the
// current one when it is there.
// FUNCTION: STARFLEETOP 0x00478559
int tState_PersonalCampaignSetup::fn_00478559(int param_1)
{
	int count = 18;
	int race = field_a0.m18;
	int step;
	if (param_1 == 0)
		step = 1;
	else
	{
		step = param_1 < 0 ? -1 : 1;
		race += step;
	}
	for (; count != 0; count--)
	{
		if (race > 18)
			race = 1;
		if (race < 1)
			race = 18;
		std::map<long, long>::iterator it = ( (std::map<long, long> *)&field_c0 )->find(race - 1);
		if (it != ( (std::map<long, long> *)&field_c0 )->end())
		{
			( (fn_004785e4_owner *)this )->fn_004785e4(race - 1);
			fn_0047863f();
			break;
		}
		race += step;
	}
	return field_a0.m18;
}

}

// FUNCTION: STARFLEETOP 0x004785e4
void fn_004785e4_owner::fn_004785e4(int a1)
{
	m_a0 = a1 + 1;
	int & value = m_a0.m18;
	m_bc = value;
	int index = value - 1;
	reinterpret_cast<fn_0047da06_slots *>(gObject_0092deb4)->vfunction38(index);
	fn_004be81f(index);
	g_00898c24->vfunction9(g_008496ec[index]);
}

void fn_004cbd87( const char *spec, int index, tString &result );

extern char g_00844dd0[];
extern const char g_00843190[];
// HYPOTHESIS: for each race, the name of its group of strings.
extern const char *g_00849754[];

namespace tState_Namespace_Race
{

// FUNCTION: STARFLEETOP 0x0047863f
void tState_PersonalCampaignSetup::fn_0047863f()
{
	if (field_bc < 0 || field_bc != field_a0.m18)
	{
		tString text( g_00844dd0 );
		tString line;
		int race = field_a0.m18;
		int index = race - 1;
		int i;
		switch (index)
		{
		case 4:
			for (i = 0; i < 5; i++)
			{
				fn_004cbd87( g_00849754[4], i, line );
				text += line;
				text += g_00843190;
			}
			break;
		case 2:
		case 3:
		case 5:
			for (i = 0; i < 5; i++)
			{
				fn_004cbd87( g_00849754[index], i, line );
				text += line;
				text += g_00843190;
			}
			break;
		case 0:
		case 1:
		case 16:
			for (i = 0; i < 5; i++)
			{
				fn_004cbd87( g_00849754[index], i, line );
				text += line;
				text += g_00843190;
			}
			break;
		}
		fn_004d3179( g_0079f470, text );
	}
}

}

#include "Common/Thread/AccessPointer.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tCharacterLogOnCtlrC.h"

// MATCH-ONLY: the SDK's inline tOptex destructor restated with throw(), which Optex.h does not declare:
// 0x00478792 stores no exception state before the calls that destroy the access pointers' tOptex.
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

#include "unsorted/tAccessPointer_0060422e.h"
// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0052C000.cpp does.
template<> inline tAccessPointer<fn_0042a480_object, tSingleAccessWrapper<fn_0042a480_object> >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

extern tCharacterLogOnCtlrC *g_0090e00c;
extern char *g_0084974c;

namespace tState_Namespace_Race
{

// FUNCTION: STARFLEETOP 0x00478792
void tState_PersonalCampaignSetup::fn_00478792()
{
	if (field_13c == 0)
	{
		field_13c = 2;
		gObject_0090b730.fn_0060ca42( 5 );
		if (g_0090e00c == 0)
			g_0090e00c = new tCharacterLogOnCtlrC;

		tString name( field_20 );
		gObject_0092deb4->vfunction4( name );
		( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a5ad( name.mCharStr() );
		( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a5ff( gObject_0092deb4->vfunction39() );
		g_0090e00c->fn_005f0fcf( ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a99a(),
			( *gObject_0092deb4->fn_004d16b2() ).FUN_0042aa0b(), field_60.m18.mCharStr(),
			( *gObject_0092deb4->fn_004d16b2() ).FUN_0042aa2b(), field_178 );

		( (fn_00478db4_owner *)this )->fn_00478ec6(
			( (fn_00478db4_owner *)this )->fn_00478def( g_0084974c ), 120, true );
	}
}

}

// The object at 0x0090e008; empty lines keep the line numbers.
#include "unsorted/fn_0090e008_class.h"







#include "unsorted/fn_00478db4_owner.h"

























class c_005cf073_Object;
c_005cf073_Object *fn_004bdc4d();
const std::string &fn_004bdcb7();
const std::string &fn_004bdcbd();
const std::string &fn_004bdcc3();
const std::string &fn_004bdcc9();

// The getters at 0x004bdcb7 read no `this`, but the original passes the object in ecx.
typedef const std::string &(__fastcall *fn_004bdcb7_getter)( void * );

// Ends the log-on and shows the message that its result code selects.
// MATCH-ONLY: 0x00460175 and the four getters are claimed as free functions; the casts pass the
// object in ecx, as to a member.
// FUNCTION: STARFLEETOP 0x00478a9e
void fn_00478db4_owner::fn_00478a9e(int code)
{
	std::string text;
	( (void (__fastcall *)( void * ))::fn_00460175 )( this );
	switch (code)
	{
	default:
		fn_00479156( text.c_str(), ( (fn_004bdcb7_getter)fn_004bdcb7 )( fn_004bdc4d() ) );
		break;
	case 1:
		text = "The password you supplied is incorrect.";
		fn_00479156( text.c_str(), std::string( "" ) );
		break;
	case 2:
		text = "This server is currently full. Please try again later.";
		fn_00479156( text.c_str(), std::string( "" ) );
		break;
	case 5:
		fn_00479156( text.c_str(), ( (fn_004bdcb7_getter)fn_004bdcbd )( fn_004bdc4d() ) );
		break;
	case 6:
		fn_00479156( text.c_str(), ( (fn_004bdcb7_getter)fn_004bdcc3 )( fn_004bdc4d() ) );
		break;
	case 9:
		fn_00479156( text.c_str(), ( (fn_004bdcb7_getter)fn_004bdcc9 )( fn_004bdc4d() ) );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x00478db4
void fn_00478db4_owner::fn_00478db4()
{
	m_13c = 0;
	m_17c = false;
	if (g_0090e008 != 0)
	{
		m_13c = 4;
		g_0090e008->fn_005d46d3();
	}
	gObject_0090b730.fn_0060ca42(0);
}

// FUNCTION: STARFLEETOP 0x00478def
std::string fn_00478db4_owner::fn_00478def(const std::string &arg)
{
	m_144 = "";
	return fn_00478e2a(arg);
}

// FUNCTION: STARFLEETOP 0x00478e2a
std::string fn_00478db4_owner::fn_00478e2a(const std::string &arg)
{
	m_144 = m_144 + "\n" + arg;
	return m_144;
}

// HYPOTHESIS: a free function that takes a panel name and a rectangle, as for 0x004602b2;
// 0x00849740 holds a pointer to a panel name.
void fn_004d31ed(const char *arg, int a, int b, int width, int height);
extern char *g_00849740;

// FUNCTION: STARFLEETOP 0x00478ec6
void fn_00478db4_owner::fn_00478ec6(const std::string &text, int seconds, bool exit)
{
	m_154 = text;
	m_168 = time(0);
	m_178 = 0;
	m_170 = seconds;
	fn_00479149();
	fn_004d31ed(g_00849740, 0, 0, 0x280, 0x1e0);
	m_d4.fn_004d269b(g_00849740, "AcceptYesNo", false);
	m_d4.fn_004d269b(g_00849740, "ExitYesNo", exit);
	fn_00478f66();
}

#include "unsorted/fn_00402fe2_sstream.h"
#include "unsorted/fn_004d27fa_owner.h"
#include "unsorted/fn_005e89fd_layout.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)

// HYPOTHESIS: the text pieces of the countdown line; their contents are not recovered.
extern const char g_00844538[];
extern const char g_0083b8cc[];

// Shows the seconds left with the message, and returns them.
// HYPOTHESIS: the object 0x005e8f25 returns holds a std::string at +0x48.
// FUNCTION: STARFLEETOP 0x00478f66
double fn_00478db4_owner::fn_00478f66()
{
	double remaining = 0;
	if (m_170 != 0)
	{
		double elapsed = difftime(time(0), (time_t)m_168);
		remaining = m_170 - elapsed;
		if (remaining <= 0)
			remaining = 0;
		if (remaining == 0)
			fn_00479149();
		else
		{
			long &shown = m_178;
			int total = (int)remaining;
			if (total != shown)
			{
				shown = total;
				int minutes = total / 60;
				int seconds = total % 60;
				std::stringstream stream;
				fn_00404e8a( fn_00404e8a( stream, *(const std::string *)( ( (fn_005e89fd_layout *)g_0090e008 )->fn_005e8f25() + 0x48 ) )
					<< g_00843190 << minutes << g_00844538 << (seconds < 10 ? "0" : "") << seconds << g_0083b8cc, m_154 );
				( (fn_004d27fa_owner *)&m_d4 )->fn_004d288f( "BigYesNoMessage" )->fn_004d2573( stream.str() );
			}
		}
	}
	else
		( (fn_004d27fa_owner *)&m_d4 )->fn_004d288f( "BigYesNoMessage" )->fn_004d2573( m_154 );
	return remaining;
}

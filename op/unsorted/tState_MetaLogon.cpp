#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow and _Copy of basic_string are called, never emitted here
#include <string>
// The specialization 0x0046eb99, defined in unsorted/fn_0046E000.cpp, declared before the headers
// below use the class.
template <>
bool std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::_Grow( size_type _N, bool _Trim );

#include "unsorted/tValueBase.h"

// MATCH-ONLY: both constructors are inline in the original; unsorted/tValueBase.h declares them out
// of line for other units' sake. 0x0046d4d2 calls tValueI<tString>'s constructor (0x0043d2ef) only
// with both inline here.
inline tNotifier::tNotifier()
{
}

inline tValueBase::tValueBase()
{
}

#include "unsorted/tState_MetaLogon.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_005d5643_object.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_00402fe2_sstream.h"
#include <windows.h>
#include <string.h>
#include "unsorted/fn_004d27fa_owner.h"
#include "unsorted/fn_004d2420_holder.h"

void fn_0060c41e();

// FUNCTION: STARFLEETOP 0x0046d0b0
tState_MetaLogon::tState_MetaLogon()
	: field_188( 0 )
{
	fn_0060c41e();
}

extern char *g_008471e4;
extern char *g_0084724c;
extern char g_0084731c[];

// FUNCTION: STARFLEETOP 0x0046d1ac
// FUNCTION: STARFLEETOP 0x0046d1c8
tState_MetaLogon::~tState_MetaLogon()
{
}

// FUNCTION: STARFLEETOP 0x0046d2a4
char *tState_MetaLogon::vfunction13()
{
	return g_008471e4;
}

// FUNCTION: STARFLEETOP 0x0046d2aa
void tState_MetaLogon::fn_0046d2aa( const char *text )
{
	std::stringstream stream;
	stream << text << g_0084731c << field_28.mCharStr();
	field_28 = stream.str().c_str();
	fn_004d3179( g_0084724c, field_28 );
}

// FUNCTION: STARFLEETOP 0x0046d370
void tState_MetaLogon::vfunction1( const std::string& text )
{
	fn_0046d2aa( text.c_str() );
}

// HYPOTHESIS: the screen's name is a pointer global ("Need Patching"); the second global's type is not known.
extern char *g_00847250;
extern char g_00847228[];

// FUNCTION: STARFLEETOP 0x0046d38c
void tState_MetaLogon::fn_0046d38c()
{
	field_24 = 1;
	fn_004d34c5( 0x10002, 1 );
	fn_004d34c5( 0x10001, 1 );
	fn_004d31ed( g_00847250, 1, g_00847228, 0x280, 0x1e0 );
}

// FUNCTION: STARFLEETOP 0x0046d3c8
void tState_MetaLogon::fn_0046d3c8()
{
	field_24 = 0;
	fn_004d34c5( 0x10002, 0 );
	fn_004d34c5( 0x10001, 0 );
	fn_004d32c4( g_00847250 );
}

// HYPOTHESIS: the screen's name is a pointer global ("Big Yes No").
extern char *g_00847254;
extern char g_00847350[];

// Defined in unsorted/fn_004D2000.cpp; no header declares it.
bool __stdcall fn_004d269b( int a, int b, char c );

// MATCH-ONLY: the original loads the object's address into ecx before each call of 0x004d269b,
// which the free function's declaration alone does not do.
class fn_0046d3f3_screen
{
};

typedef bool (fn_0046d3f3_screen::*fn_0046d3f3_call)( int a, int b, char c );

inline fn_0046d3f3_call fn_0046d3f3_member()
{
	union
	{
		bool (__stdcall *free)( int, int, char );
		fn_0046d3f3_call member;
	} u;
	u.free = fn_004d269b;
	return u.member;
}

// FUNCTION: STARFLEETOP 0x0046d3f3
void tState_MetaLogon::fn_0046d3f3()
{
	fn_0046d468();
	fn_004d31ed( g_00847254, 0, 0, 0x280, 0x1e0 );
	fn_0046d3f3_screen *screen = (fn_0046d3f3_screen *)field_124;
	(screen->*fn_0046d3f3_member())( (int)g_00847254, (int)"AcceptYesNo", 1 );
	(screen->*fn_0046d3f3_member())( (int)g_00847254, (int)"ExitYesNo", 1 );
	((fn_004d27fa_owner *)field_124)->fn_004d288f( "BigYesNoMessage" )->fn_004d2521( g_00847350 );
	field_188 = 1;
}

// FUNCTION: STARFLEETOP 0x0046d468
void tState_MetaLogon::fn_0046d468()
{
	fn_004d32c4( g_00847254 );
	field_188 = 0;
}

// HYPOTHESIS: 0x0046a713 is defined in tGameState.cpp; its result is unused here.
char fn_0046a713();

// FUNCTION: STARFLEETOP 0x0046d480
void tState_MetaLogon::fn_0046d480()
{
	c_0046aa10_message msg;

	while (fn_0046aa10(&msg))
	{
		switch (msg.id)
		{
		case 0x10007:
			fn_0046d468();
			fn_0046a713();
			break;
		case 0x10008:
			fn_0046d468();
			break;
		}
	}
}

// HYPOTHESIS: a table of control names (every other word, up to 0x0084722c) and the names of the
// values, all unbound when the state ends.
extern const char *g_008471f4[];
extern char *g_00847240;
extern char *g_00847244;
extern char *g_00847248;

// HYPOTHESIS: the vector at +0x190 holds the names of the screens to leave, read as the
// library's vector of pointers, whose erase is 0x00603dee.
inline std::vector< void * > &fn_0046d9cf_names( fn_005717f7_vector &v )
{
	return *(std::vector< void * > *)&v;
}

#include "Common/Settings.h"
#include "unsorted/c_008cc580.h"
#include "unsorted/fn_0042d5ff_owner.h"
#include "unsorted/fn_004d2797_owner.h"
#include "unsorted/fn_0060b3f4_Object.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tShip.h"

// HYPOTHESIS: seven pairs of control names; g_008471f4 above is the second word of the first pair.
extern const char *g_008471f0[7][2];
extern c_008cc580 *g_008cc580;
extern fn_0042d5ff_owner g_008f5340;
extern char g_00c38458;		// "ASCIICharacterSet"
tSettings *fn_005d481f();

// The texts 0x0046d4d2 passes on, by address.
extern const char g_0079f258[];
extern const char g_008443b0[];
extern const char g_008443d0[];
extern const char g_0084452c[];
extern const char g_00845728[];
extern const char g_00847280[];
extern const char g_008475f8[];
extern const char g_0084761c[];
extern const char g_00847638[];
extern const char g_00847654[];
extern const char g_00847660[];
extern const char g_00847688[];
extern const char g_008476ac[];
extern const char g_008476b8[];
extern const char g_008476c0[];
extern const char g_0090e434[];

#include "unsorted/tAccessPointer_0060422e.h"
// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00478000.cpp does.
template<> inline tAccessPointer<fn_0042a480_object, tSingleAccessWrapper<fn_0042a480_object> >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// MATCH-ONLY: leaves no code. Its calls at the end of 0x0046d4d2 take shares of VC6's inline budget,
// so that tValueI<tString>'s constructor (0x0043d2ef) stays a call there, as in the original; what
// used that budget is not recovered.
inline int fn_0046d4d2_budget( const int *p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// FUNCTION: STARFLEETOP 0x0046d4d2
bool tState_MetaLogon::vfunction2()
{
	field_118 = 0;
	field_20 = 0;
	field_24 = 0;
	field_21 = 0;
	field_22 = 0;
	field_23 = 0;
	field_11c = 1;
	field_28 = tString();
	field_111 = 0;
	g_008f5340.fn_0042d5ff();
	for (int i = 0; i < 7; i++)
		fn_004d35e3( g_008471f0[i][0], g_008471f0[i][1], 0 );
	fn_004d35ac( &field_50, g_00847240 );
	fn_004d35ac( &field_90, g_00847244 );
	fn_004d35ac( &field_d0, g_00847248 );
	fn_004d35ac( new tValueI< tString >, g_0084724c );
	((fn_004d2797_owner *)(void *)&field_124)->fn_004d2797( 0x10008, g_0084452c, 0 );
	((fn_004d2797_owner *)(void *)&field_124)->fn_004d2797( 0x10007, g_008443d0, 0 );
	((fn_004d27fa_owner *)field_124)->fn_004d27fa( g_008443b0 );

	char text1[0x100];
	char text2[0x100];
	char text3[0x100];
	g_008cc580->fn_vtbl_20( g_008476c0, g_008476b8, 0, text1, sizeof( text1 ) );
	g_008cc580->fn_vtbl_20( g_008476c0, g_00847280, 0, text2, sizeof( text2 ) );
	g_008cc580->fn_vtbl_20( g_008476c0, g_008476ac, 0, text3, sizeof( text3 ) );
	field_50 = tString( text1 ) + g_0090e434;
	field_90 = tString( text2 ) + g_0090e434;
	field_d0 = tString( text3 ) + g_0090e434;

	if (!g_00c38458)
		fn_0046d2aa( g_00847688 );
	else
		fn_0046d2aa( g_00847660 );
	field_114 = (int)vfunction13();
	fn_004d31ed( vfunction13(), 1, g_00847228, 640, 480 );
	fn_004d3564( vfunction13(), g_0079f258, gObject_0092deb4->vfunction27() + 1 );
	field_110 = 0;
	fn_004d34c5( 0x10002, 1 );
	fn_004d34c5( 0x10001, 1 );
	gObject_0090b730.fn_0060ca42( 5 );
	fn_005d481f()->SelectProfile( g_00847654 );
	fn_0060b3f4()->fn_0060b47b();

	char name[0x100];
	g_008cc580->fn_vtbl_20( g_008476c0, g_00845728, 0, name, sizeof( name ) );
	if (strlen( name ) == 0)
		( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a480();
	else
		( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a4f7( name );
	( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a480();

	fn_005d5643()->fn_005d56b0( field_11c != 0, false );
	// The callee is the folded setter 0x005d58e4, claimed on tShip.
	((tShip *)fn_005d5643())->fn_005d58e4( (int)(tStatusAccess *)this );
	fn_005d5643()->fn_005d5984();
	if (field_11c)
	{
		if (!g_00c38458)
			fn_0046d2aa( g_00847638 );
		else
			fn_0046d2aa( g_0084761c );
	}
	fn_0046d2aa( g_008475f8 );
	fn_005d5643()->fn_005d5b53();
	field_21 = 1;
	fn_0046d3f3();
	fn_0046d4d2_budget( &field_11c );
	fn_0046d4d2_budget( &field_11c );
	fn_0046d4d2_budget( &field_11c );
	fn_0046d4d2_budget( &field_11c );
	return true;
}

// FUNCTION: STARFLEETOP 0x0046d9cf
bool tState_MetaLogon::vfunction4()
{
	fn_005d5643()->fn_005d586b();
	if (field_24)
		fn_0046d3c8();
	field_28 = tString();
	for (const char **p = g_008471f4; (int)p < (int)&g_008471f4[14]; p += 2)
		fn_004d35fa( *p );
	fn_004d32c4( vfunction13() );
	while (fn_0046d9cf_names( field_190 ).size())
	{
		fn_004d32c4( (const char *)fn_0046d9cf_names( field_190 ).back() );
		fn_0046d9cf_names( field_190 ).pop_back();
	}
	fn_004d35bf( g_00847240, false );
	fn_004d35bf( g_00847244, false );
	fn_004d35bf( g_00847248, false );
	delete fn_004d35bf( g_0084724c, false );
	fn_0046d9cf_names( field_190 ).erase( fn_0046d9cf_names( field_190 ).begin(), fn_0046d9cf_names( field_190 ).end() );
	return true;
}

// HYPOTHESIS: 0x0046db16 takes the program name to start.
bool fn_0046db16( char *name );

// FUNCTION: STARFLEETOP 0x0046daf2
void fn_0046daf2()
{
	char name[25] = "\"SFC2 Refit Utility.exe\"";

	fn_0046db16( name );
}

// FUNCTION: STARFLEETOP 0x0046db16
bool fn_0046db16( char *name )
{
	STARTUPINFOA si;
	PROCESS_INFORMATION pi;

	memset( &si, 0, sizeof( si ) );
	si.cb = sizeof( si );
	si.dwFlags = STARTF_USESHOWWINDOW;
	si.wShowWindow = SW_SHOWNORMAL;
	return CreateProcessA( 0, name, 0, 0, FALSE, 0x4000000, 0, 0, &si, &pi ) != 0;
}

#include "unsorted/fn_0046de63_Object.h"
// The class is in unsorted/fn_0046de63_Object.h; empty lines keep the line numbers.












#include "unsorted/fn_0046de28_object.h"
// The class is in that header; empty lines keep the line numbers.












// MATCH-ONLY: the SDK's inline tOptex destructor restated with throw(), which Optex.h does not declare:
// 0x0046db64 stores no exception state before the call that destroys the access pointer's tOptex.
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

// FUNCTION: STARFLEETOP 0x0046db64
void tState_MetaLogon::fn_0046db64()
{
	fn_004d34c5( 0x10002, 1 );
	fn_004d34c5( 0x10001, 1 );

	fn_0046de28_object product;
	product.fn_006d7fd0( std::string( "StarfleetCommand2" ) );

	tString text1( field_50 );
	( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a535( text1.mCharStr() );
	text1 = field_90;
	tString text2( field_d0 );
	fn_005d5643()->fn_005d58ee( ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a99a(), text1.mCharStr(),
		text2.mCharStr(), L"StarfleetCommand2", product, 1 );
	field_22 = 1;
}

// FUNCTION: STARFLEETOP 0x0046de28
fn_0046de28_object::~fn_0046de28_object()
{
	if( m10 )
		m10->fn_0046de63();
}

// FUNCTION: STARFLEETOP 0x0046de63
void fn_0046de63_Object::fn_0046de63()
{
	if( ::InterlockedDecrement( &fRefCount ) <= 0 )
	{
		delete this;
	}
}

#include "unsorted/fn_00402d77_Obj.h"

extern char g_00c38458;		// "ASCIICharacterSet"

// FUNCTION: STARFLEETOP 0x0046de82
bool tState_MetaLogon::fn_0046de82()
{
	int result = fn_005d5643()->fn_005d5823();

	if (field_118)
		return true;
	if (result == 100000)
		return false;
	field_118 = 1;

	if (result != 0)
	{
		if (fn_005d5643()->fn_005d5cbf())
		{
			if (!g_00c38458)
				((fn_00402d77_Obj *)&field_10)->fn_00402d77( std::string( "Failed to locate the directory servers. Please check your connection or talk to your system administrator.\n" ) );
			else
				((fn_00402d77_Obj *)&field_10)->fn_00402d77( std::string( "Konnte Server nicht finden. \334berpr\374fen Sie Ihre Verbindung.\n" ) );
		}
		if (fn_005d5643()->fn_005d5d03())
		{
			if (!g_00c38458)
				((fn_00402d77_Obj *)&field_10)->fn_00402d77( std::string( "A firewall has been detected or you are not online. You are unable to log in.\n" ) );
			else
				((fn_00402d77_Obj *)&field_10)->fn_00402d77( std::string( "A firewall has been detected or you are not online. You are unable to log in. [ German translation needed here ]\n" ) );
		}
		goto enable;
	}
	if (field_11c)
	{
		field_20 = fn_005d5643()->fn_005d5a6d();
		if (field_20)
		{
			if (!g_00c38458)
				fn_0046d2aa( "Your current version is out of date. You must upgrade to the latest version to continue.\n" );
			else
				fn_0046d2aa( "Ihre Version ist zu alt. Sie brauchen einen Upgrade um fortzufahren.\n" );
			fn_0046d38c();
		}
		else if (fn_005d5643()->fn_005d5ae0())
		{
			if (!g_00c38458)
				fn_0046d2aa( "Unable to connect to patch system.  Please try again later.\n" );
			else
				fn_0046d2aa( "[ German translation needed here ] Unable to connect to patch system.  Please try again later.\n" );
			fn_0046d38c();
		}
		else if (!g_00c38458)
		{
			std::stringstream stream;
			stream << "Your version is up to date.\n\n"
				<< "Please Logon using your GameSpy account.\n"
				<< "If you currently do not have a GameSpy account, feel free to sign up for one using the new account button.\n"
				<< "Ensure that you input your correct email address for the account name.\n";
			fn_0046d2aa( stream.str().c_str() );
			goto disable;
		}
		else
			fn_0046d2aa( "F\374r Deutschland ist noch nicht verf\374gbar.\n" );
		goto enable;
	}
disable:
	fn_004d34c5( 0x10002, 0 );
	fn_004d34c5( 0x10001, 0 );
	goto done;
enable:
	fn_004d34c5( 0x10002, 1 );
	fn_004d34c5( 0x10001, 1 );
done:
	return true;
}

#include "unsorted/fn_005da821_owner.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tPresence.h"

void fn_0046aa58();
void *__fastcall fn_00547a24( void *pObject );

extern const char g_0079f248[];		// "CC_A3_ExitGame"
extern const char g_0079f264[];		// "CampaignSelector"

// MATCH-ONLY: the original loads this into ecx before it calls 0x0046daf2, which is claimed as a
// free function; this makes a member of it, so that the call loads it. The class
// has no base, unlike the state: a pointer to a member of the state adjusts the object as well.
typedef void ( fn_0046d3f3_screen::*fn_0046e178_call )();

inline fn_0046e178_call fn_0046e178_member()
{
	union
	{
		void ( *free )();
		fn_0046e178_call member;
	} u;
	u.free = fn_0046daf2;
	return u.member;
}

// FUNCTION: STARFLEETOP 0x0046e178
void tState_MetaLogon::vfunction3()
{
	c_0046aa10_message msg;

	if (field_188)
		fn_0046d480();
	if (!fn_0046de82())
		return;

	if (field_21)
	{
		int result = fn_005d5643()->fn_005d5c7b();
		if (result != 100000)
		{
			field_21 = 0;
			// A switch, not an if: its scope gives the strings below stack slots of their own.
			switch (result)
			{
			case 0:
			{
				std::string systemMessage = fn_005d5643()->fn_005d5ee2();
				if (systemMessage.size())
				{
					std::stringstream stream;
					stream << "System Message:\n" << "----------------------------\n" << systemMessage.c_str() << "\n\n";
					fn_0046d2aa( stream.str().c_str() );
				}
				std::string gameMessage = fn_005d5643()->fn_005d5f4b();
				if (gameMessage.size())
				{
					std::stringstream stream;
					stream << "Game Message: \n" << "----------------------------\n" << gameMessage.c_str() << "\n\n";
					fn_0046d2aa( stream.str().c_str() );
				}
				break;
			}
			}
			for (std::vector< std::string >::iterator it = field_10.begin(); it != field_10.end(); ++it)
				fn_0046d2aa( it->c_str() );
		}
	}

	if (field_22)
	{
		int result = fn_005d5643()->fn_005d5c03();
		if (result != 100000)
		{
			field_22 = 0;
			switch (result)
			{
			case -1510:
				if (!g_00c38458)
					fn_0046d2aa( "CD key is invalid\n" );
				else
					fn_0046d2aa( "CD Schl\374ssel nicht g\374ltig\n" );
				break;
			case -1507:
				if (!g_00c38458)
					fn_0046d2aa( "Incorrect password\n" );
				else
					fn_0046d2aa( "Schl\374sselword nicht g\374ltig\n" );
				break;
			case -1506:
				if (!g_00c38458)
					fn_0046d2aa( "Unable to find specified acount.\n" );
				else
					fn_0046d2aa( "Username nicht g\374ltig\n" );
				break;
			case -1503:
				if (!g_00c38458)
					fn_0046d2aa( "CD key is already in use\n" );
				else
					fn_0046d2aa( "CD Schl\374ssel wird schon gebraucht\n" );
				break;
			case 0:
			{
				if (!g_00c38458)
					fn_0046d2aa( "Logon was a success.\n" );
				else
					fn_0046d2aa( "Logon gelungen.\n" );
				tString text( field_50 );
				text += g_0090e434;
				g_008cc580->fn_vtbl_24( g_008476c0, g_008476b8, text.mCharStr() );
				text = field_90;
				text += g_0090e434;
				g_008cc580->fn_vtbl_24( g_008476c0, "WONPassword", text.mCharStr() );
				text = field_d0;
				text += g_0090e434;
				g_008cc580->fn_vtbl_24( g_008476c0, "WONNickname", text.mCharStr() );
				fn_00469e0c( g_0079f264 );
				return;
			}
			default:
			{
				std::stringstream stream;
				if (!g_00c38458)
					stream << "Sorry, you were unable to logon! (";
				else
					stream << "Sie waren unerfolgreich beim Logon-Versuch (";
				stream << (long)result << ")\n";
				fn_0046d2aa( stream.str().c_str() );
				break;
			}
			}
			fn_004d34c5( 0x10002, 0 );
			fn_004d34c5( 0x10001, 0 );
		}
	}

	if (field_23 && ((fn_005da821_owner *)field_18c)->fn_005da7ae())
	{
		fn_004d34c5( 0x10002, 0 );
		fn_004d34c5( 0x10001, 0 );
		// The callee is a folded getter, here of the text at +0x54.
		if (((fn_005da821_owner *)field_18c)->fn_005da821())
			fn_0046d2aa( ((std::string *)fn_00547a24( field_18c ))->c_str() );
		else if (((fn_005da821_owner *)field_18c)->fn_005da7f7())
		{
			if (!g_00c38458)
				fn_0046d2aa( "Account successfully created!\n" );
			else
				fn_0046d2aa( "[Need German Translation]Account successfully created!\n" );
		}
		else
		{
			if (!g_00c38458)
				fn_0046d2aa( "Unable to create account; ensure email is correct. Ensure password is valid if unable to connect.\n" );
			else
				fn_0046d2aa( "[Need German Translation]Unable to create account; ensure email is correct. Ensure password is valid if unable to connect.\n" );
		}
		field_23 = 0;
		delete (fn_005da821_owner *)field_18c;
	}

	while (fn_0046aa10( &msg ))
	{
		if (field_111)
		{
			switch (msg.id)
			{
			case 0x10003:
				field_111 = 0;
				fn_004d32c4( g_0079f248 );
				break;
			case 0x10004:
			{
				static tObject_0040ce21 marker( "I gave up!" );
				fn_004d32c4( g_0079f248 );
				fn_00469e0c( "Upsell" );
				return;
			}
			}
		}
		else
		{
			switch (msg.id)
			{
			case 0x102:
				fn_004d31ed( g_0079f248, 0, 0, 640, 480 );
				field_111 = 1;
				break;
			case 0x10001:
			{
				if (!g_00c38458)
					fn_0046d2aa( "Attempting to create user acount...\n" );
				else
					fn_0046d2aa( "[Need German Translation]Attempting to create user acount...\n" );
				tString email( field_50 );
				tString password( field_90 );
				tString nickname( field_d0 );
				field_18c = new tPresence;
				((fn_005da821_owner *)field_18c)->fn_005da976( email.mCharStr(), password.mCharStr(), nickname.mCharStr() );
				field_23 = 1;
				fn_004d34c5( 0x10002, 1 );
				fn_004d34c5( 0x10001, 1 );
				break;
			}
			case 0x10002:
				if (!g_00c38458)
					fn_0046d2aa( "Logging on...\n" );
				else
					fn_0046d2aa( "Logge ein...\n" );
				fn_0046db64();
				break;
			case 0x10005:
				fn_0046d3c8();
				(((fn_0046d3f3_screen *)(void *)this)->*fn_0046e178_member())();
				vfunction4();
				gNetControl.fn_00431821();
				fn_0046aa58();
				break;
			case 0x10006:
				fn_0046d3c8();
				fn_0046a713();
				break;
			case 0x10000:
				fn_0060b3f4()->fn_0060b4c1();
				fn_0046a713();
				break;
			}
		}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0046eae7 _$E28

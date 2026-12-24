// Unit:      unsorted/fn_005D1941.cpp
// Functions: 0x005d1941 to 0x005d1ea0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Settings.h"
#include "Common/Thread/Optex.h"
#include "unsorted/tCampaignInfo.h"
#include "unsorted/tInfoCtlrS.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The class is in the header below; empty lines keep the line numbers.
#include "unsorted/fn_005d1941_owner.h"










// FUNCTION: STARFLEETOP 0x005d1941
void fn_005d1941_owner::fn_005d1941(const tCampaignInfo &a1)
{
	tOptex::tGuard guard( &m_198 );

	m_30 = a1;
	guard.Leave();
}

int fn_006ccb20(fn_006ccb20_record **out, char *host, int port, char *param_4, char *param_5, unsigned long param_6, unsigned long param_7, unsigned long param_8, unsigned long param_9, unsigned long param_10);
void fn_006cce80(fn_006ccb20_record *record);

// HYPOTHESIS: the four query callbacks handed to the reporting record; their signature is not
// recovered, only their addresses are used here.
void fn_005d2319(char *buffer, int length, void *context);
void fn_005d232b(char *buffer, int length, void *context);
void fn_005d233d(char *buffer, int length, void *context);
void fn_005d234f(char *buffer, int length, void *context);

// HYPOTHESIS: the class is tInfoCtlrS by its layout: the strings, the record at +0x2c, the optex at
// +0x198 and the pointers after it are where that class's destructor (0x005d1879) has them.
// FUNCTION: STARFLEETOP 0x005d198b
void tInfoCtlrS::fn_005d198b()
{
	tOptex::tGuard guard( &m198 );

	char key[7];
	key[0] = 'G';
	key[1] = 'j';
	key[2] = '2';
	key[3] = 'k';
	key[4] = '7';
	key[5] = 'A';
	key[6] = '\0';

	if( fn_006ccb20( &m2c, NULL, m24, (char*)m04.c_str(), key, (unsigned long)fn_005d2319,
		(unsigned long)fn_005d232b, (unsigned long)fn_005d233d, (unsigned long)fn_005d234f,
		(unsigned long)this ) == 0 )
	{
		m1ac->StartTimer( 50, 50, m1b0, 0 );
		m1b4->StartTimer( 1000, 1000, m1b8, 0 );
		fn_006cce80( m2c );
	}
	else
	{
		throw;
	}
	guard.Leave();
}

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// FUNCTION: STARFLEETOP 0x005d1a5e
void tInfoCtlrS::fn_005d1a5e()
{
	tOptex::tGuard guard( &m198 );

	tSettings* settings = fn_005d481f();
	settings->GetValue( "GameSpy/ServerInfo/GameName", &m04 );
	settings->GetValue( "GameSpy/ServerInfo/GameVersion", &m14 );
	settings->GetValue( "GameSpy/Connection/LocationID", &m28 );
	settings->GetValue( "ServerSetup/CentralSwitchSetup/CentralSwitchPort", &m24 );
	guard.Leave();
}

#include "Switch/Switch.h"
#include "unsorted/nStoredProcedureArguments__tServerInfoRequest.h"
#include "unsorted/tObject_005d27f1.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x198 guards the request sent below.
class fn_005d1c89_owner
{
public:
	int fn_005d1c89(int a1);
	int fn_005d1bbe();

	char	pad00[0x198];
	tOptex	m_198;
};

// MATCH-ONLY: the original sets no return value, and 0x005d1c89 returns this call's result.
#pragma warning(disable: 4716)
// FUNCTION: STARFLEETOP 0x005d1bbe
int fn_005d1c89_owner::fn_005d1bbe()
{
	tOptex::tGuard guard( &m_198 );

	{
		nStoredProcedureArguments::tServerInfoRequest request;
		nSwitch::tSwitch::fn_00713b20()->fn_00714020( fn_005d27f1()->fn_005d35a8().Get(), 2, &request );
	}
	guard.Leave();
}
#pragma warning(default: 4716)

// HYPOTHESIS: the owner is unknown; the optex at +0x198 guards the access below.
class fn_005d1c4c_owner
{
public:
	void fn_005d1c4c();

	char	pad00[0x198];
	tOptex	m_198;
};

// FUNCTION: STARFLEETOP 0x005d1c4c
void fn_005d1c4c_owner::fn_005d1c4c()
{
	tOptex::tGuard guard( &m_198 );
}

// HYPOTHESIS: fn_006ccb20_record is declared in unsorted/fn_006CC000.cpp; only its name is needed here.
struct fn_006ccb20_record;
void fn_006ccd40(fn_006ccb20_record *record);

// HYPOTHESIS: the owner is unknown; the optex at +0x198 guards the call on the record at +0x2c.
class fn_005d1c63_owner
{
public:
	void fn_005d1c63(int a1);

	char	pad00[0x2c];
	fn_006ccb20_record *	m_2c;
	char	pad30[0x168];
	tOptex	m_198;
};

// FUNCTION: STARFLEETOP 0x005d1c63
void fn_005d1c63_owner::fn_005d1c63(int a1)
{
	m_198.Enter();
	fn_006ccd40(m_2c);
	m_198.Leave();
}

// FUNCTION: STARFLEETOP 0x005d1c89
int fn_005d1c89_owner::fn_005d1c89(int a1)
{
	return fn_005d1bbe();
}

#include "unsorted/fn_005d1c99_owner.h"
// The class is in the header above; empty lines keep the line numbers.






// FUNCTION: STARFLEETOP 0x005d1c99
int fn_005d1c99_owner::fn_005d1c99(int a1)
{
	return fn_005d1941(a1);
}

#include <sstream>

#include "Common/Log/LogStream.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

extern const char *g_008739e0;	// HYPOTHESIS: the version text, sent for both version keys

// Answers a server query: writes the basic keys into the buffer.
// FUNCTION: STARFLEETOP 0x005d1ca5
void tInfoCtlrS::fn_005d1ca5( char* buffer, int length )
{
	tOptex::tGuard guard( &m198 );

	{
		std::stringstream stream;
		fn_00404e8a( fn_00404e8a( stream << "\\" << "gamename" << "\\", m04 )
			<< "\\" << "gamever" << "\\", m14 )
			<< "\\" << "location" << "\\" << m28
			<< "\\" << "serverver" << "\\" << g_008739e0
			<< "\\" << "validclientver" << "\\" << g_008739e0;

		strncpy( buffer, stream.str().c_str(), min( length, stream.str().size() + 1 ) );

		nLog::info << "Client querying server." << nLog::report;
	}
	guard.Leave();
}

#include "unsorted/fn_0043bb8a_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/fn_0054a6d1_owner.h"
#include "unsorted/fn_0054a771_owner.h"
#include "unsorted/fn_0054a7d1_owner.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/tShip.h"
#include "unsorted/tSpecEntry.h"

// Answers a server query: writes the info keys into the buffer.
// HYPOTHESIS: the casts. Every getter is called on the campaign info at +0x30; one whose code is
// shared with another class's getter is claimed under that class, and three of those return a
// text member by its address.
// FUNCTION: STARFLEETOP 0x005d1ea0
void tInfoCtlrS::fn_005d1ea0( char* buffer, int length )
{
	tOptex::tGuard guard( &m198 );

	{
		std::stringstream stream;
		fn_00404e8a( fn_00404e8a( fn_00404e8a( fn_00404e8a( fn_00404e8a( fn_00404e8a(
			stream << "\\hostname\\", (const std::string&)( (tShip*)&m30 )->fn_0055658b() )
			<< "\\hostport\\" << m24
			<< "\\mapname\\", ( (fn_0054a6d1_owner*)&m30 )->fn_0054a6d1() )
			<< "\\gametype\\", *(std::string*)( (fn_0053f25c_owner*)&m30 )->fn_0053f25c() )
			<< "\\maxnumplayers\\" << (long)( (tObject_00543551*)&m30 )->fn_0054a61d()
			<< "\\numplayers\\" << (long)( (tObject_00543551*)&m30 )->fn_0054a8c8()
			<< "\\maxnumloggedonplayers\\" << (long)( (fn_005430ad_owner*)&m30 )->fn_00543514()
			<< "\\numloggedonplayers\\" << (long)( (fn_0043bb8a_owner*)&m30 )->fn_0043bb8a()
			<< "\\gamemode\\", ( (fn_0054a771_owner*)&m30 )->fn_0054a771() )
			<< "\\racelist\\", ( (fn_0054a7d1_owner*)&m30 )->fn_0054a7d1() )
			<< "\\password\\", *(std::string*)( (tSpecEntry*)&m30 )->fn_0054a889() )
			<< "\\maxloggedonplayers\\" << (long)( (fn_005430ad_owner*)&m30 )->fn_00543514();

		strncpy( buffer, stream.str().c_str(), min( length, stream.str().size() + 1 ) );
	}
	guard.Leave();
}

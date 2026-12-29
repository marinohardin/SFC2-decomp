//	Functions of the page at 0x006099f1.
// Evidence:  page (original file unknown)

#define FN_0060A54D_CLASS_EMPIRE_NAME 1	// the class with dc_GetEmpireName
#include "unsorted/tPanelMgr.h"
#include "unsorted/tSFCFileDatabaseMgr.h"
#include "unsorted/c_0046aa10_msg.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0090e008_class.h"
#include "unsorted/tCharacterLogOnCtlrC.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/fn_00576a95_owner.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/tMetaClientPanel.h"
#include "unsorted/fn_00607d61_class.h"
#include "unsorted/tPanelMgr__tClearOnNextClickScene.h"
#include "unsorted/fn_0060a9e5_owner.h"
#include <map>

extern bool g_00c3a688;
extern tCharacterLogOnCtlrC *g_0090e00c;
extern fn_0090e008_class *g_0090e008;
extern bool g_0090e010;
char fn_0046a713();
tMatchedMission *fn_005edc3b();

// HYPOTHESIS: the index of the save chosen in the panel; only this store is known.
extern int g_0084587c;

extern void *g_0087b684;	// points to "InitialMeta"
extern void *g_0087b68c;	// points to "MetaMainNavigatorRadio"
// HYPOTHESIS: the names of the navigator's buttons, by the panel's number; the first is "MetaMain_Map".
extern void *g_0087b6b8[];

int __stdcall fn_004d269b( int a, int b, char c );
long fn_004d3564( const char *psz1, const char *psz2, int n );

// The find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
typedef std::map< long, float >::_Imp fn_0053aa7a_tree;
template<> fn_0053aa7a_tree::iterator fn_0053aa7a_tree::find( const long& _Kv );

// MATCH-ONLY: tMetaClientPanel with its slot 14 taking the message whole; the class declares the
// same eight words one by one, and the original copies them as one object here.
class fn_00609cfc_panel : public tRelay
{
public:
	virtual void fn_slot14( fn_0046aa10_message msg );
};

// Saves the current game under the name typed in the panel, then lists the saved games again with
// that one selected. An empty name stands for the current game's own.
// FUNCTION: STARFLEETOP 0x006099f1
void tPanelMgr::dc_SaveGame()
{
	tSFCFileDatabaseMgr *databaseMgr = fn_00576475();
	const std::vector<nDatabase::tFileDatabaseMgr::tDatabaseInfo> &list = databaseMgr->GetListOfDatabases( true );
	nDatabase::tFileDatabaseMgr::tDatabaseInfo info = databaseMgr->GetCurDBInfo();

	if( m_0x174 == "" )
		m_0x174 = info.fField0c;

	std::string name = m_0x174.m18.mCharStr();
	databaseMgr->FilterName( &name );
	m_0x174 = name.c_str();
	databaseMgr->Save( name );
	// The cast names the assignment 0x00576a95 by its claim.
	( (fn_00576a95_owner *)&info )->fn_00576a95( databaseMgr->GetCurDBInfo() );

	m_0x1b4.m_14 = 0;
	for( std::vector<nDatabase::tFileDatabaseMgr::tDatabaseInfo>::const_iterator it = list.begin(); it != list.end(); ++it )
	{
		if( it->fField0c == info.fField0c )
			break;
		m_0x1b4.m_14++;
	}
	dc_CloseSavedGamesWindow();
	dc_ShowSavedGames();
}

// FUNCTION: STARFLEETOP 0x00609bb2
void tPanelMgr::fn_00609bb2()
{
	g_0084587c = m_0x1b4.m_14;
	dc_CloseSavedGamesWindow();
	vfunction20();
}

// FUNCTION: STARFLEETOP 0x00609bce
void tPanelMgr::dc_DeleteSelectedGame()
{
	fn_00576475()->Delete( m_0x1b4.m_14 );
	dc_CloseSavedGamesWindow();
	dc_ShowSavedGames();
}

// FUNCTION: STARFLEETOP 0x00609bf3
void tPanelMgr::vfunction15(c_0046aa10_message *msg)
{
	if (msg->m_04 == 0x103)
		msg->id = 0x104;
}

// FUNCTION: STARFLEETOP 0x00609c09
void tPanelMgr::vfunction20()
{
	m_0x224 = true;
	m_0x225 = false;
	g_00c3a688 = false;
	tThreadPool::Instance()->EmptyWorkQue( true );
	if( m_0x16c != 0 )
	{
		nSwitch::tSwitch::fn_00713b20()->fn_00714150( m_0x168 );
		delete m_0x16c;
		m_0x16c = 0;
	}
	if( g_0090e00c != 0 )
	{
		delete g_0090e00c;
		g_0090e00c = 0;
	}
	fn_00608493();
	fn_006086e9();
	fn_0060857a();
	fn_005edc3b()->fn_005eded0();
	g_0090e008->fn_005d46d3();
}

// FUNCTION: STARFLEETOP 0x00609ca5
bool tPanelMgr::vfunction21()
{
	if( g_0090e008->fn_005d4753() )
	{
		gObject_0090b730.fn_0060ca42( 0 );
		if( g_0090e008 != 0 )
		{
			delete g_0090e008;
			g_0090e008 = 0;
		}
		if( g_0090e010 )
			fn_0046a713();
		fn_0046a713();
		dc_ClearCurrentPanel();
		return true;
	}
	return false;
}

// Hands a message to the current panel of each of the two maps and to every panel of the list.
// FUNCTION: STARFLEETOP 0x00609cfc
void tPanelMgr::dc_PassMessageToPanels(fn_0046aa10_message msg)
{
	// The casts name the find 0x0053aa7a by its claim.
	fn_0053aa7a_tree::iterator first = ( (fn_0053aa7a_tree *)&m_0x1f0 )->find( *(const long *)&m_0x218 );
	if( first !=( (fn_0053aa7a_tree *)&m_0x1f0 )->end() )
		( (fn_00609cfc_panel *)m_0x1f0.fn_0060a8f0( m_0x218 ) )->fn_slot14( msg );
	fn_0053aa7a_tree::iterator second = ( (fn_0053aa7a_tree *)&m_0x204 )->find( *(const long *)&m_0x220 );
	if( second !=( (fn_0053aa7a_tree *)&m_0x204 )->end() )
		( (fn_00609cfc_panel *)m_0x204.fn_0060a951( m_0x220 ) )->fn_slot14( msg );
	for( void **it = m_0x1e0.begin(); it != m_0x1e0.end(); ++it )
		( (fn_00609cfc_panel *)*it )->fn_slot14( msg );
}

// Switches the navigator's button of a panel on or off; when the current panel's goes off, the
// navigator returns to its first button.
// HYPOTHESIS: a member of tPanelMgr, the object fn_00607d61 returns; it is claimed on the class
// its caller names.
// FUNCTION: STARFLEETOP 0x00609dcb
void fn_0060a54d_class::dc_EnablePanelButton( tMetaClientPanel* panel, bool enabled )
{
	tPanelMgr *mgr = (tPanelMgr *)this;

	if( mgr->m_0x0fc )
	{
		for( fn_0060a8f0_container::iterator it = mgr->m_0x1f0.begin(); it != mgr->m_0x1f0.end(); ( (fn_0052e144_Iterator &)it ).fn_0052e144() )
		{
			if( (*it).second == panel )
			{
				// MATCH-ONLY: 0x004d269b ignores the object the original loads into ecx for it, and
				// is claimed as a plain function.
				union { int ( __stdcall *plain )( int, int, char ); int ( fn_004d290d_object::*member )( int, int, char ); } enable;
				enable.plain = ::fn_004d269b;

				int index = (*it).first;
				( mgr->m_0x100.*enable.member )( (int)g_0087b68c, (int)g_0087b6b8[index], enabled );
				if( !enabled && index == mgr->m_0x218 )
				{
					fn_004d3564( (const char *)g_0087b684, (const char *)g_0087b68c, 1 );
					mgr->dc_EnterSelectedNavigatorPanel();
				}
				break;
			}
		}
	}
}

// Selects a button of the navigator by the panel's number and posts message 0x10000, while the
// panel manager is active.
// HYPOTHESIS: a member of tPanelMgr, the object fn_00607d61 returns; it is claimed on the class
// most of its callers name.
// FUNCTION: STARFLEETOP 0x00609e57
void fn_00607d61_class::dc_SelectPanel( int panelNumber )
{
	if( ( (tPanelMgr *)this )->m_0x0fc )
	{
		fn_004d3564( (const char *)g_0087b684, (const char *)g_0087b68c, panelNumber + 1 );
		c_0046aa10_message msg;
		msg.id = 0x10000;
		fn_0046aa2b( &msg );
	}
}

// FUNCTION: STARFLEETOP 0x00609ea3
void fn_00609ea3()
{
	c_0046aa10_message msg;

	msg.id = 0x10035;
	fn_0046aa2b(&msg);
}

// FUNCTION: STARFLEETOP 0x00609ecc
void tPanelMgr::dc_ClearCurrentPanel()
{
	m_0x218 = -1;
}

// FUNCTION: STARFLEETOP 0x00609ed9
void tPanelMgr::dc_OpenVesselLibrary(const std::string &name)
{
	fn_00469d7b(name);
	fn_00469e0c("VesselLibrary");
}

// Adds a scene that clears the named string's text on the next click.
// FUNCTION: STARFLEETOP 0x00609ef7
void tPanelMgr::dc_ClearTextOnNextClick( const std::string &name )
{
	// The cast names 0x0060a9e5 by its claim; it takes the scene's address.
	( (fn_0060a9e5_owner *)&m_0x280 )->fn_0060a9e5( (int)&tClearOnNextClickScene( name ) );
}

#include "Common/Settings.h"
#include "unsorted/c_00692f60_Error.h"	// g_0083b344

tSettings *fn_0040c868();

// The full name of an empire from the settings; empty when the number is past the list.
// FUNCTION: STARFLEETOP 0x00609f3f
std::string fn_0060a54d_class::dc_GetEmpireName( int empire )
{
	std::string name;
	std::vector<std::string> names;

	fn_0040c868()->GetList( "RaceNames/FullEmpireNames", &names, 0 );
	if( names.size() > empire )
		return names[empire];
	return g_0083b344;
}

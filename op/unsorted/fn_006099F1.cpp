//	Functions of the page at 0x006099f1.
// Evidence:  page (original file unknown)

#include "unsorted/tPanelMgr.h"
#include "unsorted/tSFCFileDatabaseMgr.h"
#include "unsorted/c_0046aa10_msg.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0090e008_class.h"
#include "unsorted/tCharacterLogOnCtlrC.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tObject_0090b730.h"

extern bool g_00c3a688;
extern tCharacterLogOnCtlrC *g_0090e00c;
extern fn_0090e008_class *g_0090e008;
extern bool g_0090e010;
char fn_0046a713();
tMatchedMission *fn_005edc3b();

// HYPOTHESIS: the index of the save chosen in the panel; only this store is known.
extern int g_0084587c;

// FUNCTION: STARFLEETOP 0x00609bb2
void tPanelMgr::fn_00609bb2()
{
	g_0084587c = m_0x1b4.m_14;
	fn_006094a3();
	vfunction20();
}

// FUNCTION: STARFLEETOP 0x00609bce
void tPanelMgr::fn_00609bce()
{
	fn_00576475()->Delete( m_0x1b4.m_14 );
	fn_006094a3();
	fn_006094c7();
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
		fn_00609ecc();
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00609ea3
void fn_00609ea3()
{
	c_0046aa10_message msg;

	msg.id = 0x10035;
	fn_0046aa2b(&msg);
}

// FUNCTION: STARFLEETOP 0x00609ecc
void tPanelMgr::fn_00609ecc()
{
	m_0x218 = -1;
}

// FUNCTION: STARFLEETOP 0x00609ed9
void tPanelMgr::fn_00609ed9(const std::string &name)
{
	fn_00469d7b(name);
	fn_00469e0c("VesselLibrary");
}

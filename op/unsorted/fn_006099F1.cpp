//	Functions of the page at 0x006099f1.
// Evidence:  page (original file unknown)

#include "unsorted/tPanelMgr.h"
#include "unsorted/tSFCFileDatabaseMgr.h"
#include "unsorted/c_0046aa10_msg.h"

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

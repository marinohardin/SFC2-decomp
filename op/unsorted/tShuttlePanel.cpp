//	tShuttlePanel.cpp: tShuttlePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea6Panel.h"

class fn_004bf152_owner;

void fn_004d3306( long arg1 );

// HYPOTHESIS: the type, as fn_004D3143.cpp declares it.
extern fn_004bf152_owner *g_0092df0c;

class tShuttlePanel : public tArea6Panel
{
public:
	virtual ~tShuttlePanel();							// slot 0, 0x00492d04
};

// FUNCTION: STARFLEETOP 0x0049283c
// FUNCTION: STARFLEETOP 0x00492d04
tShuttlePanel::~tShuttlePanel()
{
	fn_004d3306( (long) "mShuttleCommands" );
	fn_004d3306( (long) "mShuttleSlots" );
	fn_004d3306( (long) "mShuttleTypes" );
	g_0092df0c = 0;
}

//	tMultiPlasmaPanel.cpp: tMultiPlasmaPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the class's bases and members are not established; tMultiplePanel, its likely
// base, is declared only inside tMultiDisruptorPanel.cpp.  It belongs in a header of its own.
class tMultiPlasmaPanel
{
public:
	virtual void fn_00495a39();
};

// FUNCTION: STARFLEETOP 0x00495a39
void tMultiPlasmaPanel::fn_00495a39()
{
	fn_004d3340( "plasmagauge1" );
	fn_004d3340( "plasmagauge2" );
	fn_004d3340( "plasmagauge3" );
	fn_004d3340( "plasmagauge4" );
}

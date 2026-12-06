//	tMultiHellborePanel.cpp: tMultiHellborePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the class's bases and members are not established; tMultiplePanel, its likely
// base, is declared only inside tMultiDisruptorPanel.cpp.  It belongs in a header of its own.
class tMultiHellborePanel
{
public:
	virtual void fn_00494475();
};

// FUNCTION: STARFLEETOP 0x00494475
void tMultiHellborePanel::fn_00494475()
{
	fn_004d3340( "hellgauge1" );
	fn_004d3340( "hellgauge2" );
	fn_004d3340( "hellgauge3" );
	fn_004d3340( "hellgauge4" );
}

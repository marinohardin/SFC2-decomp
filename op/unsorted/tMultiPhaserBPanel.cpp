//	tMultiPhaserBPanel.cpp: tMultiPhaserBPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the class's bases and members are not established; tMultiplePanel, its likely
// base, is declared only inside tMultiDisruptorPanel.cpp.  It belongs in a header of its own.
class tMultiPhaserBPanel
{
public:
	virtual void fn_0049515d();
};

// FUNCTION: STARFLEETOP 0x0049515d
void tMultiPhaserBPanel::fn_0049515d()
{
	fn_004d3340( "A6_PhaserB_Gauge_2" );
	fn_004d3340( "A6_PhaserB_Gauge_3" );
	fn_004d3340( "A6_PhaserB_Gauge_4" );
}

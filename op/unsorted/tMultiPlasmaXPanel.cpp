//	tMultiPlasmaXPanel.cpp: tMultiPlasmaXPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the class's bases and members are not established; tMultiplePanel, its likely
// base, is declared only inside tMultiDisruptorPanel.cpp.  It belongs in a header of its own.
class tMultiPlasmaXPanel
{
public:
	virtual void fn_00495324();
};

// FUNCTION: STARFLEETOP 0x00495324
void tMultiPlasmaXPanel::fn_00495324()
{
	fn_004d3340( "A6_PlasmaX_Gauge_2" );
	fn_004d3340( "A6_PlasmaX_Gauge_3" );
	fn_004d3340( "A6_PlasmaX_Gauge_4" );
}

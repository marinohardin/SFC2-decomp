//	tMultiPPDPanel.cpp: tMultiPPDPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the class's bases and members are not established; tMultiplePanel, its likely
// base, is declared only inside tMultiDisruptorPanel.cpp.  It belongs in a header of its own.
class tMultiPPDPanel
{
public:
	virtual void fn_00493eea();
};

// FUNCTION: STARFLEETOP 0x00493eea
void tMultiPPDPanel::fn_00493eea()
{
	fn_004d3340( "A6_PPD_Gauge_1" );
	fn_004d3340( "A6_PPD_Gauge_2" );
	fn_004d3340( "A6_PPD_Gauge_3" );
	fn_004d3340( "A6_PPD_Gauge_4" );
}

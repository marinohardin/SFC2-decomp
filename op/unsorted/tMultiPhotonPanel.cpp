//	tMultiPhotonPanel.cpp: tMultiPhotonPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the class's bases and members are not established; tMultiplePanel, its likely
// base, is declared only inside tMultiDisruptorPanel.cpp.  It belongs in a header of its own.
class tMultiPhotonPanel
{
public:
	virtual void fn_0049562d();
};

// FUNCTION: STARFLEETOP 0x0049562d
void tMultiPhotonPanel::fn_0049562d()
{
	fn_004d3340( "A6_Photon_Gauge_1" );
	fn_004d3340( "A6_Photon_Gauge_2" );
	fn_004d3340( "A6_Photon_Gauge_3" );
	fn_004d3340( "A6_Photon_Gauge_4" );
}

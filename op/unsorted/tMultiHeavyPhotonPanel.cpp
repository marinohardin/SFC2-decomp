//	tMultiHeavyPhotonPanel.cpp: tMultiHeavyPhotonPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the class's bases and members are not established; tMultiplePanel, its likely
// base, is declared only inside tMultiDisruptorPanel.cpp.  It belongs in a header of its own.
class tMultiHeavyPhotonPanel
{
public:
	virtual void fn_004949f9();
};

// FUNCTION: STARFLEETOP 0x004949f9
void tMultiHeavyPhotonPanel::fn_004949f9()
{
	fn_004d3340( "A6_PhotonH_Gauge_2" );
	fn_004d3340( "A6_PhotonH_Gauge_3" );
	fn_004d3340( "A6_PhotonH_Gauge_4" );
}

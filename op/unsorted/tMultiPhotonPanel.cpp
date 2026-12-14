//	tMultiPhotonPanel.cpp: tMultiPhotonPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"

// vtable 0x007a0464: slots 4 0x0049565d, 6, 7 0x00495548 and 8 0x004955fc overridden.
class tMultiPhotonPanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
};

// FUNCTION: STARFLEETOP 0x0049562d
void tMultiPhotonPanel::vfunction7()
{
	fn_004d3340( "A6_Photon_Gauge_1" );
	fn_004d3340( "A6_Photon_Gauge_2" );
	fn_004d3340( "A6_Photon_Gauge_3" );
	fn_004d3340( "A6_Photon_Gauge_4" );
}

//	tMultiHeavyPhotonPanel.cpp: tMultiHeavyPhotonPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"

// vtable 0x007a048c: slots 4 0x00494a1d, 6, 7 0x00494913 and 8 0x004949c7 overridden.
class tMultiHeavyPhotonPanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
};

// FUNCTION: STARFLEETOP 0x004949f9
void tMultiHeavyPhotonPanel::vfunction7()
{
	fn_004d3340( "A6_PhotonH_Gauge_2" );
	fn_004d3340( "A6_PhotonH_Gauge_3" );
	fn_004d3340( "A6_PhotonH_Gauge_4" );
}

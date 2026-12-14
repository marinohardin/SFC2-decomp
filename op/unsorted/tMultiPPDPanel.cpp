//	tMultiPPDPanel.cpp: tMultiPPDPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"

// vtable 0x007a034c: slots 4 0x00493f1a, 6, 7 0x00493e01 and 8 0x00493eb8 overridden.
class tMultiPPDPanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
};

// FUNCTION: STARFLEETOP 0x00493eea
void tMultiPPDPanel::vfunction7()
{
	fn_004d3340( "A6_PPD_Gauge_1" );
	fn_004d3340( "A6_PPD_Gauge_2" );
	fn_004d3340( "A6_PPD_Gauge_3" );
	fn_004d3340( "A6_PPD_Gauge_4" );
}

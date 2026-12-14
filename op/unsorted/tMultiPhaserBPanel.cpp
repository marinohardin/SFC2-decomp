//	tMultiPhaserBPanel.cpp: tMultiPhaserBPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"

// vtable 0x007a02ac: slots 4 0x0049508f, 6, 7 0x00494fba and 8 0x00495053 overridden.
class tMultiPhaserBPanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
};

// FUNCTION: STARFLEETOP 0x0049515d
void tMultiPhaserBPanel::vfunction7()
{
	fn_004d3340( "A6_PhaserB_Gauge_2" );
	fn_004d3340( "A6_PhaserB_Gauge_3" );
	fn_004d3340( "A6_PhaserB_Gauge_4" );
}

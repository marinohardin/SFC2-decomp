//	tMultiPhaserAPanel.cpp: tMultiPhaserAPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"

// HYPOTHESIS: slots as in tMultiPhaserBPanel: 4 0x00494ec8, 6, 7 0x00494df3 and 8 0x00494e8c
// overridden.
class tMultiPhaserAPanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
};

// FUNCTION: STARFLEETOP 0x00494f96
void tMultiPhaserAPanel::vfunction7()
{
	fn_004d3340( "A6_PhaserA_Gauge_2" );
	fn_004d3340( "A6_PhaserA_Gauge_3" );
	fn_004d3340( "A6_PhaserA_Gauge_4" );
}

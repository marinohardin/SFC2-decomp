//	tMultiHellborePanel.cpp: tMultiHellborePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"

// vtable 0x007a03c4: slots 4 0x004944a5, 6, 7 0x0049437e and 8 0x00494443 overridden.
class tMultiHellborePanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
};

// FUNCTION: STARFLEETOP 0x00494475
void tMultiHellborePanel::vfunction7()
{
	fn_004d3340( "hellgauge1" );
	fn_004d3340( "hellgauge2" );
	fn_004d3340( "hellgauge3" );
	fn_004d3340( "hellgauge4" );
}

//	tMultiPlasmaPanel.cpp: tMultiPlasmaPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"

// vtable 0x007a03ec: slots 3 0x00495804, 4 0x00495a69, 6, 7 0x0049584e and 8 0x00495a02.
class tMultiPlasmaPanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
};

// FUNCTION: STARFLEETOP 0x00495a39
void tMultiPlasmaPanel::vfunction7()
{
	fn_004d3340( "plasmagauge1" );
	fn_004d3340( "plasmagauge2" );
	fn_004d3340( "plasmagauge3" );
	fn_004d3340( "plasmagauge4" );
}

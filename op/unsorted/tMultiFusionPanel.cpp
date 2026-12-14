//	tMultiFusionPanel.cpp: tMultiFusionPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"

// vtable 0x007a043c: slots 4 0x004941d7, 6, 7 0x004940c1 and 8 0x00494175 overridden.
class tMultiFusionPanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
};

// FUNCTION: STARFLEETOP 0x004941a7
void tMultiFusionPanel::vfunction7()
{
	fn_004d3340( "fusiongauge1" );
	fn_004d3340( "fusiongauge2" );
	fn_004d3340( "fusiongauge3" );
	fn_004d3340( "fusiongauge4" );
}

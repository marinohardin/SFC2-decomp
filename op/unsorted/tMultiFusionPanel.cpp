//	tMultiFusionPanel.cpp: tMultiFusionPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the class's bases and members are not established; tMultiplePanel, its likely
// base, is declared only inside tMultiDisruptorPanel.cpp.  It belongs in a header of its own.
class tMultiFusionPanel
{
public:
	virtual void fn_004941a7();
};

// FUNCTION: STARFLEETOP 0x004941a7
void tMultiFusionPanel::fn_004941a7()
{
	fn_004d3340( "fusiongauge1" );
	fn_004d3340( "fusiongauge2" );
	fn_004d3340( "fusiongauge3" );
	fn_004d3340( "fusiongauge4" );
}

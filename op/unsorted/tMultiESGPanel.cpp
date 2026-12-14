//	tMultiESGPanel.cpp: tMultiESGPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"

// vtable 0x007a039c: slots 4 0x00493d19, 6, 7 0x00493c58 and 8 0x00493ccf overridden.
class tMultiESGPanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
};

// FUNCTION: STARFLEETOP 0x00493d01
void tMultiESGPanel::vfunction7()
{
	fn_004d3340( "esggauge1" );
	fn_004d3340( "esggauge2" );
}

//	tTransporterPanel.cpp: tTransporterPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea6Panel.h"

void fn_004d3306( long arg1 );

// vtable 0x007a07c4: tArea6Panel's slots 4 to 6 overridden (slot 6 by a folded body).
class tTransporterPanel : public tArea6Panel
{
public:
	virtual ~tTransporterPanel();
	virtual void vfunction5( int *p );					// 0x004935d6
	virtual void vfunction6();							// 0x00493318
	virtual void vfunction7();							// 0x005d80e0 (folded)
};





// FUNCTION: STARFLEETOP 0x0049331e
// FUNCTION: STARFLEETOP 0x00493598
tTransporterPanel::~tTransporterPanel()
{
	fn_004d3306( (long) "mTransporterObjects" );
}

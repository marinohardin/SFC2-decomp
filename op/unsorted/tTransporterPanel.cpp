//	tTransporterPanel.cpp: tTransporterPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea3Panel.h"

void fn_004d3306( long arg1 );

// HYPOTHESIS: only the destructor of the base (0x0048f0b0) is needed here; its own base is
// taken to be tArea3Panel, as for the other area panels. It belongs in a header of its own.
class tArea6Panel : public tArea3Panel
{
public:
	virtual ~tArea6Panel();
};

class tTransporterPanel : public tArea6Panel
{
public:
	virtual ~tTransporterPanel();
};

// FUNCTION: STARFLEETOP 0x0049331e
// FUNCTION: STARFLEETOP 0x00493598
tTransporterPanel::~tTransporterPanel()
{
	fn_004d3306( (long) "mTransporterObjects" );
}

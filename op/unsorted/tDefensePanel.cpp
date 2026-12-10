//	tDefensePanel.cpp: tDefensePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea3Panel.h"

void fn_004d3306( long arg1 );

// HYPOTHESIS: base class taken from the destructor (0x0048af53), which ends with the inline
// destructor of tArea3Panel; members of the panel itself are not declared yet.
class tDefensePanel : public tArea3Panel
{
public:
	virtual ~tDefensePanel();
};

// FUNCTION: STARFLEETOP 0x0048af37
// FUNCTION: STARFLEETOP 0x0048af53
tDefensePanel::~tDefensePanel()
{
	fn_004d3306( (long) "A3_DefWildWeasels" );
}

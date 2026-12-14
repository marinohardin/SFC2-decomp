//	tAMDPanel.cpp: tAMDPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"

// vtable 0x007a0524: tArea6Panel's slots 4 and 6 overridden (slot 4 0x0048fdf3).
class tAMDPanel : public tArea6Panel
{
public:
	virtual void vfunction7();							// slot 6
};




// FUNCTION: STARFLEETOP 0x0048fde8
void tAMDPanel::vfunction7()
{
	field_04->vfunction104();
}

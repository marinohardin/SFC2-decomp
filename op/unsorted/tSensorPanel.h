//	tSensorPanel.h: tSensorPanel, moved from tSensorPanel.cpp for 0x0048f689, which allocates 0xc
//	bytes for it, hands the constructor the weapon and stores it where it stores every other
//	tArea6Panel.

#ifndef tSensorPanel_h
#define tSensorPanel_h 1

#include "unsorted/tArea6Panel.h"

// HYPOTHESIS: only what 0x0048f689 and 0x00491be7 need is declared; which of the base's slots
// 0x00491be7 overrides is not established here.
class tSensorPanel : public tArea6Panel
{
public:
	tSensorPanel( tBaseWeapon *weapon );				// 0x00491b76
	virtual void fn_00491be7();
};

#endif // tSensorPanel_h

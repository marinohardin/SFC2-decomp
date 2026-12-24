//	tSensorPanel.h: tSensorPanel, moved from tSensorPanel.cpp for 0x0048f689, which allocates 0xc
//	bytes for it, hands the constructor the weapon and stores it where it stores every other
//	tArea6Panel.

#ifndef tSensorPanel_h
#define tSensorPanel_h 1

#include "unsorted/tArea6Panel.h"

class tSensorGroupSystem;

// HYPOTHESIS: 0x00491c1f and 0x00491be7 override tArea6Panel's slots 4 and 6; they keep their
// address names.
class tSensorPanel : public tArea6Panel
{
public:
	tSensorPanel( tSensorGroupSystem *system );			// 0x00491b76
	virtual void fn_00491be7();
	void fn_00491c1f( int *p );
};

#endif // tSensorPanel_h

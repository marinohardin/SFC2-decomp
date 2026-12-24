//	tAMDPanel.h: tAMDPanel, moved from tAMDPanel.cpp for 0x0048f689.

#ifndef tAMDPanel_h
#define tAMDPanel_h 1

#include "unsorted/tArea6Panel.h"

// vtable 0x007a0524: tArea6Panel's slots 4 and 6 overridden (slot 4 0x0048fdf3).
class tAMDPanel : public tArea6Panel
{
public:
	tAMDPanel( tBaseWeapon *weapon );					// 0x0048fd4e
	virtual void vfunction5( int *p );					// slot 4, 0x0048fdf3
	virtual void vfunction7();							// slot 6
};

#endif // tAMDPanel_h

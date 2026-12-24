//	tDisruptorPanel.h: tDisruptorPanel, moved from tDisruptorPanel.cpp for 0x0048f689.

#ifndef tDisruptorPanel_h
#define tDisruptorPanel_h 1

#include "unsorted/tArea6Panel.h"

// vtable 0x007a0504: tArea6Panel's slots 4 and 6 overridden (slot 4 0x0048fc4b).
class tDisruptorPanel : public tArea6Panel
{
public:
	tDisruptorPanel( tBaseWeapon *weapon );				// 0x0048fb8d
	virtual void vfunction5( int *p );					// slot 4, 0x0048fc4b
	virtual void vfunction7();							// slot 6
};

#endif // tDisruptorPanel_h

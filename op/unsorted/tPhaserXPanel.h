//	tPhaserXPanel.h: tPhaserXPanel, moved from tPhaserXPanel.cpp for 0x0048f689.

#ifndef tPhaserXPanel_h
#define tPhaserXPanel_h 1

#include "unsorted/tArea6Panel.h"

class tPhaserXPanel : public tArea6Panel
{
public:
	tPhaserXPanel( tBaseWeapon *weapon );
	virtual void vfunction5( int *p );					// slot 4, 0x00490ac5
};

#endif // tPhaserXPanel_h

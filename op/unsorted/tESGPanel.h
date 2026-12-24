//	tESGPanel.h: tESGPanel, moved from tESGPanel.cpp for 0x0048f689.

#ifndef tESGPanel_h
#define tESGPanel_h 1

#include "unsorted/tArea6Panel.h"

class tESGPanel : public tArea6Panel
{
public:
	tESGPanel( tBaseWeapon *weapon );					// 0x0048ff3c
	virtual void vfunction5( int *p );					// slot 4, 0x0049003b
	virtual void vfunction7();							// slot 6, 0x0048ffce
};

#endif // tESGPanel_h

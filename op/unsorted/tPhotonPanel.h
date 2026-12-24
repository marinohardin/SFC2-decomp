//	tPhotonPanel.h: tPhotonPanel, moved from tPhotonPanel.cpp for 0x0048f689.

#ifndef tPhotonPanel_h
#define tPhotonPanel_h 1

#include "unsorted/tArea6Panel.h"

class tPhotonPanel : public tArea6Panel
{
public:
	tPhotonPanel( tBaseWeapon *weapon );
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
};

#endif // tPhotonPanel_h

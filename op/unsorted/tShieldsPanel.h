//	tShieldsPanel.h: tShieldsPanel, moved from tShieldsPanel.cpp for 0x0048f689.

#ifndef tShieldsPanel_h
#define tShieldsPanel_h 1

#include "unsorted/tArea6Panel.h"

class tMultiSelGroup;

// HYPOTHESIS: the parameter's type, taken from the base's field_04.
class tShieldsPanel : public tArea6Panel
{
public:
	tShieldsPanel( tBaseWeapon *weapon );
	virtual ~tShieldsPanel();
	virtual void vfunction5( int *p );					// slot 4, 0x00491e66

	int fn_00491d91();

	tMultiSelGroup *field_0c;
};

#endif // tShieldsPanel_h

//	tMultiPlasmaPanel.h: tMultiPlasmaPanel, the area 6 panel of several plasma launchers.
// Evidence:  class (RTTI .?AVtMultiPlasmaPanel@@, parent tMultiplePanel, vtable 0x007a03ec;
//            original file unknown)

#ifndef tMultiPlasmaPanel_h
#define tMultiPlasmaPanel_h 1

#include "unsorted/tMultiplePanel.h"

// vtable 0x007a03ec: slots 3 0x00495804, 4 0x00495a69, 6, 7 0x0049584e and 8 0x00495a02.
class tMultiPlasmaPanel : public tMultiplePanel
{
public:
	virtual void vfunction4();							// slot 3, 0x00495804
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8

	unsigned char field_14;		// HYPOTHESIS: which of the plasma radios the panel uses
};

#endif // tMultiPlasmaPanel_h

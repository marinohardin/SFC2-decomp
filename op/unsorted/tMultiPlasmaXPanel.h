//	tMultiPlasmaXPanel.h: tMultiPlasmaXPanel, the area 6 panel of several X plasma launchers.
// Evidence:  class (RTTI .?AVtMultiPlasmaXPanel@@, parent tMultiplePanel, vtable 0x007a0414;
//            original file unknown)

#ifndef tMultiPlasmaXPanel_h
#define tMultiPlasmaXPanel_h 1

#include "unsorted/tMultiplePanel.h"

// vtable 0x007a0414: slots 4 0x00495256, 6, 7 0x00495181 and 8 0x0049521a overridden.
class tMultiPlasmaXPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8
};

#endif // tMultiPlasmaXPanel_h

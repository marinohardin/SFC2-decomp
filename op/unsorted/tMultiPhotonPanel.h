//	tMultiPhotonPanel.h: tMultiPhotonPanel, the area 6 panel of several photons.
// Evidence:  class (RTTI .?AVtMultiPhotonPanel@@, parent tMultiplePanel, vtable 0x007a0464;
//            original file unknown)

#ifndef tMultiPhotonPanel_h
#define tMultiPhotonPanel_h 1

#include "unsorted/tMultiplePanel.h"

// vtable 0x007a0464: slots 4 0x0049565d, 6, 7 0x00495548 and 8 0x004955fc overridden.
class tMultiPhotonPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8
};

#endif // tMultiPhotonPanel_h

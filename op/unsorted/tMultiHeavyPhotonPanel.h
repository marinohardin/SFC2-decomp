//	tMultiHeavyPhotonPanel.h: tMultiHeavyPhotonPanel, the area 6 panel of several heavy photons.
// Evidence:  class (RTTI .?AVtMultiHeavyPhotonPanel@@, parent tMultiplePanel, vtable 0x007a048c;
//            original file unknown)

#ifndef tMultiHeavyPhotonPanel_h
#define tMultiHeavyPhotonPanel_h 1

#include "unsorted/tMultiplePanel.h"

// vtable 0x007a048c: slots 4 0x00494a1d, 6, 7 0x00494913 and 8 0x004949c7 overridden.
class tMultiHeavyPhotonPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8
};

#endif // tMultiHeavyPhotonPanel_h

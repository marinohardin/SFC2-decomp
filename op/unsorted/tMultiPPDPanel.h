//	tMultiPPDPanel.h: tMultiPPDPanel, the area 6 panel of several PPDs.
// Evidence:  class (RTTI .?AVtMultiPPDPanel@@, parent tMultiplePanel, vtable 0x007a034c;
//            original file unknown)

#ifndef tMultiPPDPanel_h
#define tMultiPPDPanel_h 1

#include "unsorted/tMultiplePanel.h"

// vtable 0x007a034c: slots 4 0x00493f1a, 6, 7 0x00493e01 and 8 0x00493eb8 overridden.
class tMultiPPDPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8
};

#endif // tMultiPPDPanel_h

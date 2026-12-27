//	tMultiESGPanel.h: tMultiESGPanel, the area 6 panel of several ESGs.
// Evidence:  class (RTTI .?AVtMultiESGPanel@@, parent tMultiplePanel, vtable 0x007a039c;
//            original file unknown)

#ifndef tMultiESGPanel_h
#define tMultiESGPanel_h 1

#include "unsorted/tMultiplePanel.h"

// vtable 0x007a039c: slots 4 0x00493d19, 6, 7 0x00493c58 and 8 0x00493ccf overridden.
class tMultiESGPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4, 0x00493d19
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7, 0x00493c58
	virtual tBaseWeapon *vfunction9( int n );			// slot 8, 0x00493ccf
};

#endif // tMultiESGPanel_h

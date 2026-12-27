//	tMultiESGLancePanel.h: tMultiESGLancePanel, the area 6 panel of several ESG lances.
// Evidence:  class (RTTI .?AVtMultiESGLancePanel@@, parent tMultiplePanel, vtable 0x007a0324;
//            original file unknown)

#ifndef tMultiESGLancePanel_h
#define tMultiESGLancePanel_h 1

#include "unsorted/tMultiplePanel.h"

// HYPOTHESIS: as tMultiMaulerPanel; only the slots 0x004954d4 uses are declared.
class tMultiESGLancePanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );
	virtual void vfunction8();
	virtual tBaseWeapon *vfunction9( int n );
};

#endif // tMultiESGLancePanel_h

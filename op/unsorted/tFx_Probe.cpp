// Unit:      unsorted/tFx_Probe.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Base.h"

// RTTI: tFx_Disruptor. 0x005040b3, its slot 9, lies in this unit's range (op/UNITS.tsv).
#include "unsorted/tFx_Disruptor.h"
#include "unsorted/tFx_Probe.h"
#include "unsorted/tApp3dBase.h"

extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00967488;
extern long g_0092f5fc;



// FUNCTION: STARFLEETOP 0x0050408d
tFx_Probe::tFx_Probe()
	: field_40(this)
{
	field_80 = 0;
	field_3c = 1;
}

// FUNCTION: STARFLEETOP 0x005040b3
bool tFx_Disruptor::vfunction9()
{
	return field_3c;
}

void fn_00503fd6(char* p) throw();	// MATCH-ONLY: without throw() the destructor gets an EH frame the original lacks

// FUNCTION: STARFLEETOP 0x005040f4
// FUNCTION: STARFLEETOP 0x00504110
tFx_Probe::~tFx_Probe()
{
	char* cell = (char*)field_80;
	while (cell) {
		char* next = *(char**)(cell + 0x34);
		fn_00503fd6(cell);
		cell = next;
	}
}

// FUNCTION: STARFLEETOP 0x0050413e
void tFx_Probe::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		view->mSetCameraMtx(gMatrix_00967488);
		view->mSetModelMtx(gMatrix_00967488);
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int cull = view->mSetCullMode(0);
		unsigned int shade = view->mSetShadeMode(3);
		view->mPrimitiveTexID(g_0092f5fc);
		// HYPOTHESIS: the cells share the head's base (tFxCell_Base) and its slot 0
		for (tProbeHeadBase *cell = (tProbeHeadBase *)field_80; cell; cell = *(tProbeHeadBase **)((char *)cell + 0x34))
			cell->vfunction0(view);
		if (field_3c)
		{
			tProbeHead *head = &field_40;
			head->vfunction0(view);
		}
		view->mSetShadeMode(shade);
		view->mSetCullMode(cull);
		view->mEnableGlobalBlend(blend);
		view->mSetCameraMtx(gMatrix_0092f5b8);
	}
}

// Unit:      unsorted/tFx_Probe.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Base.h"

// RTTI: tFx_Disruptor. 0x005040b3, its slot 9, lies in this unit's range (op/UNITS.tsv).
#include "unsorted/tFx_Disruptor.h"
#include "unsorted/tFx_Probe.h"
#include "unsorted/tProbeCell.h"
#include "unsorted/tApp3dBase.h"

extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00967488;
extern long g_0092f5fc;

float frand();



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

// FUNCTION: STARFLEETOP 0x005040f4
// FUNCTION: STARFLEETOP 0x00504110
tFx_Probe::~tFx_Probe()
{
	tProbeCell* cell = (tProbeCell*)field_80;
	while (cell) {
		tProbeCell* next = cell->m34;
		delete cell;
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

// FUNCTION: STARFLEETOP 0x00504206
void tFx_Probe::vfunction13()
{
	tProbeCell* cell = (tProbeCell*)field_80;
	while (cell)
	{
		tProbeCell* next = cell->m34;
		cell->vfunction2();
		if (!cell->m04)
		{
			if (cell->m38)
				cell->m38->m34 = next;
			else
				field_80 = next;
			if (next)
				next->m38 = cell->m38;
			delete cell;
		}
		cell = next;
	}

	if (field_3c)
	{
		if (frand() < 0.8f)
		{
			tProbeCell* cell = new tProbeCell((const float*)&field_20,
				(const float*)&((tPoint3(0.0f, 0.0f, 0.0f) - field_2c) * 0.1f));
			if (cell)
			{
				cell->m38 = 0;
				if (field_80)
					((tProbeCell*)field_80)->m38 = cell;
				cell->m34 = (tProbeCell*)field_80;
				field_80 = cell;
			}
		}
	}
	else if (!field_80)
		vfunction10();
}

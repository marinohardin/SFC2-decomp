//	t3DVisual_Sun.h: t3DVisual_Sun, the visual of a sun.
// Evidence:  class (RTTI .?AVt3DVisual_Sun@@, parent t3DVisual, vtable 0x007984b8; original
//            file unknown)

#ifndef t3DVisual_Sun_h
#define t3DVisual_Sun_h 1

#include "unsorted/t3DVisual.h"

// Size 8 (RTTI class recovery): t3DVisual's vtable pointer and m04, no member of its own. The
// constructor is 0x0042f230; no destructor is declared: the deleting destructor (0x0042f32e)
// calls t3DVisual's out-of-line copy.
// The vtable overrides slot 6 (+0x18, 0x0042f358: draws the shared sphere at 0x008f5890 after
// two calls on its argument's vtable at +0x48 and +0x50) and slot 9 (+0x24, 0x0042f351, 7
// bytes). Both are pure in t3DVisual (_purecall in its vtable 0x00798528), so they take the
// types t3DVisual gives them from t3DVisual_Model's exact overrides (0x0042fd3f, 0x0042fa75).
// HYPOTHESIS: slot 9 returns a float in st0. Ghidra types 0x0042f351 as it types the exact
// float returns 0x0042fa75 and 0x0042f305 (float10 with a storage pointer), not as a struct
// returned through a hidden pointer.
class t3DVisual_Sun : public t3DVisual
{
public:
	t3DVisual_Sun();
	virtual ~t3DVisual_Sun();
	virtual int vfunction7(tViewer_0042fd3f *param_1, float param_2, int param_3);	// +0x18, 0x0042f358
	virtual float vfunction10();	// +0x24, 0x0042f351
};

typedef char t3DVisual_Sun_size_is_0x8[sizeof(t3DVisual_Sun) == 0x8 ? 1 : -1];

#endif	// t3DVisual_Sun_h

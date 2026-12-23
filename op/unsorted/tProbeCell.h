//	tProbeCell.h: tProbeCell, one cell of the trail of a probe's effect.
// Evidence:  class (RTTI: base tFxCell_Base, vftable 0x007aaa54; original file unknown)

#ifndef tProbeCell_h
#define tProbeCell_h 1

#include "Tiger/tvectormath.h"
#include "unsorted/tProbeHead.h"

// 0x54 bytes. tFx_Probe keeps its cells in a list (field_80) linked through +0x34 and +0x38 and
// takes them from a free list (0x00503fba, 0x00503fd6). Slots 0 to 5 are tProbeHead's.
class tProbeCell : public tProbeHeadBase
{
public:
	tProbeCell(const float* a, const float* b);
	virtual void vfunction2();	// 0x00503f05: moves and shrinks the cell; clears m04 at the end
	virtual float vfunction3();
	virtual float vfunction4();
	virtual float vfunction5();
	virtual float vfunction6();
	virtual float fn_00503efa();
	virtual float* fn_00503f01();
	void* operator new(size_t size);
	void operator delete(void* p) throw();	// MATCH-ONLY: without throw() tFx_Probe's destructor gets an EH frame the original lacks
	float m0c;
	float m10;
	float m14;
	float m18;
	float m1c;
	float m20;
	float m24;
	float m28;
	float m2c;
	float m30;
	tProbeCell* m34;	// the next cell
	tProbeCell* m38;	// the previous cell
	tPoint3 m3c;	// the position
	tPoint3 m48;	// what slot 1 adds to it, less by a twentieth each time
};

typedef char tProbeCell_size_is_0x54[sizeof(tProbeCell) == 0x54 ? 1 : -1];

#endif	// tProbeCell_h

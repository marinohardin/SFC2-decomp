//	tProbeHead.h: tProbeHead, the head cell of a probe's effect.
// Evidence:  class (RTTI: base tFxCell_Base, vftable 0x007aaa80; original file unknown)

#ifndef tProbeHead_h
#define tProbeHead_h 1

// HYPOTHESIS: stands for tFxCell_Base, the base RTTI gives, which fn_00503DAC.cpp declares again
// (without a vftable) for tProbeCell; the two are one class once both constructors match on it.
// HYPOTHESIS: the base constructor clears +8 before setting the byte at +4.
class tProbeHeadBase
{
public:
	tProbeHeadBase() { m08 = 0; m04 = 1; }
	virtual void vfunction0(void *a);	// tFx_Probe::vfunction2 0x0050413e draws each cell and the head through it with the view
	char m04;
	float m08;
	// 0x004ed0a6 (slot 0) reads these for both classes.
	float m0c;	// +0x0c to +0x14: the colour, scaled by m18
	float m10;
	float m14;
	float m18;	// the brightness: moves at random by up to m1c, kept between m20 and 1
	float m1c;
	float m20;
	float m24;	// +0x24 to +0x30: the texture coordinates u, v, u, v
	float m28;
	float m2c;
	float m30;
};

// 0x40 bytes: tFx_Probe holds one at +0x40 and its constructor 0x00503fed stores the owning
// effect at +0x3c. The vftable 0x007aaa80 (slot N is vfunctionN+1, the destructor slot 0) shares
// slots 0 to 5 with tProbeCell's (0x007aaa54); slot 6 (0x0050407f) returns 6.0 and slot 7
// (0x00504086) the address of the owner's member at +0x20.
class tProbeHead : public tProbeHeadBase
{
public:
	tProbeHead(void* a) throw();	// MATCH-ONLY: without throw() the owner's constructor gets an EH frame the original lacks
	virtual void vfunction2();
	virtual float vfunction3();	// 0x00503ef3: returns 0.25
	virtual float vfunction4();	// 0x00503ef3
	virtual float vfunction5();	// 0x00504078, the default the weapons share
	virtual float vfunction6();	// 0x00504078
	virtual float vfunction7();
	virtual void *vfunction8();	// HYPOTHESIS: the type (the owner's point at +0x20)
	char pad34[8];
	void* m3c;
};

typedef char tProbeHead_size_is_0x40[sizeof(tProbeHead) == 0x40 ? 1 : -1];

#endif	// tProbeHead_h

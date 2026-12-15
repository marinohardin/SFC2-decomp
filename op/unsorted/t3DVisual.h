#ifndef T3DVISUAL_H
#define T3DVISUAL_H

// RTTI names t3DVisual (vtable 0x00798528, 27 slots). Only the first eight slots are
// declared so far.
// HYPOTHESIS: m04 belongs to t3DVisual; its inline constructor sets it to 1.
class t3DVisual
{
public:
	t3DVisual();
	virtual ~t3DVisual();
	virtual int vfunction2();	// +0x04, 0x0042f2de
	virtual int vfunction3();	// +0x08, 0x0042f2e6
	virtual int vfunction4();	// +0x0c, 0x0042f37e
	virtual const char *vfunction5();	// +0x10, 0x0042f2ed
	// HYPOTHESIS: the types of slots +0x14 and +0x18, not yet read.
	virtual void vfunction6();	// +0x14
	virtual void vfunction7();	// +0x18
	// HYPOTHESIS: four dword arguments (the function pops 16 bytes), typed after
	// t3DVisual_Model::vfunction8; its first is a viewer pointer.
	virtual void vfunction8(void *param_1, float param_2, float param_3, int param_4);	// +0x1c, 0x0042f2f3
	// HYPOTHESIS: three dword arguments (ret 0xc), types unread.
	virtual void vfunction9(int param_1, int param_2, int param_3);	// +0x20, 0x004ec3e5
	// HYPOTHESIS: slot +0x64 (0x00504078); declared non-virtual until slots 10-25 are
	// known, so the derived classes' same-named members keep their symbols. Return type unread.
	float vfunction26();

	int m04;
};

inline t3DVisual::t3DVisual()
{
	m04 = 1;
}

// 0x0042f34a is the out-of-line copy; derived destructors inline it.
inline t3DVisual::~t3DVisual()
{
}

#endif

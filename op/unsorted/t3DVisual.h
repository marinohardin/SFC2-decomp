#ifndef T3DVISUAL_H
#define T3DVISUAL_H

// RTTI names t3DVisual (vtable 0x00798528, 27 slots). Only the first five slots are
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

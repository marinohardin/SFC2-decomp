#ifndef T3DVISUAL_H
#define T3DVISUAL_H

struct tPoint3;
// HYPOTHESIS: the viewer class 0x0042fd3f is given, declared in unsorted/tViewer_0042fd3f.h.
class tViewer_0042fd3f;

// RTTI names t3DVisual (vtable 0x00798528, 27 slots). Slots +0x00 to +0x50 are declared;
// slots +0x54 to +0x68 are not yet.
// HYPOTHESIS: m04 belongs to t3DVisual; its inline constructor sets it to 1.
// The types of slots +0x18 and +0x2c to +0x48 are those of t3DVisual_Model's overrides
// (vtable 0x007985a4), which are exact; each base body agrees with them (its ret count,
// and al, eax or st0 returned).
class t3DVisual
{
public:
	t3DVisual();
	virtual ~t3DVisual();
	virtual int vfunction2();	// +0x04, 0x0042f2de
	virtual int vfunction3();	// +0x08, 0x0042f2e6
	virtual int vfunction4();	// +0x0c, 0x0042f37e
	virtual const char *vfunction5();	// +0x10, 0x0042f2ed
	// HYPOTHESIS: the type of slot +0x14 (0x004bd431, a bare ret), not yet read.
	virtual void vfunction6();	// +0x14
	// The slot holds _purecall (0x00737f86).
	virtual int vfunction7(tViewer_0042fd3f *param_1, float param_2, int param_3) = 0;	// +0x18
	// HYPOTHESIS: four dword arguments (the function pops 16 bytes), typed after
	// t3DVisual_Model::vfunction8; its first is a viewer pointer.
	virtual void vfunction8(void *param_1, float param_2, float param_3, int param_4);	// +0x1c, 0x0042f2f3
	// HYPOTHESIS: three dword arguments (ret 0xc), types unread.
	virtual void vfunction9(int param_1, int param_2, int param_3);	// +0x20, 0x004ec3e5
	// The slot holds _purecall (0x00737f86).
	virtual float vfunction10() = 0;	// +0x24
	virtual bool vfunction11(tPoint3 *out, const char *name);	// +0x28, 0x0042f2f6
	virtual int vfunction12();	// +0x2c, 0x00402fa5 (shared with a library body)
	virtual bool vfunction13(tPoint3 *out, const char *name, unsigned int index);	// +0x30, 0x0042f2fb
	virtual unsigned int vfunction14(const char *name);	// +0x34, 0x0042f300
	virtual void vfunction15(float scale);	// +0x38, 0x00401038 (shared)
	virtual float vfunction16();	// +0x3c, 0x0042f305
	virtual int vfunction17(int index);	// +0x40, 0x0042f300 (the body of +0x34)
	virtual void vfunction18();	// +0x44, 0x004bd431 (shared)
	virtual int vfunction19();	// +0x48, 0x004392a0
	virtual int vfunction20();	// +0x4c, 0x00402fa5 (shared, as is the next)
	virtual int vfunction21();	// +0x50, the number of pieces; 0x0041424a makes one entity for each
	// HYPOTHESIS: slot +0x64 (0x00504078); declared non-virtual until slots +0x54 to +0x60 are
	// known, so the derived classes' same-named members keep their symbols. Return type unread.
	float vfunction26();
	// HYPOTHESIS: a later slot (0x0042f30c), declared non-virtual for the same reason; five
	// dword arguments of unread types.
	bool fn_0042f30c(int param_1, int param_2, int param_3, int param_4, int param_5);

	int m04;
};

typedef char t3DVisual_size_is_0x8[sizeof(t3DVisual) == 0x8 ? 1 : -1];

inline t3DVisual::t3DVisual()
{
	m04 = 1;
}

// 0x0042f34a is the out-of-line copy; derived destructors inline it.
// MATCH-ONLY: the body is empty in the original: the deleting destructor built from it is exact.
// FUNCTION: STARFLEETOP 0x0042f311
inline t3DVisual::~t3DVisual()
{
}

#endif

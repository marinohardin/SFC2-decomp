//	tFx_Base.h: tFx_Base, the base of every tFx_ effect (RTTI: no base of its own, 37 derived
//	classes).
// Evidence:  class (RTTI; original file unknown)

#ifndef tFx_Base_h
#define tFx_Base_h 1

#include "Tiger/tvectormath.h"

// Layout from the constructor 0x004ecd72 and the destructor 0x004ecdd6: the effect is linked into
// a list whose head is the global at 0x0092f470 (+0x04 the next effect, +0x08 the previous one).
// The virtuals follow the vftable at 0x007a9870 (slot N is vfunctionN, the destructor slot 1);
// their bodies give the flags and the float they read and write. Member names are offsets.
class tFx_Base
{
public:
	tFx_Base();
	virtual ~tFx_Base();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tFx_Base* scalar_deleting_destructor( unsigned char flags );
	virtual void vfunction2(void *a);	// HYPOTHESIS: the argument type (an empty `ret 4`; the effects draw with it)
	virtual void vfunction3(void *a);	// HYPOTHESIS: the argument type (0x004ed256 calls its slot at +0xd8)
	virtual void vfunction4();			// 0x00520990: deletes the object when it is not null
	virtual void vfunction5();			// 0x004ec3ce: field_0d = 1
	virtual bool vfunction6();			// 0x007549f5: returns field_0d
	virtual void vfunction7(float a);	// 0x005113b4: field_10 = a
	virtual float vfunction8();			// 0x004ec3d3: returns field_10
	virtual bool vfunction9();			// 0x004ec3d7: field_0c == 0
	virtual void vfunction10();			// 0x004ec3e0: field_0c = 1
	virtual void vfunction11();
	// Two points and a value: tFx_ADDBlast's override (0x004ec3ed) reads its second argument as
	// a point, and tEntity_IonStorm, tEntity_Corpses and tEntity_MineBlast pass two points and a
	// float. HYPOTHESIS: the third type (a float at those calls; some overrides store it whole).
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	virtual void vfunction13();
	virtual float vfunction14();
	virtual void vfunction15(tPoint3 a);	// an empty `ret 0xc`; 0x0041dccf builds a point of three 0.25 in place

	tFx_Base	*field_04;
	tFx_Base	*field_08;
	char		field_0c;
	char		field_0d;
	char		field_0e;
	float		field_10;
	tPoint3		field_14;
};

typedef char tFx_Base_size_is_0x20[sizeof(tFx_Base) == 0x20 ? 1 : -1];

class tBmpSurf;
class tView3D;

// HYPOTHESIS: a moving point of the plasma effect; the original class is not known. It holds a
// start point, a velocity and the time it was launched; slot 13 (0x00502326) walks 200 of them
// at +0x48 in steps of 0x28 and skips those whose byte at +0x20 is clear.
class fn_00501dcd_Object
{
public:
	fn_00501dcd_Object() : m_20(false) {}
	tPoint3 fn_00501dcd() const;
	void fn_00501e02(tView3D *view, int frame, float scale, long type);	// HYPOTHESIS: the types (as slot 2 passes them)

	tPoint3		m_00;
	tPoint3		m_0c;
	double		m_18;
	bool		m_20;	// HYPOTHESIS: the point is in use
};

// The size is the allocation in fn_005023f9; the byte at +0x40 is the one slot 11 (0x00501c2e)
// clears. Only the members a matched function needs are declared.
class tFx_Plasma : public tFx_Base
{
public:
	tFx_Plasma( tBmpSurf *bmp );
	virtual ~tFx_Plasma();
	virtual void vfunction2(void *a);
	virtual bool vfunction9();
	virtual void vfunction11();
	virtual void vfunction13();
	virtual void vfunction16();	// launches the points; slot 2 calls it before it draws

	tPoint3		field_20;	// slot 13 starts the centre from it
	char		pad_2c[0x38 - 0x2c];
	float		field_38;	// slots 2 and 16 scale by 1 minus it
	long		field_3c;	// HYPOTHESIS: the type (indexes the texture ids at 0x00966acc)
	bool		field_40;	// HYPOTHESIS: the type (slot 9 returns it as the base slot's bool)
	char		pad_41[0x48 - 0x41];
	fn_00501dcd_Object	field_48[200];
	tPoint3		field_1f88;	// where the effect was when slot 16 first ran
	bool		field_1f94;	// HYPOTHESIS: the type (set once field_1f88 is)
	long		field_1f98;	// the number of points launched
	char		pad_1f9c[0x1fa0 - 0x1f9c];
};

typedef char tFx_Plasma_size_is_0x1fa0[sizeof(tFx_Plasma) == 0x1fa0 ? 1 : -1];

#endif	// tFx_Base_h

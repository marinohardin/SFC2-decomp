//	tEntity_Astral_Sun.h: tEntity_Astral_Sun, a sun.
// Evidence:  class (RTTI: base tEntity_Astral, vftable 0x00795f88; original file unknown)

#ifndef tEntity_Astral_Sun_h
#define tEntity_Astral_Sun_h 1

#include "unsorted/tEntity_Astral.h"

// 0x1d0 bytes (RTTI's estimate, 464; the constructor 0x00410bfd clears the doubles at 0x1c0 and
// 0x1c8). The vftable (68 slots) overrides slots 0, 3, 10, 17 and 66 (0x00410c3c, 0x00411166,
// 0x00410c8f, 0x00410c38, 0x00410d7e) and adds slot 67 (0x00410c63), which copies a name into the
// entity and passes what 0x0042f39a returns for its argument to 0x00413a8d.
class tEntity_Astral_Sun : public tEntity_Astral
{
public:
	tEntity_Astral_Sun();
	virtual void vfunction4(tObject_00413ac3_arg *aObject);
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual int vfunction18();
	virtual void vfunction67(tEntity_Astral *aOther);
	virtual void vfunction68(int a);	// HYPOTHESIS: the argument type

	void fn_00410dc1(tPhysicalEntity *aEntity);	// HYPOTHESIS: the argument type

	// HYPOTHESIS: a word the bodies recovered do not touch; the first double follows it.
	int field_0x1bc;
	double field_0x1c0;
	double field_0x1c8;
};

typedef char tEntity_Astral_Sun_size_is_0x1d0[sizeof(tEntity_Astral_Sun) == 0x1d0 ? 1 : -1];

#endif	// tEntity_Astral_Sun_h

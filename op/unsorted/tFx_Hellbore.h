//	tFx_Hellbore.h
//
//	tFx_Hellbore, an effect. Name from the exe's RTTI (base tFx_Base), vftable 0x007aa4c4.
//
#if !defined( tFx_Hellbore_h )
#define tFx_Hellbore_h

#include "unsorted/tFx_Base.h"

// 0x40 bytes (the factory 0x004f7799 allocates that much); the constructor is 0x004f6e89, the
// deleting destructor 0x004f6ef6, slot 1 0x004f6f1d. Slots 8, 10 and 11 are tFx_Disruptor's functions,
// which give the members; slot 12 (0x005d80e0, an empty body) is not declared, as there.
class tFx_Hellbore : public tFx_Base
{
public:
	tFx_Hellbore();
	virtual ~tFx_Hellbore();
	virtual void vfunction2(void *a);
	virtual bool vfunction9();
	virtual void vfunction11();
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	tPoint3	field_20;
	tPoint3	field_2c;
	float	field_38;	// HYPOTHESIS: the type (slot 11 stores its float argument)
	bool	field_3c;	// HYPOTHESIS: the type (slot 8 returns it as the base slot's bool)
};

typedef char tFx_Hellbore_size_is_0x40[ sizeof( tFx_Hellbore ) == 0x40 ? 1 : -1 ];

#endif

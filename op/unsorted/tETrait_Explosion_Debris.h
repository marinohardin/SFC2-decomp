//	tETrait_Explosion_Debris.h: the trait of an explosion's debris.

#ifndef tETrait_Explosion_Debris_h
#define tETrait_Explosion_Debris_h 1

#include "unsorted/tETrait.h"

// HYPOTHESIS: laid out as tETrait_Explosion; only the members slot 3 uses are named.
class tETrait_Explosion_Debris : public tETrait
{
public:
	tETrait_Explosion_Debris();	// 0x00537129
	virtual ~tETrait_Explosion_Debris();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tETrait_Explosion_Debris* scalar_deleting_destructor( unsigned char flags );
	virtual void vfunction4();
	// The vftable 0x007b061c also overrides slots 4 (0x00537266) and 5 (0x00537187).
	virtual int vfunction5( int aMode, tPoint3 *aPoint, float *aValue );
	virtual const char *vfunction6();

	double  field_10;	// the start time
	float   field_18;
	float   field_1c;
	tPoint3 field_20;
	void    *field_2c;	// HYPOTHESIS: an effect (tFx_Base)
};

// The creator (0x005372f1) allocates 0x30 bytes.
typedef char tETrait_Explosion_Debris_size_is_0x30[ sizeof( tETrait_Explosion_Debris ) == 0x30 ? 1 : -1 ];

#endif	// tETrait_Explosion_Debris_h

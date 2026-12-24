//	tEntity_ProximityDetonation.cpp: tEntity_ProximityDetonation, a proximity detonation entity.

#include "unsorted/tEntity.h"
#include "unsorted/tFx_Base.h"

// HYPOTHESIS: the base is tEntity, or a class between them; only the members this unit's matched
// functions need are declared.
class tEntity_ProximityDetonation : public tEntity
{
public:
	virtual ~tEntity_ProximityDetonation();
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int

	// HYPOTHESIS: the members are laid out as tEntity_Shockwave's.
	double	field_0x88;
	tFx_Base	*field_0x90;
	float	field_0x94;
};

void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040ec85(int, void *, tSFCStream &s, unsigned char mode, char *);
void fn_0040eb35(float *, tSFCStream &s, unsigned char mode, char *);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x00420c3a
int tEntity_ProximityDetonation::vfunction18()
{
	return 6;
}

// FUNCTION: STARFLEETOP 0x00420c3e
// FUNCTION: STARFLEETOP 0x00420c5a
tEntity_ProximityDetonation::~tEntity_ProximityDetonation()
{
	if (field_0x90)
	{
		field_0x90->vfunction10();
		field_0x90 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00420ca7
void tEntity_ProximityDetonation::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity proximity detonation:", s, mode);
	fn_0040e689(s);
	fn_0040ec85(8, &field_0x88, s, mode, "fBirthTime");
	fn_0040eb35(&field_0x94, s, mode, "fScale");
	fn_0040e691(s);
}

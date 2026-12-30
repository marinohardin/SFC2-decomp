//	tEntity_ProximityDetonation.cpp: tEntity_ProximityDetonation, a proximity detonation entity.

#include "unsorted/tEntity.h"
#include "unsorted/tFx_ProximityDetonation.h"
#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: a double global at 0x0090bef0 holding the current time.
extern double g_0090bef0;
tFx_ProximityDetonation *fn_00504b65();

// HYPOTHESIS: the base is tEntity, or a class between them; only the members this unit's matched
// functions need are declared.
class tEntity_ProximityDetonation : public tEntity
{
public:
	tEntity_ProximityDetonation();
	virtual ~tEntity_ProximityDetonation();
	virtual void vfunction3();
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

// FUNCTION: STARFLEETOP 0x00420bc6
tEntity_ProximityDetonation::tEntity_ProximityDetonation()
{
	fClassification |= 0x80;
	field_0x90 = fn_00504b65();
	g_0084b47c->vfunction7(0x57, fID);
	if (field_0x90)
		fRadius = field_0x90->vfunction14();
	field_0x88 = g_0090bef0;
	field_0x94 = 0.0f;
}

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

// FUNCTION: STARFLEETOP 0x00420d0b
void tEntity_ProximityDetonation::vfunction3()
{
	field_0x94 = (g_0090bef0 - field_0x88) * 2.0f;
	if (field_0x94 >= 0.5f)
		vfunction5();
	if (field_0x90)
		field_0x90->vfunction12(fCurrPos, fCurrPos, field_0x94);
}

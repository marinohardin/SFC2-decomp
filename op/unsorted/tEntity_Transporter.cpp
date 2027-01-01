//	tEntity_Transporter.cpp: tEntity_Transporter, a transporter entity.

#include "unsorted/tEntity.h"

// tFx_Transporter is in unsorted/tFx_Transporter.h; empty lines keep the line numbers.
#include "unsorted/tFx_Transporter.h"
#include "unsorted/tEntityMgr.h"
#include "Source/entity/entity_physical.h"













// tEntity_Transporter is in unsorted/tEntity_Transporter.h.
#include "unsorted/tEntity_Transporter.h"










class tFx_Transporter;
tFx_Transporter* fn_00508076(float aValue);

extern const double g_00797390;
extern const double g_00797398;
extern double g_00c7c148;    // HYPOTHESIS: the current time

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0041becb
void fn_0041becb()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x008e0e58; its name is not known.
// FUNCTION: STARFLEETOP 0x0041bedc
tMatrix g_008e0e58;

// FUNCTION: STARFLEETOP 0x0041beee
tEntity_Transporter::tEntity_Transporter(tID aID, tID aOtherID)
	: field_0x90(fn_00508076((float)(g_00797398 * g_00797390))),
	  field_0x98(true),
	  field_0x9c(aOtherID),
	  field_0xac(aID)
{
	fClassification |= 0x80;
	*(double *)field_0x88 = g_00c7c148;
}

// FUNCTION: STARFLEETOP 0x0041bf64
int tEntity_Transporter::vfunction18()
{
	return 15;
}

// MATCH-ONLY: the time is stored through an inline function: a plain assignment puts the
// constructor's return value before the store. The original's name for it is not known.
inline void fn_inline_set(double &aTo, double aValue)
{
	aTo = aValue;
}

// FUNCTION: STARFLEETOP 0x0041bf84
tEntity_Transporter::tEntity_Transporter(tID aID, tPoint3 aPoint)
	: field_0x90(fn_00508076((float)(g_00797398 * g_00797390))),
	  field_0x98(false),
	  field_0xa0(aPoint),
	  field_0xac(aID)
{
	fClassification |= 0x80;
	fn_inline_set(*(double *)field_0x88, g_00c7c148);
}

// FUNCTION: STARFLEETOP 0x0041bf68
// FUNCTION: STARFLEETOP 0x0041c008
tEntity_Transporter::~tEntity_Transporter()
{
	if (field_0x90)
	{
		field_0x90->vfunction10();
		field_0x90 = 0;
	}
}

void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040ec85(int aSize, void *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eb35(float *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e691(tSFCStream &s);

// HYPOTHESIS: the two values are not typed in the class yet; the strings name them.
// FUNCTION: STARFLEETOP 0x0041c055
void tEntity_Transporter::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity transporter:", s, mode);
	fn_0040e689(s);
	fn_0040ec85(8, field_0x88, s, mode, "fBirthTime");
	fn_0040eb35((float *)field_0x94, s, mode, "fScale");
	fn_0040e691(s);
}

extern tEntityMgr g_008e1060;

// Ages the effect, and keeps it between the entity that sends and the target: another entity, or
// the point the entity was given.
// FUNCTION: STARFLEETOP 0x0041c0b9
void tEntity_Transporter::vfunction3()
{
	double now = g_00c7c148;
	fScale = (now - fBirthTime) / g_00797398;
	if (fScale >= 1.0f)
		vfunction5();
	if (field_0x90)
	{
		tPhysicalEntity *sender = (tPhysicalEntity *)g_008e1060.fn_0042496f(field_0xac);
		if (sender)
		{
			tPoint3 from, to;
			from = sender->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
			if (field_0x98)
			{
				tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_004249d3(field_0x9c);
				if (!target)
					return;
				to = target->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
			}
			else
				to = field_0xa0;
			field_0x90->vfunction12(from, to, fScale);
		}
	}
}

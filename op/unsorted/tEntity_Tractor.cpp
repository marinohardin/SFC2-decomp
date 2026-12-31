#include "Source/entity/tEntity_Tractor.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include <math.h>

extern tEntityMgr g_008e1060;
extern double g_0090bef0;	// HYPOTHESIS: the game's time
extern const float g_00797318;	// HYPOTHESIS: 2048, a quarter turn each second
short ArcTangent(float x, float y);

tFx_Tractor* fn_0050786e();
void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040ec85(int aSize, void *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eb35(float *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e691(tSFCStream &s);

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0041bb42
void fn_0041bb42()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x008e0e10; its name is not known.
// FUNCTION: STARFLEETOP 0x0041bb53
tMatrix g_008e0e10;

// FUNCTION: STARFLEETOP 0x0041bb65
// The effect is created in the initializer list: the vtable store follows it.
tEntity_Tractor::tEntity_Tractor(tID aEntity, tID aTarget)
	: field_0x90(fn_0050786e())
{
	field_0xb0 = -1.0;
	field_0x9c = aTarget;
	field_0xac = aEntity;
}

// FUNCTION: STARFLEETOP 0x0041bbbf
int tEntity_Tractor::vfunction18()
{
	return 0x10;
}

// FUNCTION: STARFLEETOP 0x0041bbc3
// FUNCTION: STARFLEETOP 0x0041bbdf
tEntity_Tractor::~tEntity_Tractor()
{
	if (field_0x90)
	{
		field_0x90->vfunction10();
		field_0x90 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0041bc2c
void tEntity_Tractor::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity tractor:", s, mode);
	fn_0040e689(s);
	fn_0040ec85(8, &fBirthTime, s, mode, "fBirthTime");
	fn_0040eb35(&fScale, s, mode, "fScale");
	fn_0040e691(s);
}

// Keeps the beam between the two entities; while the ship's tractor system rotates its target,
// swings the target around the ship.
// FUNCTION: STARFLEETOP 0x0041bc90
void tEntity_Tractor::vfunction3()
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(field_0xac);
	tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_004249d3(field_0x9c);
	if (ship && target)
	{
		if (field_0x90)
		{
			double now = g_0090bef0;
			if (field_0xb0 < 0.0)
				field_0xb0 = now;
			double elapsed = now - field_0xb0;
			if (elapsed < 0.003)
				elapsed = -1.0;
			tPoint3 from = ship->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
			tPoint3 to = target->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
			field_0x90->vfunction12(from, to, fScale);
			field_0x90->vfunction13();
			if (elapsed > 0.0)
			{
				field_0xb0 = now;
				tTractorSystem *system = ship->field_ad4->vfunction75();
				if (system)
				{
					int rotate = system->field_14c;	// HYPOTHESIS: 0 and 2 turn the target, 1 holds it
					if (system->field_138 == 0 && rotate != 1)
					{
						tPoint3 shipPos = ship->fCurrPos;
						tPoint3 targetPos = target->fCurrPos;
						tPoint3 delta;
						delta = targetPos - shipPos;
						tAngle angle = ArcTangent(delta.x, delta.y);
						float distance = sqrt(delta.x * delta.x + delta.y * delta.y);
						int step = (int)(g_00797318 * elapsed + 0.501f);
						if (rotate == 0)
							angle += step;
						else if (rotate == 2)
							angle -= step;
						if (angle < 0)
							angle += kAngle360;
						angle &= kAngleMask;
						tPoint3 point;
						point.x = Cosine(angle) * distance;
						point.y = Sine(angle) * distance;
						point += shipPos;
						point.z = targetPos.z;
						target->fn_00417d3f(point);
					}
				}
			}
		}
	}
	else
		vfunction5();
}

// FUNCTION: STARFLEETOP 0x0051a92b
float tEntity_Tractor::vfunction14()
{
	return 0.0f;
}

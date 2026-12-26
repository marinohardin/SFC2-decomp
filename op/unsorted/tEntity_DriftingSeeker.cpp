//	tEntity_DriftingSeeker.cpp: tEntity_DriftingSeeker, the drifting seeker entity.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tEntity_Seeker.h"

// FUNCTION: STARFLEETOP 0x00420572
tEntity_DriftingSeeker::tEntity_DriftingSeeker()
{
	// HYPOTHESIS: a classification flag, bit 13; its meaning is not known.
	fClassification |= 0x2000;
}

// FUNCTION: STARFLEETOP 0x00420588
int tEntity_DriftingSeeker::vfunction18()
{
	return 0xe;
}

extern double g_0090bef0;
// HYPOTHESIS: a named constant (0.05) defined elsewhere; a literal divisor is folded into a
// multiply, while the original divides by the stored value (0x004205ad).
extern const double g_00797410;

// FUNCTION: STARFLEETOP 0x004205ad
void tEntity_DriftingSeeker::vfunction72()
{
	double elapsed = g_0090bef0 - field_0x1e0;
	if (elapsed < g_00797410)
	{
		float scale = (float)(1.0 - elapsed / g_00797410);
		tMatrix m;
		m.mIdentity();
		int z = (int)(scale * field_0x288);
		int y = (int)(scale * field_0x28c);
		if (z < 0)
			z += 0x2000;
		if (y < 0)
			y += 0x2000;
		m.mRotZ(z);
		m.mRotY(y);
		// The direction, archived as "fDirection" by tEntity_Seeker's slot 10.
		m.mTransform(fDirection);
	}
}

#include "Tiger/tcrandsequence.h"
#include "unsorted/fn_0090be9c_type.h"

// HYPOTHESIS: the object at 0x0090be9c is a tCRandomSequence, as in 0x004da4b6; the drift is
// two random angles between -1024 and 1024.
// FUNCTION: STARFLEETOP 0x0042064d
char tEntity_DriftingSeeker::vfunction67(int a1, int a2, int a3, int a4, char a5, int *a6, char a7, float a8)
{
	char result = tEntity_Seeker::vfunction67(a1, a2, a3, a4, a5, a6, a7, a8);
	field_0x288 = (int)(-1024 - ((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(-2048));
	field_0x28c = (int)(-1024 - ((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(-2048));
	vfunction72();
	return result;
}

#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_004255b5_class.h"

extern tEntityMgr g_008e1060;
extern fn_004255b5_class gObject_008f5170;

// HYPOTHESIS: 0x0041ea2c is a member of tEntity_Seeker whose third parameter is a float: the
// calls below load ecx with this and push aValue through the FPU. It is declared here as its
// definition in tEntity_Seeker.cpp has it, and those loads are what differs.
// MATCH-ONLY: the casts of aValue pass the float's bits through the int parameter.
void __stdcall fn_0041ea2c(tPoint3 *aPoint, tEntity *aEntity, int aUnused, int aFlag);

// HYPOTHESIS: slot 58 of the target gives the ID of a decoy to steer at instead of it; the
// seeker keeps the ID in the member tEntity_Seeker archives as "fLastWeasel" (+0x278).
// FUNCTION: STARFLEETOP 0x00420714
void tEntity_DriftingSeeker::vfunction6(float aValue)
{
	if (field_0x194 == -1)
	{
		tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_004249d3(fTargetID);
		tPhysicalEntity *ship = (tPhysicalEntity *)g_008e1060.fn_0042496f(fTargetID);
		if (target != 0)
		{
			int weaselID = target->vfunction59();
			if (weaselID <= 0)
			{
				field_0x278 = -1;
				if (ship != 0)
				{
					fn_0041ea2c(&fDirection, target, *(int *)&aValue, (int)*(float *)&field_0x1c8[0]);
					fDirection = fDirection + ship->fn_004130d0();
					fDirection = fDirection - fCurrPos;
				}
				else
					fDirection = target->fCurrPos - fCurrPos;
			}
			else
			{
				tPhysicalEntity *last = (tPhysicalEntity *)g_008e1060.fn_004249d3(field_0x278);
				if (last != 0)
					fDirection = last->fCurrPos - fCurrPos;
				else
				{
					tEntity_Seeker *weasel = (tEntity_Seeker *)g_008e1060.fn_004249d3(weaselID);
					if (weasel != 0 && weasel->vfunction70())
					{
						field_0x278 = weaselID;
						fDirection = weasel->fCurrPos - fCurrPos;
					}
					else if (ship != 0)
					{
						fn_0041ea2c(&fDirection, target, *(int *)&aValue, (int)*(float *)&field_0x1c8[0]);
						fDirection = fDirection + ship->fn_004130d0();
						fDirection = fDirection - fCurrPos;
					}
					else
						fDirection = target->fCurrPos - fCurrPos;
				}
			}
			fDirection.mNormalize();
			vfunction72();
		}
		fVelocity = fDirection * field_0x260;
		fLastPos = fCurrPos;
		fCurrPos += fVelocity * aValue;
		gObject_008f5170.fn_004257b4(this);
	}
	else
		tEntity_Seeker::vfunction6(aValue);
}

#include "unsorted/sfcstreams.h"

void fn_0040e689(tSFCStream &s);
void fn_0040e691(tSFCStream &s);
void fn_0040ed22(tSFCStream &s, unsigned char flags);
void fn_0040ecfd(char *text, tSFCStream &s, unsigned char flags);
void fn_0040eb35(float *value, tSFCStream &s, unsigned char flags, char *name);
void fn_0040eb6e(tPoint3 *value, tSFCStream &s, unsigned char flags, char *name);
void fn_0040ec13(tPoint2 *value, tSFCStream &s, unsigned char flags, char *name);

// HYPOTHESIS: the two floats at +0x288 are the "fDriftVector" point; the original repeats
// tEntity_Seeker's first four fields rather than calling its full list again.
// FUNCTION: STARFLEETOP 0x0042093c
void tEntity_DriftingSeeker::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity_Seeker::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity Drifting seeker:", s, mode);
	fn_0040e689(s);
	fn_0040eb6e(&fDirection, s, mode, "fDirection");
	fn_0040eb6e(&fVelocity, s, mode, "fVelocity");
	fn_0040eb35(&field_0x260, s, mode, "fSpeed");
	fn_0040eb35(&field_0x264, s, mode, "fScale");
	fn_0040ec13((tPoint2 *)&field_0x288, s, mode, "fDriftVector");
	fn_0040e691(s);
}

// FUNCTION: STARFLEETOP 0x004209da
void tEntity_DriftingSeeker::vfunction22(unsigned aIndex, void *aRecord)
{
	if (aIndex < vfunction21())
	{
		int32 *record = (int32 *)aRecord;
		record[0] = 5;
		*(tPoint3 *)&record[4] = fCurrPos;
		((float *)record)[10] = 5.0f;
		// MATCH-ONLY: tEntity_Weapon.h does not yet declare the point at +0x220 (header request).
		*(tPoint3 *)&record[7] = *(tPoint3 *)&field_0x1f8[0x28];
	}
}

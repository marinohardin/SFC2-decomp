#include "unsorted/tNetMsg_kKillEntity.h"
#include "Tiger/tvectormath.h"
#include "unsorted/sfcstreams.h"
#include "unsorted/tEntity_Seeker.h"

void fn_0040e689(tSFCStream &s);
void fn_0040e691(tSFCStream &s);
void fn_0040ed22(tSFCStream &s, unsigned char flags);
void fn_0040ecfd(char *text, tSFCStream &s, unsigned char flags);
void fn_0040e9df(long *value, tSFCStream &s, unsigned char flags, char *name);
void fn_0040eafc(unsigned char *value, tSFCStream &s, unsigned char flags, char *name);
void fn_0040eb35(float *value, tSFCStream &s, unsigned char flags, char *name);
void fn_0040eb6e(tPoint3 *value, tSFCStream &s, unsigned char flags, char *name);

#include <stdio.h>
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"

extern tEntityMgr g_008e1060;

void fn_004d88e9(const char *param_1);
int fn_0040fe6c( const char *name );
extern double g_0090bef0;
extern double g_00797a18;
extern float g_00797a58;

// The trait FUN_0040fe6c looks up by name is in unsorted/tETrait_Explosion.h; empty lines keep
// the line numbers.
#include "unsorted/tETrait_Explosion.h"








class EntitySlot18View
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual void vfunction19(tETrait_Explosion *trait);
};

// FUNCTION: STARFLEETOP 0x0041e042
tEntity_Seeker::tEntity_Seeker()
{
	fClassification |= 0x20;
	field_0x278 = -1;
	field_0x280 = 0.0;
	field_0x274 = 0;
	field_0x270 = 0x100;
	field_0x268 = 0x100;
	field_0x264 = 0.0f;
	field_0x275 = 1;
	field_0x27c = 0;
	field_0x26c = 0;
}

// FUNCTION: STARFLEETOP 0x0041e09b
float tEntity_Seeker::vfunction63()
{
	return field_0x260;
}

// FUNCTION: STARFLEETOP 0x0041e0a2
char tEntity_Seeker::vfunction70()
{
	return field_0x275;
}

// FUNCTION: STARFLEETOP 0x0041e0a9
int tEntity_Seeker::vfunction18()
{
	return 0xc;
}

// FUNCTION: STARFLEETOP 0x0041e0ad
// MATCH-ONLY: spells out the compiler-generated deleting destructor, which no
// destructor definition here leads to.
void* tEntity_Seeker::scalar_deleting_destructor(unsigned char flags)
{
	this->tEntity_Seeker::~tEntity_Seeker();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// FUNCTION: STARFLEETOP 0x0041e627
bool tEntity_Seeker::vfunction31()
{
	switch (*(int *)&field_0x1bc[0])
	{
	case 0x25:
	case 0x26:
	case 0x27:
	case 0x29:
	case 0x2a:
	case 0x2b:
	case 0x2c:
	case 0x2d:
	case 0x2e:
	case 0x2f:
	case 0x30:
		return field_0x194 == -1 ? true : false;
	}
	return false;
}

// HYPOTHESIS: the member layout from +0x248 on, as the stream calls address it.
// FUNCTION: STARFLEETOP 0x0041e64f
void tEntity_Seeker::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity_Weapon::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity seeker:", s, mode);
	fn_0040e689(s);
	fn_0040eb6e(&fDirection, s, mode, "fDirection");
	fn_0040eb6e(&fVelocity, s, mode, "fVelocity");
	fn_0040eb35(&field_0x260, s, mode, "fSpeed");
	fn_0040eb35(&field_0x264, s, mode, "fScale");
	fn_0040e9df((long *)&field_0x268, s, mode, "fHealth");
	fn_0040e9df((long *)&field_0x270, s, mode, "fMaxHealth");
	fn_0040e9df((long *)&field_0x26c, s, mode, "fDamageAccrued");
	fn_0040eafc((unsigned char *)&field_0x274, s, mode, "fExplosionMode");
	fn_0040eafc((unsigned char *)&field_0x275, s, mode, "fActive");
	fn_0040e9df((long *)&field_0x278, s, mode, "fLastWeasel");
	fn_0040e691(s);
}

// FUNCTION: STARFLEETOP 0x0041e74f
void tEntity_Seeker::vfunction5()
{
	if (fIsAlive)
	{
		fIsAlive = 0;
		if (g_008e1060.fn_004235fa(fTargetID))
		{
			tNetMsg_kKillEntity msg;
			msg.field_0x4 = true;
			gNetControl.mQueueMsg(&msg, tNetMsg::kKillEntity, fID, 0.0);
		}
	}
}

// FUNCTION: STARFLEETOP 0x0041e79a
void tEntity_Seeker::vfunction26(short a1, int a2, int a3, int a4, int a5)
{
	if (fIsAlive)
	{
		int health = vfunction23();
		field_0x268 = health;
		int kind;
		if (a4 != 8 ||
			((kind = *(int *)&field_0x1bc[0]) != 0 && kind != 1 && kind != 2 && kind != 3 && kind != 4 && kind != 5 &&
			kind != 0x28 && kind != 6 && kind != 7 && kind != 0x2f))
		{
			kind = *(int *)&field_0x1bc[0];
			if (kind < 0 || (kind > 7 && kind != 0x28))
				field_0x268 = health - (a2 << 6);
			else
				field_0x26c += a2;
		}
		if (kind == 0x15 || kind == 0x16)
		{
			field_0x26c = (unsigned int)a5 >> 16;
			fTargetID = a5 & 0xffff;
			field_0x268 = 0;
		}
		if (field_0x268 <= 0)
		{
			if ((unsigned int)a2 <= 10000)
			{
				if (kind == 0x33)
				{
					if (field_0x274 != 0)
						return;
					if (field_0x275 != 1)
						return;
					double now = g_0090bef0;
					fProperties &= ~2;
					*(double *)&field_0x1dc[4] = now;
					field_0x1e8 = g_00797a18;
					tETrait_Explosion *trait = (tETrait_Explosion *)fn_0040fe6c("tETrait_Explosion");
					if (trait != 0)
					{
						// The compiler keeps this local in the stack slot of the fourth
						// argument, which is dead by now: the frame has room only for the
						// point and the text buffer. A store through a cast of the argument
						// compiles to a later load of the trait's vftable.
						float scale = vfunction14() * g_00797a58;
						tPoint3 point(0.0f, 0.0f, 0.0f);
						trait->vfunction5(1, &point, &scale);
						// HYPOTHESIS: slot 18 takes the trait here; tEntity declares it without
						// an argument, so the call goes through a view of the vftable.
						((EntitySlot18View *)this)->vfunction19(trait);
					}
					field_0x274 = 1;
					field_0x260 = 0.0f;
					return;
				}
			}
			else if (kind == 0x33)
			{
				vfunction60(-1);
			}
			char buffer[128];
			sprintf(buffer, "Seeking weapon %d,Destroyed by Damage of some type\n", fID);
			fn_004d88e9(buffer);
			vfunction5();
		}
	}
}

// FUNCTION: STARFLEETOP 0x0041e93f
int tEntity_Seeker::vfunction23()
{
	return field_0x268;
}

// FUNCTION: STARFLEETOP 0x0041e946
int tEntity_Seeker::vfunction71()
{
	return field_0x270;
}

// FUNCTION: STARFLEETOP 0x0041e94d
float tEntity_Seeker::vfunction24()
{
	return (float)field_0x268 / field_0x270;
}

short ArcTangent(float x, float y);

// FUNCTION: STARFLEETOP 0x0041e95a
short tEntity_Seeker::vfunction66(char aValue)
{
	tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_004249d3(fTargetID);
	tPhysicalEntity *ship = (tPhysicalEntity *)g_008e1060.fn_0042496f(fTargetID);
	int angle;
	if (entity)
	{
		tPoint3 point;
		if (ship)
			point = ship->fCurrPos + ship->fn_004130d0();
		else
			point = entity->fCurrPos;
		tPoint3 delta = point - fCurrPos;
		delta.mNormalize();
		angle = ArcTangent(delta.x, delta.y) & 0x1fff;
	}
	else
	{
		tPoint3 direction = fDirection;
		direction.mNormalize();
		angle = ArcTangent(direction.x, direction.y) & 0x1fff;
	}
	return angle;
}

extern float g_00c6c004[];
extern float gSinCosTable[];

// MATCH-ONLY: the original reads the two tables through inline functions returning float
// (fld/fstp rather than a dword copy); their names are not known.
inline float fn_inline_cos(tAngle aAngle)
{
	return g_00c6c004[aAngle & 0x1fff];
}

inline float fn_inline_sin(tAngle aAngle)
{
	return gSinCosTable[aAngle & 0x1fff];
}

// HYPOTHESIS: places a point just ahead of an entity along its heading; the third
// argument is not read. It has no known caller and pops its four arguments (ret 0x10)
// without using ecx, so it is taken as __stdcall.
// FUNCTION: STARFLEETOP 0x0041ea2c
void __stdcall fn_0041ea2c(tPoint3 *aPoint, tEntity *aEntity, int aUnused, int aFlag)
{
	tPoint3 offset;
	offset.x = 0.0f;
	offset.y = 0.0f;
	offset.z = 0.0f;
	if (aEntity != 0)
	{
		tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_004249c0(aEntity);
		*aPoint = entity->fCurrPos;
		float scale;
		if (aFlag == 0)
		{
			scale = entity->vfunction14();
			if (scale > 2.0f)
				scale = 2.0f;
		}
		else
			scale = 0.25f;
		tAngle angle = entity->field_0x90;
		offset.x = fn_inline_cos(angle);
		offset.y = fn_inline_sin(angle);
		if (aFlag == 0)
			offset.z = -0.25f;
		offset = offset * scale;
		*aPoint += offset;
	}
}

// FUNCTION: STARFLEETOP 0x004203d5
float tEntity_Seeker::vfunction14()
{
	float r = 1.0f - field_0x264;
	if (r <= 0.0f)
		return 0.0f;
	return r * fRadius;
}

// FUNCTION: STARFLEETOP 0x00420447
void tEntity_Seeker::vfunction22(unsigned aIndex, void *aRecord)
{
	if (aIndex < vfunction21())
	{
		int32 *record = (int32 *)aRecord;
		record[0] = 5;
		*(tPoint3 *)&record[4] = fCurrPos;
		((float *)record)[10] = 20.0f;
		// MATCH-ONLY: tEntity_Weapon.h does not yet declare the point at +0x220 (header request).
		*(tPoint3 *)&record[7] = *(tPoint3 *)&field_0x1f8[0x28];
	}
}

// FUNCTION: STARFLEETOP 0x00420493
bool tEntity_Seeker::fn_00420493()
{
	// MATCH-ONLY: tEntity_Weapon.h does not yet declare the int at +0x1bc and the byte at
	// +0x1c0 (header request).
	int kind = *(int *)&field_0x1bc[0];
	if (kind >= 15 && kind <= 17 && field_0x1bc[4] == 3)
		return true;
	return false;
}

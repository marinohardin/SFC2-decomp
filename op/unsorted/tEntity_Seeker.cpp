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

#include "unsorted/tFx_Base.h"
#include "unsorted/tIndividualShipSystem.h"

void fn_007364c0(char *aDest, const char *aSource);
extern const char g_007983a4[];	// the race letters, by the ship's race
extern char g_0083a3e0[];
extern int g_00855ff0[];
extern int g_00856028[];

// Overrides tEntity_Weapon's slot 66: sets the seeker's lifetime, model name, speed and health by
// its type, then places it at its hardpoint and points it at the target.
// FUNCTION: STARFLEETOP 0x0041e0c9
char tEntity_Seeker::vfunction67(int a1, int a2, int a3, int a4, char a5, int *a6, char a7, float a8)
{
	tEntity_Weapon::vfunction67(a1, a2, a3, a4, a5, a6, a7, a8);
	field_0x1d8 = (unsigned char)a7;
	if (field_0x1d8 == 5)
		field_0x1d8 = 0;
	fProperties |= 3;
	field_0x264 = 0.0f;
	tPhysicalEntity *ship = (tPhysicalEntity *)g_008e1060.fn_0042496f(field_0x1c4);
	tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_004249d3(fTargetID);
	char race = g_007983a4[((tObject_0042496f *)ship)->field_0x86c];
	int type;
	switch (*(int *)&field_0x1bc[0])
	{
	case 0:
		field_0x1e8 = 31.0 * (1.0 / 36.0);
		fn_007364c0((char *)&field_0x11c, "Plasma");
		field_0x260 = 360.0f;
		if (a8 == 0.0f)
		{
			field_0x268 = field_0x270 = 0x1900;
			field_0x27c = 1;
		}
		else
			field_0x268 = field_0x270 = (int)(a8 * 128.0f);
		break;
	case 2:
		field_0x1e8 = 21.0 * (1.0 / 36.0);
		fn_007364c0((char *)&field_0x11c, "Plasma");
		field_0x260 = 360.0f;
		if (a8 == 0.0f)
		{
			field_0x268 = field_0x270 = 0xa00;
			field_0x27c = 1;
		}
		else
			field_0x268 = field_0x270 = (int)(a8 * 128.0f);
		break;
	case 3:
	case 4:
		field_0x1e8 = 16.0 * (1.0 / 36.0);
		fn_007364c0((char *)&field_0x11c, "Plasma");
		field_0x260 = 360.0f;
		if (a8 == 0.0f)
		{
			field_0x268 = field_0x270 = 0xa00;
			field_0x27c = 1;
		}
		else
			field_0x268 = field_0x270 = (int)(a8 * 128.0f);
		break;
	case 5:
	case 0x28:
		field_0x1e8 = 16.0 * (1.0 / 36.0);
		fn_007364c0((char *)&field_0x11c, "Plasma");
		field_0x260 = 360.0f;
		if (a8 == 0.0f)
		{
			field_0x268 = field_0x270 = 0x500;
			field_0x27c = 1;
		}
		else
			field_0x268 = field_0x270 = (int)(a8 * 128.0f);
		break;
	case 6:
		field_0x1e8 = 3.1 * (1.0 / 5.0);
		fn_007364c0((char *)&field_0x11c, "Plasma");
		field_0x260 = 400.0f;
		if (a8 == 0.0f)
		{
			field_0x268 = field_0x270 = 0xf00;
			field_0x27c = 1;
		}
		else
			field_0x268 = field_0x270 = (int)(a8 * 128.0f);
		break;
	case 1:
	case 7:
		field_0x1e8 = 26.0 * (1.0 / 36.0);
		fn_007364c0((char *)&field_0x11c, "Plasma");
		field_0x260 = 360.0f;
		if (a8 == 0.0f)
		{
			field_0x268 = field_0x270 = 0xf00;
			field_0x27c = 1;
		}
		else
			field_0x268 = field_0x270 = (int)(a8 * 128.0f);
		break;
	case 0x25:
	case 0x26:
	case 0x27:
	case 0x29:
	case 0x2a:
	case 0x2b:
	case 0x2c:
	case 0x2d:
	case 0x2e:
	case 0x30:
		fn_007364c0((char *)&field_0x11c, "Drone");
		field_0x1d8 = 0;
		type = (unsigned char)a5;
		if (a7 == 2)
			field_0x260 = 320.0f;
		else if (a7 == 1)
			field_0x260 = 240.0f;
		else
			field_0x260 = 160.0f;
		field_0x1e8 = g_00855ff0[type];
		field_0x268 = field_0x270 = g_00856028[type];
		break;
	case 0x2f:
		field_0x1e8 = 0.1f;
		fn_007364c0((char *)&field_0x11c, "Drone");
		field_0x1d8 = 0;
		type = (unsigned char)a5;
		if (a7 == 2)
			field_0x260 = 320.0f;
		else if (a7 == 1)
			field_0x260 = 240.0f;
		else
			field_0x260 = 160.0f;
		field_0x268 = field_0x270 = g_00856028[type];
		break;
	case 0x17:
	case 0x18:
	case 0x19:
	case 0x1a:
	case 0x1b:
		field_0x1e8 = 1.0;
		field_0x260 = 12500.0f;
		fProperties &= ~2;
		field_0x268 = 0x2000;
		break;
	case 0xf:
	case 0x10:
	case 0x11:
		field_0x1e8 = 10000.0;
		field_0x260 = 5000.0f;
		fProperties &= ~2;
		field_0x268 = 0x2000;
		break;
	case 0x15:
	case 0x16:
		field_0x1e8 = 10000.0;
		field_0x260 = 10000.0f;
		fProperties &= ~2;
		field_0x268 = 0x2000;
		field_0x270 = (int)a8;
		break;
	case 0x12:
		field_0x1e8 = 3.0;
		field_0x260 = 1500.0f;
		((vfunction33_result *)this)->fn_00410243(ship->fTeam, 0);
		break;
	case 0x31:
		field_0x1e8 = 0.25;
		*(char *)&field_0x11c = race;
		field_0x260 = 60.0f;
		fn_007364c0((char *)&field_0x11c + 1, g_0083a3e0);
		field_0x268 = field_0x270 = 0x180;
		break;
	case 0x32:
	case 0x33:
	case 0x34:
		field_0x1e8 = 3.0;
		*(char *)&field_0x11c = race;
		field_0x260 = 60.0f;
		fn_007364c0((char *)&field_0x11c + 1, g_0083a3e0);
		field_0x268 = field_0x270 = 0x180;
		break;
	default:
		field_0x1e8 = 10.0;
		field_0x260 = 100.0f;
		break;
	}
	if (field_0x1f0)
		fRadius = ((tFx_Base *)field_0x1f0)->vfunction14() + 1.0f;
	else
		fRadius = 1.0f;
	if (ship == 0)
	{
		vfunction5();
		return 1;
	}
	tPoint3 point;
	ship->vfunction28(true)->mTransform(point, field_0x1cc);
	fCurrPos = fLastPos = point;
	if (target)
	{
		tPoint3 centre;
		centre = target->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), true);
		fDirection = centre - point;
		fDirection.mNormalize();
	}
	else
	{
		tPoint3 direction = ship->fn_00413bc1();
		if (*(int *)&field_0x1bc[0] != 0x33)
		{
			fDirection.x = direction.x;
			fDirection.y = direction.y;
			fDirection.z = direction.z;
		}
		else
		{
			fDirection.x = direction.x * -1.0f;
			fDirection.y = direction.y * -1.0f;
			fDirection.z = direction.z * -1.0f;
		}
	}
	return 1;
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
// argument is not read. A member that does not use this: its callers (0x0041eaf9, 0x00420714)
// load ecx with the seeker and pass their float as the third argument.
// FUNCTION: STARFLEETOP 0x0041ea2c
void tEntity_Seeker::fn_0041ea2c(tPoint3 *aPoint, tEntity *aEntity, float aUnused, int aFlag)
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

#include "Source/shipsys/tractor.h"
#include "unsorted/fn_004255b5_class.h"

extern tObject_00455897 *g_0090be5c;	// the tractor clumps
extern fn_004255b5_class gObject_008f5170;

// HYPOTHESIS: steers the seeker at its target (or at the decoy whose ID the target's slot 58
// gives, kept in the member archived as "fLastWeasel") and moves it; a seeker in a tractor clump
// moves with the clump instead.
// FUNCTION: STARFLEETOP 0x0041eaf9
void tEntity_Seeker::vfunction6(float aValue)
{
	if (field_0x194 == -1)
	{
		tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_004249d3(fTargetID);
		tPhysicalEntity *ship = (tPhysicalEntity *)g_008e1060.fn_0042496f(fTargetID);
		if (target != 0)
		{
			int weaselID = target->vfunction59();
			int kind;
			if (weaselID > 0 && (kind = *(int *)&field_0x1bc[0]) != 0xf && kind != 0x10 && kind != 0x11 &&
				kind != 0x15 && kind != 0x16 && kind != 0x17 && kind != 0x18 && kind != 0x19 &&
				kind != 0x1a && kind != 0x1b)
			{
				tPhysicalEntity *last = (tPhysicalEntity *)g_008e1060.fn_004249d3(field_0x278);
				if (last != 0)
				{
					fDirection = last->fCurrPos - fCurrPos;
					fDirection.mNormalize();
				}
				else
				{
					tEntity_Seeker *weasel = (tEntity_Seeker *)g_008e1060.fn_004249d3(weaselID);
					if (weasel != 0 && weasel->vfunction70())
					{
						field_0x278 = weaselID;
						fDirection = weasel->fCurrPos - fCurrPos;
						fDirection.mNormalize();
					}
					else
					{
						if (ship != 0)
						{
							fn_0041ea2c(&fDirection, target, aValue, (int)*(float *)&field_0x1c8[0]);
							fDirection = fDirection + ship->fn_004130d0();
							fDirection = fDirection - fCurrPos;
						}
						else
							fDirection = target->fCurrPos - fCurrPos;
						fDirection.mNormalize();
					}
				}
			}
			else
			{
				field_0x278 = -1;
				if (ship != 0)
				{
					fn_0041ea2c(&fDirection, target, aValue, (int)*(float *)&field_0x1c8[0]);
					fDirection = fDirection + ship->fn_004130d0();
					fDirection = fDirection - fCurrPos;
				}
				else
					fDirection = target->fCurrPos - fCurrPos;
				fDirection.mNormalize();
			}
		}
		if (*(int *)&field_0x1bc[0] >= 0x25 && *(int *)&field_0x1bc[0] <= 0x30)
		{
			fDirection += field_0x198;
			field_0x198.mSet(0.0f, 0.0f, 0.0f);
		}
		field_0x90 = vfunction66(0);
		fVelocity = fDirection * field_0x260;
		fLastPos = fCurrPos;
		fCurrPos += fVelocity * aValue;
		gObject_008f5170.fn_004257b4(this);
	}
	else
	{
		tPoint3 move(0.0f, 0.0f, 0.0f);
		tObject_0045565f *clump = g_0090be5c->dc_GetClump(field_0x194);
		if (clump)
		{
			move = clump->field_0x10;
			move = move + field_0x198;
			field_0x198.mSet(0.0f, 0.0f, 0.0f);
			fLastPos = fCurrPos;
			fCurrPos += move;
			gObject_008f5170.fn_004257b4(this);
		}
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

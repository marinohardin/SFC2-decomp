#define TPOINT3_OUT_OF_CLASS_CONSTRUCTOR	// MATCH-ONLY: this unit holds the constructor's claim
#include "unsorted/tEntity_Weapon.h"
#include <stdio.h>
#include "unsorted/tEntityMgr.h"
#include "unsorted/tESG2.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0041c1cc
void fn_0041c1cc()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x008e0ea8; its name is not known.
// FUNCTION: STARFLEETOP 0x0041c1dd
tMatrix g_008e0ea8;

// FUNCTION: STARFLEETOP 0x0041c1ef
tEntity_Weapon::tEntity_Weapon()
{
	fProperties |= 1;
	field_0x1c4 = -1;
	field_0x1e8 = 0.025f;
	fClassification |= 4;
	field_0x1d8 = 0;
	field_0x1f0 = 0;
	field_0x1f4 = 0;
	field_0x244 = 0;
	field_0x245 = 0;
}

// FUNCTION: STARFLEETOP 0x0041c23c
short tEntity_Weapon::vfunction66( char aValue )
{
	return 0;
}

// FUNCTION: STARFLEETOP 0x0041c242
tID tEntity_Weapon::vfunction68()
{
	return field_0x1c4;
}

// FUNCTION: STARFLEETOP 0x0041c249
int tEntity_Weapon::vfunction69()
{
	return field_0x1f0;
}

// FUNCTION: STARFLEETOP 0x0041c250
// MATCH-ONLY: spells out the compiler-generated deleting destructor, which no
// destructor definition here leads to.
void* tEntity_Weapon::scalar_deleting_destructor(unsigned char flags)
{
	this->fn_0041c26c();
	if (flags & 1)
		::operator delete(this);
	return this;
}

class tBmpSurf;
class tFx_Phaser;
class tFx_Disruptor;
class fn_004eecad_object;
class tFx_PPDWave;
class fn_004f22ea_object;
class tFx_ESG;
class tFx_ESGLance;
class fn_004f4cbe_object;
class tFx_TRBeam;
class tFx_Drone;
class tFx_Plasma;
class tFx_Photon;
class fn_004f610f_class;
class tFx_Mauler;
class tFx_MaulerMuzzleFlash;
class tFx_HeavyPhaser;
class tFx_HeavyDisruptor;
class tFx_Hellbore;
class tFx_Probe;

tFx_Phaser *fn_0050037b( tBmpSurf *arg );
tFx_Disruptor *fn_004ee92f();
fn_004eecad_object *fn_004eecad( float value );
tFx_PPDWave* fn_005032f7();
fn_004f22ea_object *fn_004f22ea( float value );
tFx_ESG *fn_004f1732(float a, int b);
tFx_ESGLance *fn_004f294c();
fn_004f4cbe_object *fn_004f4cbe( float value );
tFx_TRBeam *fn_005087f6();
tFx_Drone *fn_004f08d4( int param_1 );
tFx_Plasma *fn_005023f9( tBmpSurf *arg );
tFx_Photon *fn_00500f26();
fn_004f610f_class *fn_004f66d9();
tFx_Mauler *fn_004fd339();
tFx_MaulerMuzzleFlash *fn_004fdb8e( float aValue );
tFx_HeavyPhaser *fn_004f5c13(tPoint3 p, tPoint3 p2);
tFx_HeavyDisruptor *fn_004f5490();
tFx_Hellbore *fn_004f7799();
tFx_Probe *fn_00504339();
tObject_00413a8d_arg *fn_0042f39a(const char *aName);

extern tEntityMgr g_008e1060;
extern double g_0090bef0;

// HYPOTHESIS: sets the shot up: its ID, the IDs of the ship that fired it and of its target, its
// mode, its type, the weapon that fired it (a tBaseWeapon, with the hardpoint's offset at +0x137),
// the special damage flags and the damage. The type selects the effects and the colour.
// FUNCTION: STARFLEETOP 0x0041c271
char tEntity_Weapon::vfunction67( int a1, int a2, int a3, int a4, char a5, int *a6, char a7, float a8 )
{
	fID = a1;
	field_0x1c4 = a2;
	fTargetID = a3;
	*(float *)field_0x1c8 = a8;
	field_0x1c0 = a5;
	double now = g_0090bef0;
	field_0x1e0 = now;
	tEntity *owner = g_008e1060.mFindID( field_0x1c4 );
	if ( owner )
		fTeam = owner->fTeam;
	field_0x1cc.mSet( 0.0f, 0.0f, 0.0f );
	if ( a6 )
	{
		if ( a4 != 0x1e )
			field_0x1cc = tPoint3( *(tPoint3 *)((char *)a6 + 0x137) );
	}
	else
		field_0x1cc.mSet( 0.0f, 0.0f, 0.0f );
	*(int *)field_0x1bc = a4;
	char race = 'F';
	tObject_0042496f *ownerShip = (tObject_0042496f *)g_008e1060.fn_004249c0( owner );
	if ( ownerShip )
	{
		switch ( ownerShip->field_0x86c )
		{
		case 0: race = 'F'; break;
		case 1: race = 'K'; break;
		case 2: race = 'R'; break;
		case 3: race = 'L'; break;
		case 4: race = 'H'; break;
		case 5: race = 'G'; break;
		case 6: race = 'I'; break;
		case 7: race = 'Z'; break;
		case 8: race = 'F'; break;
		case 9: race = 'F'; break;
		case 10: race = 'F'; break;
		case 11: race = 'F'; break;
		case 12: race = 'F'; break;
		case 13: race = 'F'; break;
		case 14: race = 'F'; break;
		case 15: race = 'F'; break;
		case 16: race = 'F'; break;
		}
	}
	char model[0x80] = "";
	sprintf( model, "assets/models/%cms/%cms.mod", race, race );
	field_0x1d8 = (unsigned char)a7;
	switch ( *(int *)field_0x1bc )
	{
	case 8:
		field_0x220.mSet( 0.88f, 0.55f, 0.0f );
		field_0x1f0 = (int)fn_0050037b( (tBmpSurf *)&field_0x220 );
		break;
	case 9:
		field_0x220.mSet( 0.88f, 0.55f, 0.0f );
		field_0x1f0 = (int)fn_0050037b( (tBmpSurf *)&field_0x220 );
		break;
	case 0xe:
		field_0x220.mSet( 0.88f, 0.55f, 0.0f );
		field_0x1f0 = (int)fn_0050037b( (tBmpSurf *)&field_0x220 );
		break;
	case 0xa:
		field_0x220.mSet( 1.0f, 0.0f, 0.0f );
		field_0x1f0 = (int)fn_0050037b( (tBmpSurf *)&field_0x220 );
		break;
	case 0xb:
		field_0x220.mSet( 1.0f, 1.0f, 1.0f );
		field_0x1f0 = (int)fn_0050037b( (tBmpSurf *)&field_0x220 );
		break;
	case 0xc:
		field_0x220.mSet( 0.61f, 0.01f, 0.74f );
		field_0x1f0 = (int)fn_0050037b( (tBmpSurf *)&field_0x220 );
		break;
	case 0xd:
		field_0x220.mSet( 0.61f, 0.01f, 0.74f );
		field_0x1f0 = (int)fn_0050037b( (tBmpSurf *)&field_0x220 );
		break;
	case 0x17:
		field_0x1f0 = (int)fn_004ee92f();
		field_0x1f4 = (int)fn_004eecad( 0.25f );
		field_0x220.mSet( 0.1f, 0.3f, 0.0f );
		break;
	case 0x18:
		field_0x1f0 = (int)fn_004ee92f();
		field_0x1f4 = (int)fn_004eecad( 0.25f );
		field_0x220.mSet( 0.1f, 0.3f, 0.0f );
		break;
	case 0x19:
		field_0x1f0 = (int)fn_004ee92f();
		field_0x1f4 = (int)fn_004eecad( 0.25f );
		field_0x220.mSet( 0.1f, 0.3f, 0.0f );
		break;
	case 0x1a:
		field_0x1f0 = (int)fn_004ee92f();
		field_0x1f4 = (int)fn_004eecad( 0.25f );
		field_0x220.mSet( 0.1f, 0.3f, 0.0f );
		break;
	case 0x1b:
		field_0x1f0 = (int)fn_004ee92f();
		field_0x1f4 = (int)fn_004eecad( 0.25f );
		field_0x220.mSet( 0.1f, 0.3f, 0.0f );
		break;
	case 0x1d:
		field_0x1f0 = (int)fn_005032f7();
		field_0x1e8 = 0.03125;
		field_0x220.mSet( 1.0f, 1.0f, 0.5f );
		break;
	case 0x1e:
		if ( a8 != 0.0f )
		{
			tEntity *target = (tEntity *)g_008e1060.fn_004249d3( fTargetID );
			if ( target )
				field_0x1f0 = (int)fn_004f22ea( target->vfunction14() );
		}
		else
		{
			vfunction33_result *ship = (vfunction33_result *)g_008e1060.fn_0042496f( field_0x1c4 );
			if ( ship )
				field_0x1f0 = (int)fn_004f1732( ((tESG2 *)a6)->vfunction155(), (unsigned char)ship->fn_0041021f() );
		}
		field_0x1e8 = 0.025f;
		field_0x220.mSet( 1.0f, 1.0f, 0.0f );
		break;
	case 0x1f:
		field_0x1f0 = (int)fn_004f294c();
		field_0x220.mSet( 1.0f, 1.0f, 0.0f );
		break;
	case 0x13:
		field_0x1f0 = (int)fn_004f4cbe( 2.5f );
		field_0x220.mSet( 0.5f, 0.5f, 1.0f );
		break;
	case 0x14:
		field_0x1f0 = (int)fn_004f4cbe( 1.5f );
		field_0x220.mSet( 0.5f, 0.5f, 1.0f );
		break;
	case 0x21:
		field_0x1f0 = (int)fn_005087f6();
		field_0x220.mSet( 0.0f, 0.0f, 1.0f );
		break;
	case 0x22:
		field_0x1f0 = (int)fn_005087f6();
		field_0x220.mSet( 0.0f, 0.0f, 1.0f );
		break;
	case 0x25:
	case 0x26:
	case 0x27:
	case 0x29:
	case 0x2a:
	case 0x2b:
	case 0x2c:
	case 0x2e:
	case 0x2f:
		if ( a7 == 2 )
		{
			field_0x1f0 = (int)fn_004f08d4( 5 );
			field_0x220.mSet( 1.0f, 0.0f, 1.0f );
		}
		else if ( a7 == 1 )
		{
			field_0x1f0 = (int)fn_004f08d4( 2 );
			field_0x220.mSet( 0.0f, 0.25f, 1.0f );
		}
		else
		{
			field_0x1f0 = (int)fn_004f08d4( 3 );
			field_0x220.mSet( 1.0f, 0.25f, 0.0f );
		}
		break;
	case 0x2d:
		field_0x1f0 = (int)fn_004f08d4( 1 );
		field_0x220.mSet( 1.0f, 1.0f, 0.0f );
		break;
	case 0x30:
		field_0x1f0 = (int)fn_004f08d4( 1 );
		field_0x220.mSet( 1.0f, 1.0f, 0.0f );
		break;
	case 0:
		field_0x1f0 = (int)fn_005023f9( (tBmpSurf *)0 );
		field_0x220.mSet( 1.0f, 0.25f, 0.0f );
		break;
	case 1:
		field_0x1f0 = (int)fn_005023f9( (tBmpSurf *)1 );
		field_0x220.mSet( 1.0f, 0.5f, 0.25f );
		break;
	case 2:
		field_0x1f0 = (int)fn_005023f9( (tBmpSurf *)2 );
		field_0x220.mSet( 1.0f, 1.0f, 0.5f );
		break;
	case 3:
		field_0x1f0 = (int)fn_005023f9( (tBmpSurf *)3 );
		field_0x220.mSet( 0.5f, 1.0f, 0.5f );
		break;
	case 4:
		field_0x1f0 = (int)fn_005023f9( (tBmpSurf *)3 );
		field_0x220.mSet( 0.5f, 1.0f, 0.5f );
		break;
	case 6:
		field_0x1f0 = (int)fn_005023f9( (tBmpSurf *)5 );
		field_0x220.mSet( 0.3f, 0.0f, 0.0f );
		break;
	case 7:
		field_0x1f0 = (int)fn_005023f9( (tBmpSurf *)6 );
		field_0x220.mSet( 0.3f, 0.0f, 0.3f );
		break;
	case 5:
		field_0x1f0 = (int)fn_005023f9( (tBmpSurf *)4 );
		field_0x220.mSet( 0.25f, 0.25f, 1.0f );
		break;
	case 0x28:
		field_0x1f0 = (int)fn_005023f9( (tBmpSurf *)4 );
		field_0x220.mSet( 0.25f, 0.25f, 1.0f );
		break;
	case 0xf:
		field_0x1f0 = (int)fn_00500f26();
		field_0x220.mSet( 1.0f, 0.25f, 0.0f );
		break;
	case 0x10:
		field_0x1f0 = (int)fn_00500f26();
		field_0x220.mSet( 1.0f, 0.25f, 0.0f );
		break;
	case 0x11:
		field_0x1f0 = (int)fn_004f66d9();
		field_0x220.mSet( 1.0f, 1.0f, 0.0f );
		break;
	case 0x20:
		field_0x220.mSet( 0.29f, 0.6f, 0.65f );
		field_0x1f0 = (int)fn_004fd339();
		field_0x1f4 = (int)fn_004fdb8e( 0.75f );
		break;
	case 0x23:
		field_0x220.mSet( 0.7f, 0.0f, 0.0f );
		field_0x1f0 = (int)fn_004f5c13( tPoint3( 1.0f, 0.45f, 0.3f ), tPoint3( 0.8f, 0.2f, 0.0f ) );
		break;
	case 0x24:
		field_0x220.mSet( 0.0f, 0.2f, 0.8f );
		field_0x1f0 = (int)fn_004f5c13( tPoint3( 0.5f, 0.5f, 1.0f ), tPoint3( 0.0f, 0.2f, 0.8f ) );
		break;
	case 0x1c:
		field_0x220.mSet( 0.0f, 0.2f, 0.0f );
		field_0x1f0 = (int)fn_004f5490();
		field_0x1f4 = (int)fn_004eecad( 0.75f );
		break;
	case 0x15:
		field_0x1f0 = (int)fn_004f7799();
		field_0x220.mSet( 1.0f, 1.0f, 0.5f );
		break;
	case 0x16:
		field_0x1f0 = (int)fn_004f7799();
		field_0x220.mSet( 1.0f, 1.0f, 0.5f );
		break;
	case 0x12:
		field_0x1f0 = (int)fn_00504339();
		field_0x220.mSet( 0.5f, 0.1f, 0.1f );
		break;
	case 0x31:
	case 0x32:
	case 0x33:
		fn_00413a8d( fn_0042f39a( model ) );
		field_0x220.mSet( 1.0f, 1.0f, 1.0f );
		break;
	case 0x34:
		field_0x220.mSet( 1.0f, 1.0f, 1.0f );
		break;
	default:
		field_0x220.mSet( 1.0f, 1.0f, 1.0f );
		break;
	}
	return 1;
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit tPoint3's inline constructor, which
// 0x0042f230, 0x004ec2a9 and 0x004fe1f1 call to build the point they pass by value.
#pragma inline_depth( 0 )
void fn_0041c983_use( tPoint3 *aPoint )
{
	*aPoint = tPoint3( 0.0f, 0.0f, 0.0f );
}
#pragma inline_depth()

// The constructor (0x0041c983) is claimed in Tiger/tvectormath.h.






// HYPOTHESIS: the stream archive helpers; see Source/entity/entity_physical.cpp.
void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040ec85(int aSize, void *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e9df(long *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eb35(float *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eb6e(tPoint3 *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040ec4c(double *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x0041c99c
void tEntity_Weapon::vfunction5()
{
	char* p = (char*)&fIsAlive;
	if (*p != 0)
	{
		*p = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0041c9a7
void tEntity_Weapon::vfunction11(tSFCStream &s, int32u mode)
{
	tPhysicalEntity::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity weapon:", s, mode);
	fn_0040e689(s);
	char *base = (char *)this;
	fn_0040ec85(4, base + 0x1bc, s, mode, "fWeaponType");
	fn_0040ec85(1, base + 0x1c0, s, mode, "fMode");
	fn_0040e9df((long *)(base + 0x1c4), s, mode, "fFromID");
	fn_0040eb35((float *)(base + 0x1c8), s, mode, "fMaxDamage");
	fn_0040eb6e((tPoint3 *)(base + 0x1cc), s, mode, "fOffset");
	fn_0040e9df((long *)(base + 0x1d8), s, mode, "fSpecialDamageFlags");
	fn_0040ec4c((double *)(base + 0x1e0), s, mode, "fBirthTime");
	fn_0040ec4c((double *)(base + 0x1e8), s, mode, "fMaxAge");
	fn_0040e691(s);
}
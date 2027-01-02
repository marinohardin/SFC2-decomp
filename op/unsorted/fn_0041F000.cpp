// Unit:      unsorted/fn_0041F000.cpp
// Functions: 0x0041f016 to 0x0041f5f5, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: declares the reader of the last collision's direction for this unit alone.
#define tEntityMgr_fn_inline_2c_member
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntity_Seeker.h"

// HYPOTHESIS: the parameters' meanings; 0x0041f089 passes a number times 128, a kind and a
// fraction below one.
int fn_0041f114(int param_1, int aKind, float aFraction);

extern tEntityMgr g_008e1060;

// HYPOTHESIS: tells the entity with the ID at +0x1c4 that no one is seeking it.
// FUNCTION: STARFLEETOP 0x0041f016
void tEntity_Seeker::fn_0041f016()
{
	tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_0042496f( field_0x1c4 );
	if ( entity )
		entity->vfunction60( -1 );
	field_0x275 = 0;
}

// HYPOTHESIS: the strength left: the looked-up value less a share of +0x26c, not below zero.
// FUNCTION: STARFLEETOP 0x0041f042
int tEntity_Seeker::fn_0041f042()
{
	int value = fn_0041f114( field_0x268, *(int *)field_0x1bc, field_0x264 );
	int strength = (int)( value - field_0x26c * 0.25 );
	if ( strength < 0 )
		strength = 0;
	return strength;
}

// HYPOTHESIS: scales a fraction by the share its kind covers and looks the result up, unless it
// lies outside that share.
// FUNCTION: STARFLEETOP 0x0041f089
int fn_0041f089(int param_1, int aKind, float aFraction)
{
	float share = 1.0f;
	switch (aKind)
	{
	case 0:
		share = 31.0f / 36.0f;
		break;
	case 1:
		share = 26.0f / 36.0f;
		break;
	case 2:
		share = 21.0f / 36.0f;
		break;
	case 3:
		share = 16.0f / 36.0f;
		break;
	case 4:
		share = 16.0f / 36.0f;
		break;
	case 6:
		share = 0.62f;
		break;
	case 7:
		share = 26.0f / 36.0f;
		break;
	case 5:
	case 40:
		share = 16.0f / 36.0f;
		break;
	}
	float fraction = aFraction / share;
	if (fraction < 1.0f)
		return fn_0041f114(param_1 << 7, aKind, fraction);
	return 0;
}

// HYPOTHESIS: aKind selects a set of thresholds for the scaled fraction.
// The integer division precedes each floating-point multiplication.
// FUNCTION: STARFLEETOP 0x0041f114
int fn_0041f114(int param_1, int aKind, float aFraction)
{
	int result = 0;
	switch (aKind)
	{
	case 0:
		if (aFraction < 11.0f / 31.0f)
			result = param_1 / 128;
		else if (aFraction < 16.0f / 31.0f)
			result = (int)(param_1 / 128 * 0.7);
		else if (aFraction < 21.0f / 31.0f)
			result = (int)(param_1 / 128 * 0.5);
		else if (aFraction < 26.0f / 31.0f)
			result = (int)(param_1 / 128 * 0.4);
		else if (aFraction < 29.0f / 31.0f)
			result = (int)(param_1 / 128 * 0.2);
		else if (aFraction < 30.0f / 31.0f)
			result = (int)(param_1 / 128 * 0.1);
		else
			result = 1;
		break;
	case 1:
		if (aFraction < 11.0f / 26.0f)
			result = param_1 / 128;
		else if (aFraction < 16.0f / 26.0f)
			result = (int)(param_1 / 128 * 0.73334);
		else if (aFraction < 21.0f / 26.0f)
			result = (int)(param_1 / 128 * 0.5);
		else if (aFraction < 24.0f / 26.0f)
			result = (int)(param_1 / 128 * 0.333334);
		else if (aFraction < 25.0f / 26.0f)
			result = (int)(param_1 / 128 * 0.16667);
		else
			result = 1;
		break;
	case 2:
		if (aFraction < 11.0f / 21.0f)
			result = param_1 / 128;
		else if (aFraction < 16.0f / 21.0f)
			result = (int)(param_1 / 128 * 0.75);
		else if (aFraction < 19.0f / 21.0f)
			result = (int)(param_1 / 128 * 0.5);
		else if (aFraction < 20.0f / 21.0f)
			result = (int)(param_1 / 128 * 0.25);
		else
			result = 1;
		break;
	case 3:
	case 4:
		if (aFraction < 6.0f / 16.0f)
			result = param_1 / 128;
		else if (aFraction < 11.0f / 16.0f)
			result = (int)(param_1 / 128 * 0.75);
		else if (aFraction < 13.0f / 16.0f)
			result = (int)(param_1 / 128 * 0.5);
		else if (aFraction < 15.0f / 16.0f)
			result = (int)(param_1 / 128 * 0.25);
		else
			result = 1;
		break;
	case 6:
		if (aFraction < 11.0f / 31.0f)
			result = param_1 / 128;
		else if (aFraction < 16.0f / 31.0f)
			result = (int)(param_1 / 128 * 0.73334);
		else if (aFraction < 21.0f / 31.0f)
			result = (int)(param_1 / 128 * 0.5);
		else if (aFraction < 26.0f / 31.0f)
			result = (int)(param_1 / 128 * 0.333334);
		else if (aFraction < 30.0f / 31.0f)
			result = (int)(param_1 / 128 * 0.16667);
		else
			result = 1;
		break;
	case 7:
		if (aFraction < 11.0f / 26.0f)
			result = param_1 / 128;
		else if (aFraction < 16.0f / 26.0f)
			result = (int)(param_1 / 128 * 0.73334);
		else if (aFraction < 21.0f / 26.0f)
			result = (int)(param_1 / 128 * 0.5);
		else if (aFraction < 24.0f / 26.0f)
			result = (int)(param_1 / 128 * 0.333334);
		else if (aFraction < 25.0f / 26.0f)
			result = (int)(param_1 / 128 * 0.16667);
		else
			result = 1;
		break;
	case 5:
	case 40:
		if (aFraction < 6.0f / 16.0f)
			result = param_1 / 128;
		else if (aFraction < 11.0f / 16.0f)
			result = (int)(param_1 / 128 * 0.8);
		else if (aFraction < 13.0f / 16.0f)
			result = (int)(param_1 / 128 * 0.5);
		else if (aFraction < 15.0f / 16.0f)
			result = (int)(param_1 / 128 * 0.2);
		else
			result = 1;
		break;
	}
	return result;
}

#include <stdio.h>
#include "Tiger/tcrandsequence.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tCloakSystem.h"
#include "unsorted/tETrait_Explosion.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntity_ProximityDetonation.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kKillEntity.h"
#include "unsorted/tNetMsg_kTransportMen.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tShipSystems.h"

int fn_0040fe6c(const char *name);
void fn_004d88e9(const char *param_1);
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

extern tCRandomSequence g_0090be68;
extern double g_0090bef0;	// HYPOTHESIS: the game's clock, in seconds
extern bool g_0092eabd;	// HYPOTHESIS: whether damage is written to a file
extern double g_00797a18;
extern float g_00797a58;
extern int g_00855ff0[];
extern int g_0085600c[];

// HYPOTHESIS: the seeker's turn: its age, the damage it does itself while the option is on, its
// end when it runs out of fuel, and what a hit does by its kind (the int at +0x1bc).
// HYPOTHESIS: one instruction differs: the original loads the kind (+0x1bc, into eax) after the
// branch on +0x278 (in ecx), at 0x0041f89e; here it is loaded before the test. Reading it only
// when needed puts the load in its place but swaps the two registers.
// FUNCTION: STARFLEETOP 0x0041f5f5
void tEntity_Seeker::vfunction3()
{
	tPhysicalEntity::vfunction3();
	double now = g_0090bef0;
	field_0x264 = (now - field_0x1e0) / field_0x1e8;
	if (g_00967af4->vfunction4() && field_0x280 < now)
	{
		field_0x280 = now + 0.1f;
		unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
		char roll = ((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(4);
		switch (*(int *)field_0x1bc)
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
			if (g_008e1060.fn_004235fa(fTargetID))
				vfunction27(-1, -1, roll, seed, 0);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
		case 0x28:
			if (g_008e1060.fn_004235fa(fTargetID))
				vfunction27(-1, -1, roll * 3, seed, 0);
			break;
		}
	}
	if (!fField10 && field_0x274 == 1)
	{
		tETrait_Explosion *trait = (tETrait_Explosion *)fn_0040fe6c("tETrait_Explosion");
		if (trait)
		{
			float scale = vfunction14() * g_00797a58;
			tPoint3 point(0.0f, 0.0f, 0.0f);
			trait->vfunction5(1, &point, &scale);
			vfunction19(trait);
		}
	}
	if (field_0x264 >= 1.0f)
	{
		if (*(int *)field_0x1bc == 0x31)
		{
			if (g_008e1060.fn_004235fa(fID))
				fn_0041eeaf();
			vfunction5();
		}
		else if (*(int *)field_0x1bc == 0x33)
		{
			if (field_0x275)
			{
				double start = g_0090bef0;
				field_0x1e0 = start;
				field_0x1e8 = 1.0;
				fn_0041f016();
				field_0x274 = 0;
			}
			else
				vfunction5();
		}
		else if (*(int *)field_0x1bc == 0x2f)
		{
			// MATCH-ONLY: the local; with the member passed directly the compiler moves its push
			// above the compare, as both arms begin with it.
			tID id = fID;
			if (g_008e1060.fn_004235fa(id))
			{
				if (!field_0x110)
				{
					fn_0041ef62();
					vfunction5();
				}
				else
					field_0x1e8 = g_00855ff0[0] - 0.1f;
			}
		}
		else
		{
			char buffer[64];
			sprintf(buffer, "Seeking weapon %d,ran out of fuel!\n", fID);
			fn_004d88e9(buffer);
			vfunction5();
		}
		return;
	}
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(field_0x1c4);
	tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_004249d3(fTargetID);
	if (target)
	{
		int kind = *(int *)field_0x1bc;
		if (field_0x278 >= 0 || kind == 0x15 || kind == 0x16 || kind == 0x17 || kind == 0x18 ||
			kind == 0x19 || kind == 0x1a || kind == 0x1b)
		{
			tPhysicalEntity *last = (tPhysicalEntity *)g_008e1060.fn_004249d3(field_0x278);
			if (last)
				target = last;
		}
		tEntityShip *targetShip = (tEntityShip *)g_008e1060.fn_0042496f(fTargetID);
		bool flag = false;
		if (g_008e1060.fn_004235fa(fID) && !field_0x245 && targetShip && targetShip->field_ad4 &&
			((tShipSystems *)targetShip->field_ad4)->vfunction96() &&
			((tCloakSystem *)((tShipSystems *)targetShip->field_ad4)->vfunction96())->vfunction102(&flag) == 6)
		{
			field_0x245 = 1;
			tSensorGroupSystem *sensors;
			if (!ship->field_ad4 ||
				(sensors = (tSensorGroupSystem *)((tShipSystems *)ship->field_ad4)->vfunction85()) == 0 ||
				!sensors->fn_0043e911(fTargetID))
			{
				switch (*(int *)field_0x1bc)
				{
				case 0:
				case 1:
				case 2:
				case 3:
				case 4:
				case 5:
				case 6:
				case 7:
				case 0x25:
				case 0x26:
				case 0x27:
				case 0x28:
				case 0x29:
				case 0x2a:
				case 0x2b:
				case 0x2c:
				case 0x2d:
				case 0x2e:
				case 0x2f:
				case 0x30:
				case 0x32:
					field_0x268 = 0;
					vfunction5();
					tNetMsg_kKillEntity msg;
					msg.field_0x4 = true;
					gNetControl.mQueueMsg(&msg, tNetMsg::kKillEntity, fID, 0.0);
					break;
				}
			}
		}
		if (fn_00420493())
		{
			if (g_008e1060.mDetectProximityCollision(this, target, 0.5f, kTrue))
			{
				tAngle direction = g_008e1060.fn_inline_2c();
				unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
				// MATCH-ONLY: the casts; 0x004d8916 is claimed with its text parameter as an int.
				if (g_0092eabd)
					fn_004d8916(field_0x1c4, fTargetID, 0.0f, *(float *)field_0x1c8, (int)"Photon Torp");
				bool hit = true;
				if (*(float *)field_0x1c8 > 0.0f)
				{
					if (g_008e1060.fn_004235fa(fTargetID))
						target->vfunction27(field_0x1c4, direction, *(float *)field_0x1c8, seed, field_0x1d8);
				}
				else
				{
					field_0x1e8 = g_00797a18;
					fTargetID = -1;
					hit = false;
				}
				if (hit)
				{
					tPoint3 point = fCurrPos;
					vfunction5();
					tEntity_ProximityDetonation *detonation = new tEntity_ProximityDetonation;
					if (detonation)
					{
						detonation->fID = g_008e1060.mGetNextPlayerID();
						detonation->fn_0041089e(&point);
						g_008e1060.mAddEntity(detonation);
					}
				}
				g_008e1060.mMakeContectWithAnyPhysicalObject(fID);
				if (field_0x1f0)
					((tFx_Base *)field_0x1f0)->vfunction12(fCurrPos, fVelocity, field_0x264);
				if (field_0x1f4 && ship)
				{
					tPoint3 point;
					ship->vfunction28(true)->mTransform(point, field_0x1cc);
					((tFx_Base *)field_0x1f4)->vfunction12(point, point, field_0x264);
					((tFx_Base *)field_0x1f4)->vfunction13();
				}
			}
		}
		else if (*(int *)field_0x1bc != 0x31 && g_008e1060.mDetectCollision(this, target, kTrue))
		{
			tAngle direction = g_008e1060.fn_inline_2c();
			bool hit = true;
			switch (*(int *)field_0x1bc)
			{
			case 0x15:
			case 0x16:
			{
				tEntityShip *victim = (tEntityShip *)g_008e1060.fn_0042496f(fTargetID);
				if (field_0x268)
				{
					if (victim && victim->fn_0041584e(0) == true)
					{
						hit = false;
						break;
					}
					unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
					if (g_0092eabd)
						fn_004d8916(field_0x1c4, fTargetID, 0.0f, *(float *)field_0x1c8, (int)"Hellbore");
					if (*(float *)field_0x1c8 > 0.0f)
					{
						if (g_008e1060.fn_004235fa(fTargetID))
						{
							target->vfunction27(field_0x1c4, direction, *(float *)field_0x1c8, seed, field_0x1d8);
							g_0084b47c->vfunction7(0x18, fID);
						}
					}
					else
					{
						field_0x1e8 = g_00797a18;
						fTargetID = -1;
						hit = false;
					}
				}
				break;
			}
			case 0xf:
			case 0x10:
			case 0x11:
			{
				unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
				if (g_0092eabd)
					fn_004d8916(field_0x1c4, fTargetID, 0.0f, *(float *)field_0x1c8, (int)"Photon Torp");
				if (*(float *)field_0x1c8 > 0.0f)
				{
					if (g_008e1060.fn_004235fa(fTargetID))
						target->vfunction27(field_0x1c4, direction, *(float *)field_0x1c8, seed, field_0x1d8);
				}
				else
				{
					field_0x1e8 = g_00797a18;
					fTargetID = -1;
					hit = false;
				}
				break;
			}
			case 0:
			case 1:
			case 2:
			case 3:
			case 4:
			case 5:
			case 6:
			case 7:
				if (g_008e1060.fn_004235fa(fTargetID))
				{
					int strength = fn_0041f042();
					if (strength < 0)
						strength = 0;
					if (target->vfunction32())
					{
						tCloakSystem *cloak = (tCloakSystem *)target->vfunction33();
						strength = cloak->mDetermineCloakSeekingWeaponDamageModifier(0, 0) * strength;
					}
					else if (ship && ship->field_ad4)
					{
						float shift = ((tShipSystems *)ship->field_ad4)->vfunction110(3, 0);
						if (shift < 1.0f)
						{
							char buffer[256];
							sprintf(buffer, "Seeking weapon %d,Damage reduced by %f due to ECM SHIFT\n", fID, shift);
							fn_004d88e9(buffer);
						}
						else
						{
							char buffer[64];
							sprintf(buffer, "Seeking weapon %d,Hit with full strength\n", fID);
							fn_004d88e9(buffer);
						}
						strength = strength * shift;
					}
					unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
					if (field_0x27c == 1)
					{
						if (g_0092eabd)
							fn_004d8916(field_0x1c4, fTargetID, 0.0f, 0, (int)"PlasmaTorp");
						target->vfunction27(field_0x1c4, direction, 0, seed, field_0x1d8);
					}
					else
					{
						if (g_0092eabd)
							fn_004d8916(field_0x1c4, fTargetID, 0.0f, strength, (int)"PlasmaTorp");
						target->vfunction27(field_0x1c4, direction, strength, seed, field_0x1d8);
					}
				}
				break;
			case 0x17:
			case 0x18:
			case 0x19:
			case 0x1a:
			case 0x1b:
			{
				unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
				if (g_0092eabd)
					fn_004d8916(field_0x1c4, fTargetID, 0.0f, *(float *)field_0x1c8, (int)"Disruptor Bolt");
				if (*(float *)field_0x1c8 > 0.0f || *(float *)field_0x1c8 < 0.0f)
				{
					if (g_008e1060.fn_004235fa(fTargetID))
					{
						if (*(float *)field_0x1c8 > 0.0f)
							target->vfunction27(field_0x1c4, direction, *(float *)field_0x1c8, seed, field_0x1d8);
					}
				}
				else
				{
					field_0x1e8 = g_00797a18;
					fTargetID = -1;
					hit = false;
				}
				break;
			}
			case 0x32:
				if (field_0x1c0 == 0)
				{
					unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
					if (g_0092eabd)
						fn_004d8916(field_0x1c4, fTargetID, 0.0f, *(float *)field_0x1c8, (int)"Suicide Shuttle");
					if (g_008e1060.fn_004235fa(fTargetID))
						target->vfunction27(field_0x1c4, direction, *(float *)field_0x1c8, seed, field_0x1d8);
					break;
				}
				else if (field_0x1c0 == 1)
				{
					tNetMsg_kTransportMen msg;
					msg.field_4 = 0;
					msg.field_8 = fTargetID;
					msg.field_c = field_0x1c4;
					msg.field_10 = 4;
					msg.field_14 = 1;
					gNetControl.mQueueMsg(&msg, 0x24, field_0x1c4, 0.0);
				}
			default:
			{
				if (g_0092eabd)
					fn_004d8916(field_0x1c4, fTargetID, 0.0f, *(float *)field_0x1c8, (int)"Default!");
				unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
				if (g_008e1060.fn_004235fa(fTargetID))
					target->vfunction27(field_0x1c4, direction, *(float *)field_0x1c8, seed, field_0x1d8);
				break;
			}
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
				if (g_008e1060.fn_004235fa(fTargetID))
				{
					if (target->fClassification & 2)
					{
						tEntityShip *victim = (tEntityShip *)g_008e1060.fn_004249c0(target);
						if (victim->fn_0041584e(0))
							break;
					}
					int strength = g_0085600c[(unsigned char)field_0x1c0];
					if (target->vfunction32())
					{
						tCloakSystem *cloak = (tCloakSystem *)target->vfunction33();
						strength = cloak->mDetermineCloakSeekingWeaponDamageModifier(0, 0) * strength;
					}
					else if (ship && ship->field_ad4)
					{
						float shift = ((tShipSystems *)ship->field_ad4)->vfunction110(0, 0);
						if (shift < 1.0f)
						{
							char buffer[256];
							sprintf(buffer, "Seeking weapon %d,weapons Damage reduced by %f due to ECM SHIFT\n", fID, shift);
							fn_004d88e9(buffer);
						}
						strength = strength * shift;
					}
					if (g_0092eabd)
						fn_004d8916(field_0x1c4, fTargetID, 0.0f, strength, (int)"Drone");
					unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
					target->vfunction27(field_0x1c4, direction, strength, seed, field_0x1d8);
				}
				break;
			}
			if (hit)
				vfunction5();
		}
	}
	else if (*(int *)field_0x1bc == 0x33)
	{
		tPhysicalEntity *owner = (tPhysicalEntity *)g_008e1060.fn_0042496f(field_0x1c4);
		if (owner && owner->vfunction59() == -1 && field_0x275)
			owner->vfunction60(fID);
	}
	g_008e1060.mMakeContectWithAnyPhysicalObject(fID);
	if (field_0x1f0)
		((tFx_Base *)field_0x1f0)->vfunction12(fCurrPos, fVelocity, field_0x264);
	if (field_0x1f4 && ship)
	{
		tPoint3 point;
		ship->vfunction28(true)->mTransform(point, field_0x1cc);
		((tFx_Base *)field_0x1f4)->vfunction12(point, point, field_0x264);
		((tFx_Base *)field_0x1f4)->vfunction13();
	}
}

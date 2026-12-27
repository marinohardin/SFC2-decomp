// Unit:      unsorted/fn_0041F000.cpp
// Functions: 0x0041f016 to 0x0041f5f5, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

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

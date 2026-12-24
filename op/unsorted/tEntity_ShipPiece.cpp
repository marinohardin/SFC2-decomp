#include <math.h>
#include "Source/entity/entity_physical.h"
#include "unsorted/fn_00c7c120_Object.h"

float frand();

// MATCH-ONLY: the original divides 1.0 by the 30.0f at this address at run time; VC6 folds every
// literal form tried. HYPOTHESIS: a constant of the original's whose name is not known.
extern const float g_0079727c;
// 12582912.0f (1.5 * 2^23). The original loads it from this address for each sum; VC6 loads a
// literal once and shares it. HYPOTHESIS: a constant whose name is not known.
extern const float g_00797278;

#include "unsorted/tEntity_ShipPiece.h"
// The class is in unsorted/tEntity_ShipPiece.h; empty lines keep the line numbers.
































// FUNCTION: STARFLEETOP 0x0041b657
tEntity_ShipPiece::tEntity_ShipPiece(tObject_00413a8d_arg *aVisual, int aPiece, const tMatrix &aMatrix, int param_4)
{
	fProperties |= 1;
	fRadius = aVisual->vfunction9();
	fCurrPos.mSet(aMatrix.mGetItem(0, 3), aMatrix.mGetItem(1, 3), aMatrix.mGetItem(2, 3));
	fLastPos = fCurrPos;
	aVisual->vfunction2();
	field_0x90 = field_0x88 = g_00c7c120.fn_inline_30();
	field_0x98 = 0.0f;
	field_0x9c = aVisual;
	field_0xa0 = aPiece;
	field_0xa4 = aMatrix;
	field_0xa4.mForceTranslate(0.0f, 0.0f, 0.0f);
	field_0x15c = param_4;
	field_0x144.mSet(0.0f, 0.0f, 0.0f);
	aVisual->vfunction21(&field_0x144, field_0xa0);
	field_0x138.x = frand() * 1024.0f - 512.0f;
	field_0x138.y = frand() * 1024.0f - 512.0f;
	field_0x138.z = frand() * 1024.0f - 512.0f;
	float scale = field_0x144 * field_0x144;
	if (scale > 0.01f)
	{
		scale = 3.0 / sqrt(scale);
		field_0x12c = field_0x144 * scale;
	}
	else
	{
		field_0x12c.x = frand() * 6.0f - 3.0f;
		field_0x12c.y = frand() * 3.0f * 0.75 - 3.0;
		field_0x12c.z = frand() * 3.0f * 0.75 - 3.0;
	}
	field_0x150.mSet(0.0f, 0.0f, 0.0f);
	if (frand() > 0.3f)
	{
		fn_0041b386();
	}
	if (frand() > 0.6f)
	{
		fn_0041b528();
	}
}

// FUNCTION: STARFLEETOP 0x0041b898
// FUNCTION: STARFLEETOP 0x0041b8b4
tEntity_ShipPiece::~tEntity_ShipPiece()
{
	if (field_0x9c)
	{
		field_0x9c = field_0x9c->vfunction1();
	}
}

// FUNCTION: STARFLEETOP 0x0041b900
void tEntity_ShipPiece::vfunction4(tObject_00413ac3_arg *aObject)
{
	if (field_0x9c && (fProperties & 1))
	{
		// Adding 1.5 * 2^23 leaves the rounded angle in the low word of the float.
		float angleX = g_00797278 + field_0x150.x;
		float angleY = g_00797278 + field_0x150.y;
		field_0xe8 = field_0xa4;
		field_0xe8.mForceTranslate(fCurrPos.x, fCurrPos.y, fCurrPos.z);
		field_0xe8.mTranslate(field_0x144.x, field_0x144.y, field_0x144.z);
		field_0xe8.mRotX(*(tAngle *)&angleX);
		field_0xe8.mRotY(*(tAngle *)&angleY);
		field_0xe8.mTranslate(-field_0x144.x, -field_0x144.y, -field_0x144.z);
		aObject->vfunction57(&field_0xe8);
		field_0x9c->vfunction8(aObject, field_0xa0, field_0x15c);
	}
	tEntity::vfunction4(aObject);
}

// FUNCTION: STARFLEETOP 0x0041ba0f
void tEntity_ShipPiece::vfunction3()
{
	double now = g_00c7c120.field_30;
	field_0x98 = (1.0 / g_0079727c) * (now - field_0x88);
	if (field_0x98 >= 1.0f)
	{
		vfunction5();
	}
	else
	{
		float elapsed = (float)(now - field_0x90);
		fn_00417d3f(fCurrPos + field_0x12c * elapsed);
		field_0x150 += field_0x138 * elapsed;
	}
	field_0x90 = now;
	tEntity::vfunction3();
}

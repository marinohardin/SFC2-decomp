// Unit:      unsorted/fn_00411A67.cpp
// Functions: 0x00411a67 to 0x00411cf3, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntity_Astral_Edge_O_Space.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tApp3dBase.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00411a72
void tEntity_Astral_Edge_O_Space::vfunction67(tEntity_Astral *aOther)
{
	if (aOther == g_008e1060.mGetPlayersControledEntity())
	{
		tPoint3 pos = aOther->fCurrPos;
		field_0x1bc = 0;
		float left = pos.x - g_008e08a8.x;
		if (left < 0.0f)
			left = -left;
		if (left < 200.0f)
			field_0x1bc |= 4;
		float right = pos.x - g_008e08b8.x;
		if (right < 0.0f)
			right = -right;
		if (right < 200.0f)
			field_0x1bc |= 8;
		float nearX = left < right ? left : right;
		float top = pos.y - g_008e08a8.y;
		if (top < 0.0f)
			top = -top;
		if (top < 200.0f)
			field_0x1bc |= 2;
		float bottom = pos.y - g_008e08b8.y;
		if (bottom < 0.0f)
			bottom = -bottom;
		if (bottom < 200.0f)
			field_0x1bc |= 1;
		float nearY = top < bottom ? top : bottom;
		float nearest = nearY < nearX ? nearY : nearX;
		field_0x1bd = 0;
		if (nearest < 200.0f)
			field_0x1bd = 1;
		if (nearest < 100.0f)
		{
			field_0x1bd = 2;
			fn_005d80e0();
		}
		if (nearest < 50.0f)
			field_0x1bd = 3;
	}
}

// FUNCTION: STARFLEETOP 0x00411bda
void tEntity_Astral_Edge_O_Space::vfunction4(tObject_00413ac3_arg *aObject)
{
	if (field_0x1be == 0)
	{
		if (g_008e090c != 0)
		{
			if (g_008e0910 != 0 && field_0x1bd > 0)
			{
				tPoint3 corner1;
				tPoint3 corner2;
				corner1.z = 0.0f;
				corner1.x = g_008e08a8.x;
				corner1.y = g_008e08b8.y;
				corner2.z = 0.0f;
				corner2.x = g_008e08b8.x;
				corner2.y = g_008e08a8.y;
				if (field_0x1bc & 1)
					fn_00411cf3(aObject, &corner1, &g_008e08b8);
				if (field_0x1bc & 8)
					fn_00411cf3(aObject, &corner2, &g_008e08b8);
				if (field_0x1bc & 4)
					fn_00411cf3(aObject, &corner1, &g_008e08a8);
				if (field_0x1bc & 2)
					fn_00411cf3(aObject, &corner2, &g_008e08a8);
			}
		}
		else
		{
			g_008e090c = this;
			g_008e08b8 = fCurrPos;
		}
	}
	else if (g_008e0910 == 0)
	{
		g_008e0910 = this;
		g_008e08a8 = fCurrPos;
	}
}

// Draws the edge between two corners: a quad as long as the edge and 40.6 high, coloured by how
// near the edge is.
// FUNCTION: STARFLEETOP 0x00411cf3
void tEntity_Astral_Edge_O_Space::fn_00411cf3(tObject_00413ac3_arg *aObject, tPoint3 *param_2, tPoint3 *param_3)
{
	tView3D *view = (tView3D *)aObject;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)
	tPoint3 dir = *param_2 - *param_3;
	float length = dir.mLength();
	if (length != 0.0f)
	{
		dir *= 1.0f / length;
		static tPoint3 up(0.0f, 0.0f, 1.0f);
		tPoint3 side = up % dir;

		tMatrix model;
		tMtx4x4 &mtx = model.mGetMtx4x4();
		mtx[0][0] = dir.x;
		mtx[0][1] = side.x;
		mtx[0][2] = up.x;
		mtx[0][3] = param_3->x;
		mtx[1][0] = dir.y;
		mtx[1][1] = side.y;
		mtx[1][2] = up.y;
		mtx[1][3] = param_3->y;
		mtx[2][0] = dir.z;
		mtx[2][1] = side.z;
		mtx[2][2] = up.z;
		mtx[2][3] = param_3->z;
		mtx[3][0] = 0.0f;
		mtx[3][1] = 0.0f;
		mtx[3][2] = 0.0f;
		mtx[3][3] = 1.0f;
		view->mSetModelMtx(model);

		if (view->mBeginPrimitive((ePrimitiveType)7))
		{
			view->mPrimitiveTexID(0);
			switch (field_0x1bd)
			{
			default:
				view->mVtxColor(0.5f, 0.0f, 0.0f);
				break;
			case 2:
				view->mVtxColor(0.44f, 0.33f, 0.0f);
				break;
			case 1:
				view->mVtxColor(0.0f, 0.5f, 0.0f);
				break;
			}
			view->mVtxCoord(0.0f, -20.3f, -1.0f);
			view->mVtxCoord(0.0f, 20.3f, -1.0f);
			view->mVtxCoord(length, 20.3f, -1.0f);
			view->mVtxCoord(length, -20.3f, -1.0f);
			view->mEndPrimitive();
		}
	}
}

// The exit destructor of `up`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00411f16 _$E3

// MATCH-ONLY: never called; makes VC6 emit ~tEntity_Astral (0x00411a67), claimed in its header.
#pragma inline_depth(0)
void fn_emit_00411a67(tEntity_Astral *aEntity)
{
	aEntity->tEntity_Astral::~tEntity_Astral();
}
#pragma inline_depth()

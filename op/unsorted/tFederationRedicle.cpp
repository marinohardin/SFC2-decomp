// Unit:      unsorted/tFederationRedicle.cpp
// Functions: 0x004968b2 to 0x00496b97, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Source/entity/entity_physical.h"
#include "Tiger/tvectormath.h"
#include "unsorted/fn_004966e7_object.h"
#include "unsorted/fn_0049674e_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tTargetRedicle.h"
#include "unsorted/tWinClockGlobal.h"

// HYPOTHESIS: the members are read from 0x004968b2 and 0x00496b97 only. RTTI's base,
// tTargetRedicle, is left out: its header puts the position at +0x0c, where this class has the
// phases of the bars.
class tFederationRedicle
{
public:
	virtual void fn_00496b97(tEntity *entity, tView3D *view, int value);
	virtual void fn_004968b2(tView3D *view, int bar, int part, float from, float to);

	float	field_04;	// the largest radius on the screen
	int	field_08;	// the ID of the entity last marked
	fn_004966e7_object	field_0c[12];	// where each part of a bar is split
	fn_0049674e_object	field_9c[2];	// the moving marker of each side
	tPoint3	field_bc;	// the position on the screen
};

const float g_007a08d0 = 64.0f;
const float g_007a08d4 = 10.0f;
const float g_007a08d8 = 320.0f;
const float g_007a08dc = 4.0f;

extern float g_0084ec50;	// the radius on the screen
extern long g_0084ec54[3];	// HYPOTHESIS: three targeting reticle texture handles
extern float g_00917238;	// the radius, at most 64
extern float g_00917240[3];	// the bars' colour
extern tMatrix gMatrix_00917250;
// HYPOTHESIS: texture coordinates: the brackets' left, top, right and bottom, then two opposite
// corners of a marker; the last table is used while g_0091a234 is set.
extern float g_00917298[4];
extern float g_009172b8[2][2];
extern float g_009172c8[2][2];
extern float g_009172d8;	// the time in seconds at which the entity was first marked
extern bool g_0091a230;
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

void fn_00496853();	// loads the textures

// Draws a bar of the reticle between two fractions of its height, split at the phases in field_0c.
// FUNCTION: STARFLEETOP 0x004968b2
void tFederationRedicle::fn_004968b2(tView3D *view, int bar, int part, float from, float to)
{
	if (to > from)
	{
		float slide;
		float time = (tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() - g_009172d8) * g_007a08dc;
		if (time < 1.0f)
			slide = (1.0f - time) * g_007a08d8;
		else
			slide = 0.0f;

		bool whole = false;
		float width;
		float x;
		float thick;
		float half;
		switch (bar)
		{
		case 8:
			width = g_00917238 * 0.06f;
			x = g_0084ec50 + slide - width * 2.0f;
			thick = g_00917238 * 0.02f;
			half = thick * 0.5f;
			width = width - half;
			if (part >= 4)
				whole = true;
			break;
		case 4:
			width = g_00917238 * 0.06f;
			thick = g_00917238 * 0.02f;
			half = thick * 0.5f;
			x = width - (g_0084ec50 + slide) + half;
			width = width - half;
			if (part >= 4)
				whole = true;
			break;
		case 2:
			width = g_00917238 * 0.06f;
			thick = g_00917238 * 0.02f;
			half = thick * 0.5f;
			x = g_0084ec50 + slide - width + half;
			width = width - half;
			if (part >= 2)
				whole = true;
			break;
		case 0:
			x = -(g_0084ec50 + slide);
			thick = g_00917238 * 0.02f;
			half = thick * 0.5f;
			width = g_00917238 * 0.06f - half;
			if (part >= 2)
				whole = true;
			break;
		}

		if (whole)
		{
			float gap = g_00917238 * 0.25f;
			float height = g_0084ec50 * 2.0f - thick - gap * 2.0f;
			float y = g_0084ec50 + field_bc.y - gap;
			from = y - half - height * from;
			to = y + half - height * to;
			view->mVtxCoord(x + field_bc.x, from, field_bc.z);
			view->mVtxCoord(x + (width + field_bc.x), from, field_bc.z);
			view->mVtxCoord(x + (width + field_bc.x), to, field_bc.z);
			view->mVtxCoord(x + field_bc.x, to, field_bc.z);
		}
		else if (field_0c[bar + part].m08 > from && field_0c[bar + part].m08 < to)
		{
			fn_004968b2(view, bar, part + 1, from, field_0c[bar + part].m08);
			fn_004968b2(view, bar, part + 1, field_0c[bar + part].m08, to);
		}
		else
			fn_004968b2(view, bar, part + 1, from, to);
	}
}

// FUNCTION: STARFLEETOP 0x00496b97
void tFederationRedicle::fn_00496b97(tEntity *entity, tView3D *view, int value)
{
	g_0091a234 = value;
	fn_00496853();
	if (entity && view)
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24(entity);
		if (physical)
		{
			if (physical->fID != field_08)
			{
				field_08 = physical->fID;
				g_009172d8 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds();
			}
			view->mSetCameraMtx(gMatrix_00917250);
			view->mSetModelMtx(gMatrix_00917250);

			tPoint3 pos = physical->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
			gMatrix_0092f5b8.mTransform(pos);
			tPoint4 screen;
			gMatrix_0092f528.mTransform(screen, pos);
			float scale = 1.0f / screen.w;
			field_bc.x = screen.x * scale;
			field_bc.y = screen.y * scale;
			field_bc.z = 0.0f;

			tPoint3 edge = pos + tPoint3(entity->vfunction14(), 0.0f, 0.0f);
			gMatrix_0092f528.mTransform(screen, edge);
			g_0084ec50 = fabs(screen.x / screen.w - field_bc.x);
			if (g_0084ec50 < g_007a08d4)
				g_0084ec50 = g_007a08d4;
			else if (g_0084ec50 > field_04)
				g_0084ec50 = field_04;
			if (g_0084ec50 < g_007a08d0)
				g_00917238 = g_0084ec50;
			else
				g_00917238 = g_007a08d0;

			unsigned char zTest = view->mEnableZTest(0);
			if (g_0091a234)
				view->mPrimitiveTexID(g_0084ec54[g_0091a230 ? 1 : 2]);
			else
				view->mPrimitiveTexID(g_0084ec54[0]);
			tTargetRedicle *base = (tTargetRedicle *)this;
			view->mVtxColor(base->fn_004bcaa7() * 0.6f, base->fn_004bcaa7() * 0.6f, base->fn_004bcaa7() * 0.6f);

			float slide;
			float time = (tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() - g_009172d8) * g_007a08dc;
			if (time < 1.0f)
				slide = (1.0f - time) * g_007a08d8;
			else
				slide = 0.0f;

			view->mBeginPrimitive((ePrimitiveType)7);
			// MATCH-ONLY: each coordinate moved by a part of g_00917238 is in a local; passed
			// directly, a few loads and pushes around the calls come in another order.
			float x, y;
			view->mVtxTexCoord(g_00917298[0], g_00917298[1]);
			view->mVtxCoord(field_bc.x - g_0084ec50 - slide, field_bc.y - g_0084ec50, field_bc.z);
			view->mVtxTexCoord(g_00917298[2], g_00917298[1]);
			x = field_bc.x - g_0084ec50 - slide + g_00917238 * 0.4f;
			view->mVtxCoord(x, field_bc.y - g_0084ec50, field_bc.z);
			view->mVtxTexCoord(g_00917298[2], g_00917298[3]);
			x = field_bc.x - g_0084ec50 - slide + g_00917238 * 0.4f;
			y = field_bc.y - g_0084ec50 + g_00917238 * 0.25f;
			view->mVtxCoord(x, y, field_bc.z);
			view->mVtxTexCoord(g_00917298[0], g_00917298[3]);
			y = field_bc.y - g_0084ec50 + g_00917238 * 0.25f;
			view->mVtxCoord(field_bc.x - g_0084ec50 - slide, y, field_bc.z);

			view->mVtxTexCoord(g_00917298[0], g_00917298[1]);
			view->mVtxCoord(field_bc.x + g_0084ec50 + slide, field_bc.y - g_0084ec50, field_bc.z);
			view->mVtxTexCoord(g_00917298[2], g_00917298[1]);
			x = field_bc.x + g_0084ec50 + slide - g_00917238 * 0.4f;
			view->mVtxCoord(x, field_bc.y - g_0084ec50, field_bc.z);
			view->mVtxTexCoord(g_00917298[2], g_00917298[3]);
			x = field_bc.x + g_0084ec50 + slide - g_00917238 * 0.4f;
			y = field_bc.y - g_0084ec50 + g_00917238 * 0.25f;
			view->mVtxCoord(x, y, field_bc.z);
			view->mVtxTexCoord(g_00917298[0], g_00917298[3]);
			y = field_bc.y - g_0084ec50 + g_00917238 * 0.25f;
			view->mVtxCoord(field_bc.x + g_0084ec50 + slide, y, field_bc.z);

			view->mVtxTexCoord(g_00917298[0], g_00917298[1]);
			view->mVtxCoord(field_bc.x + g_0084ec50 + slide, field_bc.y + g_0084ec50, field_bc.z);
			view->mVtxTexCoord(g_00917298[2], g_00917298[1]);
			x = field_bc.x + g_0084ec50 + slide - g_00917238 * 0.4f;
			view->mVtxCoord(x, field_bc.y + g_0084ec50, field_bc.z);
			view->mVtxTexCoord(g_00917298[2], g_00917298[3]);
			x = field_bc.x + g_0084ec50 + slide - g_00917238 * 0.4f;
			y = field_bc.y + g_0084ec50 - g_00917238 * 0.25f;
			view->mVtxCoord(x, y, field_bc.z);
			view->mVtxTexCoord(g_00917298[0], g_00917298[3]);
			y = field_bc.y + g_0084ec50 - g_00917238 * 0.25f;
			view->mVtxCoord(field_bc.x + g_0084ec50 + slide, y, field_bc.z);

			view->mVtxTexCoord(g_00917298[0], g_00917298[1]);
			view->mVtxCoord(field_bc.x - g_0084ec50 - slide, field_bc.y + g_0084ec50, field_bc.z);
			view->mVtxTexCoord(g_00917298[2], g_00917298[1]);
			x = field_bc.x - g_0084ec50 - slide + g_00917238 * 0.4f;
			view->mVtxCoord(x, field_bc.y + g_0084ec50, field_bc.z);
			view->mVtxTexCoord(g_00917298[2], g_00917298[3]);
			x = field_bc.x - g_0084ec50 - slide + g_00917238 * 0.4f;
			y = field_bc.y + g_0084ec50 - g_00917238 * 0.25f;
			view->mVtxCoord(x, y, field_bc.z);
			view->mVtxTexCoord(g_00917298[0], g_00917298[3]);
			y = field_bc.y + g_0084ec50 - g_00917238 * 0.25f;
			view->mVtxCoord(field_bc.x - g_0084ec50 - slide, y, field_bc.z);
			view->mEndPrimitive();

			int i;
			for (i = 0; i < 2; i++)
			{
				field_0c[2 + i].fn_0049670b();
				field_0c[i].fn_0049670b();
			}
			for (i = 0; i < 4; i++)
			{
				field_0c[8 + i].fn_0049670b();
				field_0c[4 + i].fn_0049670b();
			}

			view->mPrimitiveTexID(0);
			view->mVtxColor(base->fn_004bcaa7() * g_00917240[0] * 0.6f, base->fn_004bcaa7() * g_00917240[1] * 0.6f, base->fn_004bcaa7() * g_00917240[2] * 0.6f);
			view->mBeginPrimitive((ePrimitiveType)7);
			fn_004968b2(view, 2, 0, 0.0f, 1.0f);
			fn_004968b2(view, 0, 0, 0.0f, 1.0f);
			fn_004968b2(view, 8, 0, 0.0f, 1.0f);
			fn_004968b2(view, 4, 0, 0.0f, 1.0f);
			view->mEndPrimitive();

			if (g_0091a234)
				view->mPrimitiveTexID(g_0084ec54[g_0091a230 ? 1 : 2]);
			else
				view->mPrimitiveTexID(g_0084ec54[0]);
			view->mVtxColor(base->fn_004bcaa7() * 0.6f, base->fn_004bcaa7() * 0.6f, base->fn_004bcaa7() * 0.6f);
			view->mBeginPrimitive((ePrimitiveType)7);
			for (i = 0; i < 2; i++)
			{
				field_9c[i].fn_004967a5();
				float x;
				if (i != 0)
					x = g_00917238 * 0.06f + 5.0f - g_0084ec50 - slide;
				else
					x = g_0084ec50 + slide - g_00917238 * 0.15f - (g_00917238 * 0.06f + 5.0f);
				x += field_bc.x;
				float gap = g_00917238 * 0.25f;
				float y = g_0084ec50 + field_bc.y - gap - (g_0084ec50 - gap) * field_9c[i].m0c * 2.0f;
				int other = (i - 1) & 1;
				if (!g_0091a234)
				{
					view->mVtxTexCoord(g_009172b8[other][0], g_009172b8[other][1]);
					view->mVtxCoord(x, y, field_bc.z);
					view->mVtxTexCoord(g_009172b8[i][0], g_009172b8[other][1]);
					view->mVtxCoord(x + g_00917238 * 0.15f, y, field_bc.z);
					view->mVtxTexCoord(g_009172b8[i][0], g_009172b8[i][1]);
					view->mVtxCoord(x + g_00917238 * 0.15f, y + g_00917238 * 0.085f, field_bc.z);
					view->mVtxTexCoord(g_009172b8[other][0], g_009172b8[i][1]);
					view->mVtxCoord(x, y + g_00917238 * 0.085f, field_bc.z);
				}
				else
				{
					view->mVtxTexCoord(g_009172c8[other][0], g_009172c8[other][1]);
					view->mVtxCoord(x, y, field_bc.z);
					view->mVtxTexCoord(g_009172c8[i][0], g_009172c8[other][1]);
					view->mVtxCoord(x + g_00917238 * 0.15f, y, field_bc.z);
					view->mVtxTexCoord(g_009172c8[i][0], g_009172c8[i][1]);
					view->mVtxCoord(x + g_00917238 * 0.15f, y + g_00917238 * 0.085f, field_bc.z);
					view->mVtxTexCoord(g_009172c8[other][0], g_009172c8[i][1]);
					view->mVtxCoord(x, y + g_00917238 * 0.085f, field_bc.z);
				}
			}
			view->mEndPrimitive();
			view->mEnableZTest(zTest);
			view->mSetCameraMtx(gMatrix_0092f5b8);
		}
	}
}

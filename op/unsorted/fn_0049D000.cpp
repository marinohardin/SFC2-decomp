// Unit:      unsorted/fn_0049D000.cpp
// Functions: 0x0049d08e to 0x0049d0bf, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_004b2b56_target.h"
#include "unsorted/tTargetRedicle.h"

#include "unsorted/tLyranBaseRedicle.h"	// the class; empty lines keep the line numbers




class tLyranOutlinedRedicle : public tLyranBaseRedicle
{
public:
	virtual void fn_00498ebf(tEntity *entity, tView3D *view, int value);
};

void fn_0049ca78();	// loads the crosshair textures

const float g_007a0ba8 = 64.0f;
const float g_007a0bac = 10.0f;

extern float g_0084f05c;	// the radius on the screen
extern long g_0084f060[3];	// the crosshair texture handles
extern float g_00917940;	// the size of a crosshair bar
extern tMatrix gMatrix_00917948;
extern tPoint2 g_00917a90[2];	// HYPOTHESIS: the texture coordinates of two opposite corners of a bar
extern char g_0091a230;	// HYPOTHESIS: a flag that picks one of the two noise textures
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: a global redicle at 0x00917908; its name is not known.
// FUNCTION: STARFLEETOP 0x0049d093
tLyranOutlinedRedicle g_00917908;

// HYPOTHESIS: the pointer tMyHud3D.cpp reaches the reticle through.
#define gObject_00917900_VALUE fn_emit_004b2b56( &g_00917908 )
// FUNCTION: STARFLEETOP 0x0049d0b4
tObject_004b2b56_target *gObject_00917900 = gObject_00917900_VALUE;

// FUNCTION: STARFLEETOP 0x0049d0bf
void tLyranOutlinedRedicle::fn_00498ebf(tEntity *entity, tView3D *view, int value)
{
	g_0091a234 = value;
	fn_0049ca78();
	if (entity && view)
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24(entity);
		if (physical)
		{
			view->mSetCameraMtx(gMatrix_00917948);
			view->mSetModelMtx(gMatrix_00917948);

			tPoint3 pos = physical->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
			gMatrix_0092f5b8.mTransform(pos);
			tPoint4 screen;
			gMatrix_0092f528.mTransform(screen, pos);
			float scale = 1.0f / screen.w;
			field_0c.x = screen.x * scale;
			field_0c.y = screen.y * scale;
			field_0c.z = 0.0f;

			tPoint3 edge = pos + tPoint3(entity->vfunction14(), 0.0f, 0.0f);
			gMatrix_0092f528.mTransform(screen, edge);
			g_0084f05c = fabs(screen.x / screen.w - field_0c.x);
			if (g_0084f05c < g_007a0bac)
				g_0084f05c = g_007a0bac;
			else if (g_0084f05c > field_04)
				g_0084f05c = field_04;
			if (g_0084f05c < g_007a0ba8)
				g_00917940 = g_0084f05c;
			else
				g_00917940 = g_007a0ba8;

			tMatrix matrix;
			matrix.mIdentity();
			matrix.mTranslate(field_0c.x, field_0c.y, field_0c.z);
			view->mSetModelMtx(matrix);

			unsigned char zTest = view->mEnableZTest(0);
			if (g_0091a234)
				view->mPrimitiveTexID(g_0084f060[g_0091a230 ? 1 : 2]);
			else
				view->mPrimitiveTexID(g_0084f060[0]);
			view->mVtxColor(fn_004bcaa7(), fn_004bcaa7(), fn_004bcaa7());
			for (int i = 0; i < 3; i++)
			{
				// MATCH-ONLY: y in a local; passed directly, the third vertex's x is stored
				// before the view is loaded for the call.
				float y;
				view->mSetModelMtx(matrix);
				view->mBeginPrimitive((ePrimitiveType)7);
				view->mVtxTexCoord(g_00917a90[0].u, g_00917a90[0].v);
				y = -(g_00917940 * 0.15f) - g_0084f05c;
				view->mVtxCoord(-g_00917940, y, 0.0f);
				view->mVtxTexCoord(g_00917a90[1].u, g_00917a90[0].v);
				y = -(g_00917940 * 0.15f) - g_0084f05c;
				view->mVtxCoord(g_00917940, y, 0.0f);
				view->mVtxTexCoord(g_00917a90[1].u, g_00917a90[1].v);
				y = g_00917940 * 0.15f - g_0084f05c;
				view->mVtxCoord(g_00917940, y, 0.0f);
				view->mVtxTexCoord(g_00917a90[0].u, g_00917a90[1].v);
				y = g_00917940 * 0.15f - g_0084f05c;
				view->mVtxCoord(-g_00917940, y, 0.0f);
				view->mEndPrimitive();
				matrix.mRotZRadians(kPi * 0.66f);
			}
			view->mEnableZTest(zTest);
			view->mSetCameraMtx(gMatrix_0092f5b8);
		}
	}
}

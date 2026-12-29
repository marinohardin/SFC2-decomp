// Unit:      unsorted/tState_Namespace_Tactical__tState_Tactical_004BA05B.cpp
// Functions: 0x004ba05b to 0x004baeb1, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>
#include "unsorted/fn_009199c8_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tIndividualShipSystemList.h"
#include "unsorted/tObject_00918888.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tState_Tactical.h"

void __fastcall fn_004afb67(void *self, int, int value);
void __fastcall fn_004afbeb(void *self, int, int key, const tPoint4 *value);
void __fastcall fn_004afc87(void *self, int, int first, int second);
void __fastcall fn_004afcf1(void *self);

extern tEntityMgr g_008e1060;
extern char g_00917e74;
extern fn_009199c8_object *g_009199c8;
extern int g_009186bc;
// HYPOTHESIS: the distance from the camera's target within which other entities are listed.
extern float g_0085358c;
// The effects' clock, and its value at the frame before.
extern float g_0092f61c;
extern float g_0085366c;
// HYPOTHESIS: a flag that picks one of the two noise textures; it flips every frame.
extern bool g_0091a230;
extern tMatrix gMatrix_00919ff0;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
// HYPOTHESIS: a texture's number, as unsorted/tMyHud3D.cpp declares it.
extern int gObject_0092f600;
// Two names a ship's field_87d is compared with.
extern const char g_0083b39c[];
extern const char g_0083b3ac[];

// The view's field of view in degrees, and its near and far distances, as in
// unsorted/fn_004B9000.cpp.
const float g_007a170c = 30.0f;
const float g_007a1710 = 1.0f;
const float g_007a1714 = 30000.0f;

// 1.5 * 2^32: adding it leaves the number in the double's low dword, with 20 bits of fraction.
static const double kFloatToFixed = 6442450944.0;	// 0x007a1718

// MATCH-ONLY: the three appending functions are claimed as free __fastcall functions with a dummy
// edx argument, which would load edx here; the original calls them as members of the array.
typedef void (fn_004afa40_Array::*tAppendWord)(int value);
static inline tAppendWord AppendWord(void (__fastcall *function)(void *, int, int))
{
	union
	{
		void (__fastcall *function)(void *, int, int);
		tAppendWord member;
	} append;
	append.function = function;
	return append.member;
}

typedef void (fn_004afa40_Array::*tAppendPair)(int first, int second);
static inline tAppendPair AppendPair(void (__fastcall *function)(void *, int, int, int))
{
	union
	{
		void (__fastcall *function)(void *, int, int, int);
		tAppendPair member;
	} append;
	append.function = function;
	return append.member;
}

typedef void (fn_004afa40_Array::*tAppendPoint)(int key, const tPoint4 *value);
static inline tAppendPoint AppendPoint(void (__fastcall *function)(void *, int, int, const tPoint4 *))
{
	union
	{
		void (__fastcall *function)(void *, int, int, const tPoint4 *);
		tAppendPoint member;
	} append;
	append.function = function;
	return append.member;
}

// HYPOTHESIS: an inline helper: the radius an entity is tested against the view with; two kinds of
// ship have a fixed one.
// MATCH-ONLY: __forceinline: as a plain inline function it stays a call here.
static __forceinline float InlineViewRadius(tEntity *entity, float radius)
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0(entity);
	if (ship)
	{
		const char *name = ship->field_87d;
		if (strcmp(name, g_0083b3ac) == 0)
			return 375.0f;
		if (strcmp(name, g_0083b39c) == 0)
			return 500.0f;
	}
	return radius;
}

// MATCH-ONLY: 0x00469e2a is claimed as a void member of tGameState; the original calls it without
// loading ecx and tests al.
typedef bool (*tStateTest)();
static inline tStateTest StateTest(void (tGameState::*function)())
{
	union
	{
		void (tGameState::*function)();
		tStateTest test;
	} state;
	state.function = function;
	return state.test;
}

// MATCH-ONLY: slot 110 of tShipSystems is declared void, as its exact override 0x0044cf69 is
// claimed; the original uses its result, so the call goes through this view of the slots (counted
// from 1, as tShipSystems counts them). A call through a function pointer would give the function
// an ebp frame the original does not have.
class tShipSystems_slots
{
public:
	virtual void vfunction1(); virtual void vfunction2(); virtual void vfunction3();
	virtual void vfunction4(); virtual void vfunction5(); virtual void vfunction6();
	virtual void vfunction7(); virtual void vfunction8(); virtual void vfunction9();
	virtual void vfunction10(); virtual void vfunction11(); virtual void vfunction12();
	virtual void vfunction13(); virtual void vfunction14(); virtual void vfunction15();
	virtual void vfunction16(); virtual void vfunction17(); virtual void vfunction18();
	virtual void vfunction19(); virtual void vfunction20(); virtual void vfunction21();
	virtual void vfunction22(); virtual void vfunction23(); virtual void vfunction24();
	virtual void vfunction25(); virtual void vfunction26(); virtual void vfunction27();
	virtual void vfunction28(); virtual void vfunction29(); virtual void vfunction30();
	virtual void vfunction31(); virtual void vfunction32(); virtual void vfunction33();
	virtual void vfunction34(); virtual void vfunction35(); virtual void vfunction36();
	virtual void vfunction37(); virtual void vfunction38(); virtual void vfunction39();
	virtual void vfunction40(); virtual void vfunction41(); virtual void vfunction42();
	virtual void vfunction43(); virtual void vfunction44(); virtual void vfunction45();
	virtual void vfunction46(); virtual void vfunction47(); virtual void vfunction48();
	virtual void vfunction49(); virtual void vfunction50(); virtual void vfunction51();
	virtual void vfunction52(); virtual void vfunction53(); virtual void vfunction54();
	virtual void vfunction55(); virtual void vfunction56(); virtual void vfunction57();
	virtual void vfunction58(); virtual void vfunction59(); virtual void vfunction60();
	virtual void vfunction61(); virtual void vfunction62(); virtual void vfunction63();
	virtual void vfunction64(); virtual void vfunction65(); virtual void vfunction66();
	virtual void vfunction67(); virtual void vfunction68(); virtual void vfunction69();
	virtual void vfunction70(); virtual void vfunction71(); virtual void vfunction72();
	virtual void vfunction73(); virtual void vfunction74(); virtual void vfunction75();
	virtual void vfunction76(); virtual void vfunction77(); virtual void vfunction78();
	virtual void vfunction79(); virtual void vfunction80(); virtual void vfunction81();
	virtual void vfunction82(); virtual void vfunction83(); virtual void vfunction84();
	virtual void vfunction85(); virtual void vfunction86(); virtual void vfunction87();
	virtual void vfunction88(); virtual void vfunction89(); virtual void vfunction90();
	virtual void vfunction91(); virtual void vfunction92(); virtual void vfunction93();
	virtual void vfunction94(); virtual void vfunction95(); virtual void vfunction96();
	virtual void vfunction97(); virtual void vfunction98(); virtual void vfunction99();
	virtual void vfunction100(); virtual void vfunction101(); virtual void vfunction102();
	virtual void vfunction103(); virtual void vfunction104(); virtual void vfunction105();
	virtual void vfunction106(); virtual void vfunction107(); virtual void vfunction108();
	virtual void vfunction109(); virtual void vfunction110();
	virtual int vfunction111(int param_1);
};

// HYPOTHESIS: the parameter type, from the call in 0x004ba9eb.
void fn_004bac62(tView3D *view);
float fn_004baeb1(float x);
void fn_004ba2a5(fn_004afa40_Array *list, const tPoint3 *point, float range);
bool fn_004ba502(const tPoint3 *point1, float range1, const tPoint3 *point2, float range2);

// The 0x40-byte light tView3D::mSetLightDescription takes and tEntity::vfunction22 fills.
#define TGLLIGHTDESC_NO_CONSTRUCTOR	// MATCH-ONLY: the lights below are built without a call
#include "unsorted/tGLLightDesc.h"












namespace tState_Namespace_Tactical
{

// Sorts the entities near the camera's target into the state's lists for this frame: field_428 has
// them all, field_458 those with property bit 2, field_440 those in view with their depth,
// field_434 the ones in view of some kinds, field_44c those out of view with their screen point.
// The argument is not read.
// FUNCTION: STARFLEETOP 0x004ba05b
void tState_Tactical::fn_004ba05b(int *param_1)
{
	((int *)&field_428)[1] = 0;
	((int *)&field_434)[1] = 0;
	((int *)&field_440)[1] = 0;
	((int *)&field_44c)[1] = 0;
	((int *)&field_458)[1] = 0;
	tPoint3 target;
	if (((tCameraMgr *)gObject_00918888)->vfunction7(&target))
		fn_004ba2a5(&field_428, &target, g_0085358c);

	int count = ((int *)&field_428)[1];
	tEntity **entities = *(tEntity ***)&field_428;
	int i;
	for (i = 0; i < count; i++)
	{
		tEntity *entity = entities[i];
		if (entity->fProperties & 4)
			(field_458.*AppendWord(fn_004afb67))((int)entity);
		else
		{
			tPoint3 pos;
			tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_004249c0(entity);
			if (physical)
				pos = physical->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
			else
				pos = entity->fCurrPos;
			tPoint4 screen;
			field_2d8.mTransform(screen, pos);
			float radius = entity->vfunction14();
			if (((fn_0092f478_object *)field_360)->fn_004aff50(pos, InlineViewRadius(entity, radius)))
			{
				union
				{
					double number;
					int fixed;
				} depth;
				depth.number = screen.z / screen.w + kFloatToFixed;
				(field_440.*AppendPair(fn_004afc87))((int)entity, depth.fixed);
				if (g_008e1060.fn_004249c0(entity) || entity->vfunction18() == 0x14 || entity->vfunction18() == 3)
					(field_434.*AppendWord(fn_004afb67))((int)entity);
			}
			else if (g_008e1060.fn_004249c0(entity)
				|| ((entity->vfunction18() == 3 || entity->vfunction18() == 0x17)
					&& g_008e1060.mGetPlayersControledEntity()
					&& g_008e1060.mGetDistanceFromEntities(entity, g_008e1060.mGetPlayersControledEntity()) < 150.0f))
				(field_44c.*AppendPoint(fn_004afbeb))((int)entity, &screen);
		}
	}

	fn_004afcf1(&field_440);
	count = ((int *)&field_440)[1];
	tEntity *(*sorted)[2] = *(tEntity *(**)[2])&field_440;
	for (i = 0; i < count; i++)
		fn_004b9e11(sorted[i][0]);
}

}	// namespace tState_Namespace_Tactical

// Lists the entities to draw: those with property bit 2, the ships the player's own ship sees well
// enough (all of them with no player's ship, or while 0x00917e74 is set), and the other entities
// that are of class bit 4 or within a squared distance of the point.
// HYPOTHESIS: the parameter types, from the call in 0x004ba05b.
// FUNCTION: STARFLEETOP 0x004ba2a5
void fn_004ba2a5(fn_004afa40_Array *list, const tPoint3 *point, float range)
{
	for (tEntity *entity = g_008e1060.fn_0055f269(); entity; entity = entity->fPrev)
	{
		if (!(entity->fProperties & 1))
			continue;
		if (entity->fProperties & 4)
			(list->*AppendWord(fn_004afb67))((int)entity);
		else
		{
			tEntity *ship = g_008e1060.fn_004249c0(entity);
			if (ship)
			{
				tEntityShip *player = (tEntityShip *)g_008e1060.fn_004249c0(g_008e1060.mGetPlayersControledEntity());
				if ((player && player->vfunction71(ship) < 13) || g_00917e74 == 1 || !player)
					(list->*AppendWord(fn_004afb67))((int)entity);
			}
			else
			{
				if (!(entity->fClassification & 0x10))
				{
					tPoint3 d = *point - entity->fCurrPos;
					if (d * d > range)
						continue;
				}
				(list->*AppendWord(fn_004afb67))((int)entity);
			}
		}
	}
}

namespace tState_Namespace_Tactical
{

// Sets the view's lights for an object at a point: light 0 shines from the first entity of kind
// 0x16, the lights from 2 up are the ones the entities give off that reach the object, and the
// first light left over is switched off.
// FUNCTION: STARFLEETOP 0x004ba357
void tState_Tactical::fn_004ba357(tView3D *view, tPoint3 point, float radius)
{
	if (view->mGetMaxNumLights() < 1)
		return;

	tGLLightDesc light;
	tEntity *entity;
	for (entity = g_008e1060.fn_0055f269(); entity; entity = entity->fPrev)
	{
		if (entity->vfunction18() == 0x16)
		{
			// HYPOTHESIS: a second test of the pointer; the original makes it here.
			if (entity)
			{
				light.field_00 = 0;
				light.field_1c.mSet(1.0f, 1.0f, 1.0f);
				light.field_04 = point - (entity->fCurrPos + tPoint3(0.0f, 0.0f, -2.5f));
				light.field_04.mNormalize();
				light.field_28 = (view->mGetCaps() & 0x20) ? 1.5f : 4.0f;
				view->mSetLightDescription(0, light);
				view->mEnableLight(0, true);
			}
			break;
		}
	}

	unsigned long index = 2;
	for (entity = g_008e1060.fn_0055f269(); entity && index < view->mGetMaxNumLights(); entity = entity->fPrev)
	{
		for (unsigned i = 0; i < entity->vfunction21() && index < view->mGetMaxNumLights(); i++)
		{
			entity->vfunction22(i, &light);
			if (light.field_00 == 0 || fn_004ba502(&light.field_10, light.field_28, &point, radius))
			{
				view->mSetLightDescription(index, light);
				view->mEnableLight(index++, true);
			}
		}
	}
	if (index < view->mGetMaxNumLights())
		view->mEnableLight(index, false);
}

}	// namespace tState_Namespace_Tactical

// Whether the boxes around two points, each reaching its range along every axis, overlap.
// FUNCTION: STARFLEETOP 0x004ba502
bool fn_004ba502(const tPoint3 *point1, float range1, const tPoint3 *point2, float range2)
{
	if (point1->x + range1 < point2->x - range2 || point2->x + range2 < point1->x - range1
		|| point1->x - range2 > point2->x + range2 || point2->x - range2 > point1->x + range1)
		return false;
	if (point1->y + range1 < point2->y - range2 || point2->y + range2 < point1->y - range1
		|| point1->y - range2 > point2->y + range2 || point2->y - range2 > point1->y + range1)
		return false;
	if (point1->z + range1 < point2->z - range2 || point2->z + range2 < point1->z - range1
		|| point1->z - range2 > point2->z + range2 || point2->z - range2 > point1->z + range1)
		return false;
	return true;
}

namespace tState_Namespace_Tactical
{

// Draws the entities of the state's lists: sets two fixed lights, then for those with property
// bit 2 and for the ones in view, sets the lights that reach the entity and has it draw itself.
// FUNCTION: STARFLEETOP 0x004ba5ea
void tState_Tactical::fn_004ba5ea(int *param_1)
{
	tView3D *view = (tView3D *)param_1;
	view->mEnableGlobalBlend(false);

	tGLLightDesc light;
	light.field_00 = 0;
	light.field_1c.mSet(1.0f, 1.0f, 1.0f);
	light.field_04.mSet(1.0f, 0.0f, -0.15f);
	light.field_04.mNormalize();
	light.field_28 = (view->mGetCaps() & 0x20) ? 1.5f : 2.0f;
	view->mSetLightDescription(0, light);
	view->mEnableLight(0, true);

	light.field_1c.mSet(1.0f, 1.0f, 1.0f);
	light.field_04.mSet(0.0f, 0.0f, 1.0f);
	light.field_28 = 0.25f;
	view->mSetLightDescription(1, light);
	view->mEnableLight(1, true);

	int count = ((int *)&field_458)[1];
	tEntity **entities = *(tEntity ***)&field_458;
	int i;
	for (i = 0; i < count; i++)
	{
		tPoint3 pos(0.0f, 0.0f, 0.0f);
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24(entities[i]);
		if (physical)
			pos = physical->vfunction29(pos, false);
		else
			pos = entities[i]->fCurrPos;
		fn_004ba357(view, pos, entities[i]->vfunction14());
		entities[i]->vfunction4((tObject_00413ac3_arg *)view);
	}

	count = ((int *)&field_440)[1];
	tEntity *(*sorted)[2] = *(tEntity *(**)[2])&field_440;
	for (i = 0; i < count; i++)
	{
		tPoint3 pos(0.0f, 0.0f, 0.0f);
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24(sorted[i][0]);
		if (physical)
			pos = physical->vfunction29(pos, false);
		else
			pos = sorted[i][0]->fCurrPos;
		fn_004ba357(view, pos, sorted[i][0]->vfunction14());
		sorted[i][0]->vfunction4((tObject_00413ac3_arg *)view);
	}
}

// Draws the overlays of the object at 0x009199c8 while they are switched on: one for each ship in
// view, one for each entity of kind 0x14, and those of the player's own ship and of its systems of
// kind 0x15.
// FUNCTION: STARFLEETOP 0x004ba7c7
void tState_Tactical::fn_004ba7c7(int *param_1)
{
	if (g_009186bc <= 0)
		return;

	tView3D *view = (tView3D *)param_1;
	unsigned int shadeMode = view->mSetShadeMode(3);
	unsigned int cullMode = view->mSetCullMode(0);
	view->mEnableZWriteAndTest(true);
	view->mEnableZWrite(false);
	tEntityShip *player = (tEntityShip *)g_008e1060.fn_004249c0(g_008e1060.mGetPlayersControledEntity());

	view->mEnableGlobalBlend(true);
	view->mSetShadeMode(5);
	int count = ((int *)&field_434)[1];
	tEntity **entities = *(tEntity ***)&field_434;
	int i;
	for (i = 0; i < count; i++)
	{
		tEntity *ship = g_008e1060.fn_004249c0(entities[i]);
		if (ship)
			g_009199c8->vfunction1(ship, view);
	}

	view->mEnableGlobalBlend(true);
	view->mSetShadeMode(3);
	for (i = 0; i < count; i++)
	{
		tEntity *entity = entities[i];
		if (entity && entity->vfunction18() == 0x14)
			g_009199c8->vfunction2(entity, view);
	}

	if (player)
	{
		tIndividualShipSystemList *systems = ((tShipSystems *)player->field_ad4)->vfunction147();
		tIndividualShipSystem *system = (tIndividualShipSystem *)systems->vfunction3();
		view->mEnableGlobalBlend(true);
		view->mSetShadeMode(3);
		while (system)
		{
			if (system->vfunction13() == 0x15)
				g_009199c8->vfunction4(player, system, view);
			system = (tIndividualShipSystem *)systems->mGetNextListMember((tListMember *)system);
		}

		view->mEnableGlobalBlend(true);
		view->mSetShadeMode(3);
		g_009199c8->vfunction3(player, view);

		view->mEnableGlobalBlend(true);
		view->mSetShadeMode(3);
		g_009199c8->vfunction5(player, view);

		// The original sets the modes for the entity with the ship's own ID and draws nothing.
		if (g_008e1060.mFindID(player->vfunction12()))
		{
			view->mEnableGlobalBlend(true);
			view->mSetShadeMode(3);
		}
	}

	view->mEnableGlobalBlend(false);
	view->mEnableZWrite(true);
	view->mEnableZWriteAndTest(true);
	view->mSetCullMode(cullMode);
	view->mSetShadeMode(shadeMode);
}

// Draws, in screen coordinates, what the object at 0x009199c8 shows for the player's own ship and
// for the entity under the mouse, then puts the view's modes and perspective back.
// FUNCTION: STARFLEETOP 0x004ba9eb
void tState_Tactical::fn_004ba9eb(int *param_1)
{
	if (g_009186bc <= 0)
		return;

	tView3D *view = (tView3D *)param_1;
	view->mSetOrtho((float)field_1f0[0], (float)field_1f0[1], (float)field_1f0[2], (float)field_1f0[3], -1.0f, 1.0f);
	unsigned int shadeMode = view->mSetShadeMode(3);
	unsigned int cullMode = view->mSetCullMode(0);
	view->mEnableZWriteAndTest(false);
	tEntity *player = g_008e1060.fn_004249c0(g_008e1060.mGetPlayersControledEntity());
	view->mEnableGlobalBlend(true);
	view->mSetShadeMode(3);

	if (player && (view->mGetCaps() & 0x20))
	{
		tEntity *entity = g_008e1060.mFindID(player->vfunction12());
		if (entity && ((fn_0092f478_object *)field_360)->fn_004aff50(entity->fCurrPos, entity->vfunction14()))
		{
			tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0(player);
			if (ship && ship->field_ad4)
			{
				int value = ((tShipSystems_slots *)ship->field_ad4)->vfunction111(0);
				if (((tShipSystems *)ship->field_ad4)->vfunction43())
					g_009199c8->vfunction10(entity, view, false, value);
				else
					g_009199c8->vfunction10(entity, view, false, value + 5);
			}
			else
				g_009199c8->vfunction10(entity, view, false, 0);
		}

		if (!fn_004ad89d())
		{
			int *hit = fn_004ad878();
			if (hit)
			{
				int id = hit[6];
				if (id != player->vfunction12())
				{
					tEntity *other = g_008e1060.mFindID(id);
					if (other && ((fn_0092f478_object *)field_360)->fn_004aff50(other->fCurrPos, other->vfunction14()))
						g_009199c8->vfunction10(other, view, true, 0);
				}
			}
		}
	}

	g_0085366c = g_0092f61c;
	g_0091a230 = !g_0091a230;
	view->mEnableGlobalBlend(false);
	view->mEnableZWriteAndTest(true);
	view->mSetCullMode(cullMode);
	view->mSetShadeMode(shadeMode);
	if (StateTest(&tGameState::fn_00469e2a)() && !fn_004adc52())
		fn_004bac62(view);
	view->mSetPerspective(g_007a170c, g_007a1710, g_007a1714);
}

}	// namespace tState_Namespace_Tactical

// Draws a textured rectangle, 128 by 48, around the place on the screen of the point 100 units
// along the z axis.
// FUNCTION: STARFLEETOP 0x004bac62
void fn_004bac62(tView3D *view)
{
	view->mSetCameraMtx(gMatrix_00919ff0);
	view->mSetModelMtx(gMatrix_00919ff0);
	unsigned int shadeMode = view->mSetShadeMode(3);
	unsigned int cullMode = view->mSetCullMode(0);
	view->mEnableGlobalBlend(true);
	view->mEnableZWriteAndTest(false);
	view->mPrimitiveTexID(gObject_0092f600);
	view->mVtxColor(1.0f, 1.0f, 1.0f);

	tPoint4 screen;
	gMatrix_0092f528.mTransform(screen, tPoint3(0.0f, 0.0f, 100.0f));
	float scale = 1.0f / screen.w;
	tPoint2 center;
	center.x = screen.x * scale;
	center.y = screen.y * scale;

	// Left, top, right and bottom in the texture.
	float coords[4] = { fn_004baeb1(70.0f), fn_004baeb1(51.0f), fn_004baeb1(187.0f), fn_004baeb1(18.0f) };

	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(coords[0], coords[1]);
	view->mVtxCoord(center.x - 64.0f, center.y - 24.0f, 0.0f);
	view->mVtxTexCoord(coords[2], coords[1]);
	view->mVtxCoord(center.x + 64.0f, center.y - 24.0f, 0.0f);
	view->mVtxTexCoord(coords[2], coords[3]);
	view->mVtxCoord(center.x + 64.0f, center.y + 24.0f, 0.0f);
	view->mVtxTexCoord(coords[0], coords[3]);
	view->mVtxCoord(center.x - 64.0f, center.y + 24.0f, 0.0f);
	view->mEndPrimitive();

	view->mEnableZWriteAndTest(true);
	view->mSetCullMode(cullMode);
	view->mSetShadeMode(shadeMode);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}

// A position in texels as a texture coordinate, in a texture whose last texel is 255.
// HYPOTHESIS: the original reads its 1/255 at 0x007a0988, not the pooled literal; the
// instructions are the same. Naming the constant as an extern swaps the two operands.
// FUNCTION: STARFLEETOP 0x004baeb1
float fn_004baeb1(float x)
{
	return x * (1.0f / 255.0f);
}

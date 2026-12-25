// Unit:      unsorted/fn_004BA000.cpp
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
// Two names a ship's field_87d is compared with.
extern const char g_0083b39c[];
extern const char g_0083b3ac[];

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

void fn_004ba2a5(fn_004afa40_Array *list, const tPoint3 *point, float range);
bool fn_004ba502(const tPoint3 *point1, float range1, const tPoint3 *point2, float range2);

// The 0x40-byte light tView3D::mSetLightDescription takes and tEntity::vfunction22 fills. No
// member is named in the exe, so the fields carry their offsets.
// HYPOTHESIS: the types, from the copy in 0x006a9ab0 and the uses in 0x004ba357.
class tGLLightDesc
{
public:
	int field_00;		// the type: 0 has a direction and no position
	tPoint3 field_04;	// the direction
	tPoint3 field_10;	// the position
	tPoint3 field_1c;	// the colour
	float field_28;		// the range
	int field_2c[5];
};
typedef char tGLLightDesc_size_is_0x40[sizeof(tGLLightDesc) == 0x40 ? 1 : -1];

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

}	// namespace tState_Namespace_Tactical

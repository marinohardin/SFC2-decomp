// Unit:      unsorted/fn_004BA000.cpp
// Functions: 0x004ba05b to 0x004baeb1, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_00918888.h"
#include "unsorted/tState_Tactical.h"

void __fastcall fn_004afb67(void *self, int, int value);
void __fastcall fn_004afbeb(void *self, int, int key, const tPoint4 *value);
void __fastcall fn_004afc87(void *self, int, int first, int second);
void __fastcall fn_004afcf1(void *self);

extern tEntityMgr g_008e1060;
extern char g_00917e74;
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

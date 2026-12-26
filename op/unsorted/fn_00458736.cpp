#include "Tiger/tcrandsequence.h"

// HYPOTHESIS: six pairs of a key and a value.
extern int g_00842c40[6][2];

// The class is in unsorted/fn_004587a5_Object.h; empty lines keep the line numbers.
#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tObject_0092deb4.h"
#include "Source/entity/entity_physical.h"
#include "Source/shipsys/tractor.h"
#include "unsorted/fn_0051d5d9_Holder.h"
#include "unsorted/tEntityNameManager.h"
#include "unsorted/tShipSpecManager.h"
#include "unsorted/fn_00426e9b_Class.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tNetControl.h"
#include "unsorted/fn_0090be9c_type.h"






// FUNCTION: STARFLEETOP 0x00458740
// FUNCTION: STARFLEETOP 0x00458736
fn_004587a5_Object g_0090bf18;

// FUNCTION: STARFLEETOP 0x00458780
int* fn_00458780(int key)
{
	for (int i = 0; i < 6; i++) {
		if (g_00842c40[i][0] == key)
			return &g_00842c40[i][1];
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x004587a5
fn_004587a5_Object::fn_004587a5_Object()
{
	m01 = 0;
	m04 = 1;
	m08 = 0;
	m0c = 0;
	m12 = 0;
}

// MATCH-ONLY: the manifest reads a global's definition only without parentheses, so the bit size
// that selects the constructor is a typed constant instead of a cast argument.
const int8u kBitSize_0090bea0 = 31;
// FUNCTION: STARFLEETOP 0x004587dd
// FUNCTION: STARFLEETOP 0x004587cc
tCRandomSequence g_0090bea0 = kBitSize_0090bea0;
// FUNCTION: STARFLEETOP 0x0045880c
// FUNCTION: STARFLEETOP 0x004587fd
tCRandomSequence g_0090be68;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00458842 is not defined in a unit yet.
void fn_00458842();

// FUNCTION: STARFLEETOP 0x00458836
void fn_00458836()
{
	atexit(fn_00458842);
}

extern tEntityMgr g_008e1060;
extern tObject_00455897 *g_0090be5c;	// the tractor clumps
extern float g_0090bee0;	// the frame's time

void fn_0050c7c6();	// HYPOTHESIS: 0x004589a0 calls it with no arguments

extern fn_0051d5d9_Holder g_0096e7c8;
extern tEntityNameManager g_008f5118;
extern tShipSpecManager g_008949a0;
extern fn_00426e9b_Class *g_0090be60;
extern tNetControl g_008f5b98;

// Sets the game's objects up: the random numbers, the network, the ship list, the names, the
// teams and the object at 0x0090bed4.
// FUNCTION: STARFLEETOP 0x0045884c
bool fn_004587a5_Object::fn_0045884c()
{
	static tObject_0040ce21 report("Starting a new day?");
	g_0090be9c = (fn_0090be9c_type *)&g_0090bea0;
	g_008f5b98.fn_004315ee();
	g_008949a0.fn_00407a31("assets/specs", "shiplist.txt");
	g_008f5118.fn_00424cfa();
	g_0090be60 = new fn_00426e9b_Class;
	g_p0090bed4 = new fn_0090bed4_Object;
	g_0090be5c = 0;
	m10[0] = 1;
	m10[1] = 0;
	return true;
}

// FUNCTION: STARFLEETOP 0x00458928
void fn_004587a5_Object::fn_00458928()
{
	g_0096e7c8.fn_0051d5d9();
	g_008f5118.fn_00424d0d();
	g_008949a0.mDeleteListMembers();
	g_008e1060.fn_00423831();
	fn_0045a720();
	if (g_0090be60)
	{
		fn_00426e9b_Class *object = g_0090be60;
		if (object)
		{
			object->fn_00426ecd();
			operator delete(object);
		}
		g_0090be60 = 0;
	}
	if (g_p0090bed4)
	{
		delete g_p0090bed4;
		g_p0090bed4 = 0;
	}
	g_008f5b98.fn_004316cf();
}

// FUNCTION: STARFLEETOP 0x004589a0
int fn_004587a5_Object::fn_004589a0()
{
	if (m01)
	{
		fn_0050c7c6();
		static tObject_0040ce21 report("Run Run NeverStop");
		float elapsed = g_0090bee0;
		tEntity *entity = g_008e1060.fn_0055f269();
		if (g_0090be5c)
		{
			tObject_0045565f **items = g_0090be5c->field_0x0;
			int count = g_0090be5c->field_0x4;
			for (int i = 0; i < count; i++)
			{
				if (items[i]->field_0x4)
					items[i]->fn_004556aa(elapsed);
			}
		}
		while (entity)
		{
			tEntity *next = entity->fPrev;
			entity->vfunction6(elapsed);
			entity = next;
		}
		fn_0045a4f9();
		entity = g_008e1060.fn_0055f269();
		while (entity)
		{
			tEntity *next = entity->fPrev;
			if (!entity->fIsAlive)
			{
				tID id = entity->fID;
				if (entity->fClassification & 1)
				{
					static tObject_0040ce21 zap("Zapppp!");
					((tPhysicalEntity *)entity)->vfunction52();
				}
				int index = gObject_0092deb4->vfunction14(id);
				if (index != -1)
				{
					gObject_0092deb4->vfunction15(index);
					gObject_0092deb4->vfunction82(100, index);
				}
				g_008e1060.fn_004237b0(id);
				if (id == ((tObject_00525081 *)&g_008e1060)->fn_00525081())
					g_008e1060.mMarkIDasControledByPlayer(-1);
			}
			entity = next;
		}
	}
	return 0;
}

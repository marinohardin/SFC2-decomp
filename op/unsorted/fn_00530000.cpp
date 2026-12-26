// Unit:      unsorted/fn_00530000.cpp
// Functions: 0x005306c2 to 0x00530a10, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Tiger/tvectormath.h"
#include "unsorted/C_00530b76.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/fn_004255b5_class.h"
#include "unsorted/fn_00534212_Object.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kAdjustSpeed.h"
#include "unsorted/tNetMsg_kDisplayInGameMessage.h"
#include "unsorted/tObject_008f5170.h"
#include "unsorted/tObject_0096ed60.h"

// HYPOTHESIS: the object at 0x008e1060 is the entity manager.
extern tEntityMgr g_008e1060;

// HYPOTHESIS: 128 objects, each made the first time 0x00530a10 is given its index.
extern fn_00534212_Object *g_0096f0d8[128];

void fn_00530a10(int a1, int a2);
void fn_00530a98(int a1);
void fn_00530ae0(int a1);
void fn_00530b28(int a1);

// HYPOTHESIS: the class of this constructor is unknown: four IDs or indexes set to -1, a number
// set to 1000, a script name and four fields set to zero.
class C_005306c2
{
public:
	C_005306c2();

	int m_000;
	int m_004;
	int m_008;
	int m_00c;
	int m_010;
	std::string m_014;
	int m_024;
	int m_028;
	char m_02c;
	char m_02d;
};

// FUNCTION: STARFLEETOP 0x005306c2
C_005306c2::C_005306c2()
{
	m_000 = -1;
	m_004 = -1;
	m_008 = -1;
	m_00c = -1;
	m_010 = 1000;
	m_014 = "BogusMissionTitle.scr";
	m_024 = 0;
	m_028 = 0;
	m_02c = 0;
	m_02d = 0;
}

// HYPOTHESIS: returns what slot 13 of the first entity in the map cell of a point gives, and zero
// for an empty cell.
// FUNCTION: STARFLEETOP 0x00530736
float fn_00530736(const tPoint3 *aPoint)
{
	float result = 0.0f;
	unsigned int col, row;
	((fn_004255b5_class *)&gObject_008f5170)->fn_004259bd(aPoint->x, aPoint->y, &col, &row);
	void ***list = (void ***)gObject_008f5170.fn_00425726(col, row);
	if (list && *list)
	{
		tEntity *entity = (tEntity *)(*list)[0];
		if (entity)
		{
			tEntity *found = (tEntity *)g_008e1060.fn_00424a24(entity);
			if (found)
				result = found->vfunction14();
		}
	}
	return result;
}

// HYPOTHESIS: a tenth of the gap between two spheres, zero when they overlap.
// FUNCTION: STARFLEETOP 0x005307a0
float fn_005307a0(const tPoint3 &aFirst, float aFirstRadius, const tPoint3 &aSecond, float aSecondRadius)
{
	float gap = (aFirst - aSecond).mLength() - aFirstRadius - aSecondRadius;
	if (gap < 0.0)
		gap = 0.0f;
	return gap * 0.1f;
}

// HYPOTHESIS: queues a kAdjustSpeedAbs message for an entity. The symbol table calls this
// tNetMsg_kAdjustSpeed::~tNetMsg_kAdjustSpeed, from the message's vtable, but it takes two
// arguments and reads no object.
// FUNCTION: STARFLEETOP 0x005307d9
void fn_005307d9(tEntity *aEntity, float aSpeed)
{
	tNetMsg_kAdjustSpeed msg;
	msg.field_0x4 = aSpeed;
	gNetControl.mQueueMsg(&msg, tNetMsg::kAdjustSpeedAbs, aEntity->fID, 300.0);
}

// HYPOTHESIS: queues every line of a text as a tNetMsg_kDisplayInGameMessage, to one player when
// aPlayer is found and to the player 0x004324ab gives otherwise. The symbol table calls this
// tNetMsg::~tNetMsg, from the message's vtable, but it takes four arguments. No object is read,
// so it could also be a member of a class that is not known.
// FUNCTION: STARFLEETOP 0x0053080e
void __stdcall fn_0053080e(int aPlayer, const char *aText, int a3, int a4)
{
	if (gNetControl.fn_004317c3())
	{
		c_0043127f_node *player = gNetControl.fn_00431523(aPlayer);
		std::string text(aText);
		C_00530b76 lines;

		lines.fn_00530c03(text);

		for (int i = 0; i < lines.m_000; i++)
		{
			tNetMsg_kDisplayInGameMessage msg;

			C_0052ccf9 *record = gObject_0096ed60.fn_0052ccf9();
			record->m_14f0 = a4;
			{
				tString line(lines.m_0fc[i]);
				msg.fField4 = line;
			}
			msg.fField4 = *gObject_0096ed60.fn_0052ce67(&msg.fField4);
			msg.fField30 = a4;
			msg.fField2C = a3;

			if (player)
			{
				int id = player->field_68;
				gNetControl.mQueueMsg(&msg, 0x45, id, -1, lines.m_004[i]);
			}
			else
			{
				gNetControl.mQueueMsg(&msg, 0x45, gNetControl.fn_004324ab(), -1, lines.m_004[i]);
			}
		}
	}
}

// HYPOTHESIS: sends a script primitive of one of four kinds.
// FUNCTION: STARFLEETOP 0x005309cd
void __stdcall fn_005309cd(int a1, int a2, int aKind)
{
	switch (aKind)
	{
	case 3:
		fn_00530b28(a1);
		break;
	case 2:
		fn_00530ae0(a1);
		break;
	case 1:
		fn_00530a98(a1);
		break;
	case 0:
		fn_00530a10(a1, a2);
		break;
	}
}

// HYPOTHESIS: copies an object into the slot of an index, and makes the slot's object first when
// there is none. The second argument is the object's address, which 0x005309cd passes as a number.
// FUNCTION: STARFLEETOP 0x00530a10
void fn_00530a10(int a1, int a2)
{
	if (a1 >= 0 && a1 < 128)
	{
		fn_00534212_Object *source = (fn_00534212_Object *)a2;
		if (g_0096f0d8[a1] == 0)
			g_0096f0d8[a1] = new fn_00534212_Object(source->m_c00, 0, 0, 0x485a);
		g_0096f0d8[a1]->fn_00534283(*source);
	}
}

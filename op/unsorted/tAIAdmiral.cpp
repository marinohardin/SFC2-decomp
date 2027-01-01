#include <list>
#include <vector>
#include "unsorted/tObject_0051e3ac_entry.h"

// Defined in unsorted/fn_00520000.cpp, fn_005D6000.cpp and fn_0051C000.cpp; declared here, before
// their first use, so that they stay calls.
template<> std::list<int>::_Nodeptr std::list<int>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );
template<> std::list<int>::~list();
template<> void std::vector<tObject_0051e3ac_entry>::reserve( size_type _N );

#include "unsorted/tAIAdmiral.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0051c280_arg.h"
#include "unsorted/tObject_0051c81f_result.h"
#include "unsorted/tCommandAttackTillDead.h"
#include "unsorted/tCommandCombatStyleCapture.h"
#include "unsorted/tCommandCombatStyleKill.h"
#include "unsorted/tCommandHelmDefendEntity.h"
#include "unsorted/tCommandTacticOverrun.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tShip.h"
#include "unsorted/tObject_004b94dc.h"
#include <algorithm>
#include <functional>
#include <list>

int __fastcall fn_004b94dc(void *self);
extern float g_00795620;
extern tEntityMgr g_008e1060;
extern tEntity *g_008e1090[];

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e780; its name is not known.
// FUNCTION: STARFLEETOP 0x0051be2f
// FUNCTION: STARFLEETOP 0x0051be40
g_0096d858_Owner g_0096e780;

// HYPOTHESIS: every team's value starts at 3, and the vector at +0x98 holds the target entries, as
// 0x0051c6fc uses it.
// FUNCTION: STARFLEETOP 0x0051be52
tAIAdmiral::tAIAdmiral(int aTeam)
	: field_88(aTeam),
	  field_a8(0.0),
	  m_pb0(0),
	  field_b4(-1),
	  m_p114(0)
{
	fClassification |= 0x800;
	for (int i = 0; i < 20; i++)
		field_c4[i] = 3;
	((std::vector<tObject_0051e3ac_entry> *)&m_vector98)->reserve(10);
}

// FUNCTION: STARFLEETOP 0x0051bf1a
int tAIAdmiral::vfunction18()
{
	return 0x12;
}

// MATCH-ONLY: the original body only runs the member destructors (m_listb8, m_vector98, m_list8c)
// and the tEntity destructor; it is exact (100%) with an empty written body.
// FUNCTION: STARFLEETOP 0x0051bf1e
// MATCH-ONLY: same empty written body; exact (100%).
// FUNCTION: STARFLEETOP 0x0051bf3a
tAIAdmiral::~tAIAdmiral()
{
	// MATCH-ONLY: empty written body; the member destructors are the original's whole body.
}

// FUNCTION: STARFLEETOP 0x0051bf99
bool tAIAdmiral::fn_0051bf99(int aTeam, int aValue)
{
	if (gObject_0090be60->fn_00427581(field_88, aTeam) == 6) {
		field_c4[aTeam] = aValue;
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0051bfce
int tAIAdmiral::fn_0051bfce(int aTeam)
{
	return field_c4[aTeam];
}

// MATCH-ONLY: the library's sort body for the records is written out in fn_0051D000.cpp.
namespace std
{
template<> void _Sort_0( fn_0051bfdc_Record* _F, fn_0051bfdc_Record* _L, greater<fn_0051bfdc_Record> _P, fn_0051bfdc_Record* );
}

// HYPOTHESIS: picks one of the best records at random. Each record within a fixed distance of the
// best score is weighted by the square of its lead over that limit.
// FUNCTION: STARFLEETOP 0x0051bfdc
void tAIAdmiral::fn_0051bfdc()
{
	if (m_pb0 && m_pb0->size())
	{
		field_b4 = -1;
		std::vector<fn_0051bfdc_Record> records;
		records.assign(m_pb0->begin(), m_pb0->end());
		std::sort(records.begin(), records.end(), std::greater<fn_0051bfdc_Record>());

		float limit = records[0].field_19c - 100.0f;
		int total = 0;
		unsigned int i;
		for (i = 0; i < records.size(); i++)
		{
			if (records[i].field_19c >= limit)
			{
				int lead = (int)(records[i].field_19c - limit);
				records[i].field_19c = lead * lead;
				total += records[i].field_19c;
			}
		}

		fn_0090be9c_type *source = g_0090be9c;
		int pick = (int)((double)source->vfunction7() * total / (double)source->field_20);
		for (i = 0; i < records.size(); i++)
		{
			if (pick <= records[i].field_19c)
			{
				field_b4 = i;
				break;
			}
			pick -= records[i].field_19c;
		}
		fn_0051c18a();
	}
}

// MATCH-ONLY: 0x0051c1f3 is claimed as void, but hands on the captain 0x0051c210 returns.
typedef tAICaptain *(tAIAdmiral::*fn_0051c1f3_captain)(long aID);

// HYPOTHESIS: has the captain of each ship in the picked record take the record's second ID.
// FUNCTION: STARFLEETOP 0x0051c18a
void tAIAdmiral::fn_0051c18a()
{
	if (field_b4 >= 0)
	{
		fn_0051bfdc_Record &record = (*m_pb0)[field_b4];
		for (int i = 0; i < record.field_190; i++)
		{
			tAICaptain *captain = (this->*(fn_0051c1f3_captain)&tAIAdmiral::fn_0051c1f3)(record.field_0[i * 2]);
			if (captain)
				captain->fn_0051e3ac(record.field_0[i * 2 + 1], 3);
		}
	}
}

// FUNCTION: STARFLEETOP 0x0051c1e1
void tAIAdmiral::fn_0051c1e1(void *pSlot)
{
	m_pb0 = (std::vector<fn_0051bfdc_Record> *)pSlot;
	fn_0051bfdc();
}

// FUNCTION: STARFLEETOP 0x0051c1f3
void tAIAdmiral::fn_0051c1f3(long aID)
{
	fn_0051c210(g_008e1060.fn_0042496f(aID));
}

// HYPOTHESIS: the captain of the ship when it is on this admiral's team; a ship without one
// is given one first.
// FUNCTION: STARFLEETOP 0x0051c210
tEntity *tAIAdmiral::fn_0051c210(tObject_00423831_entity *aEntity)
{
	tShip *ship = (tShip *)aEntity;
	if (ship && ((tEntity *)aEntity)->fTeam == field_88)
	{
		if (ship->fn_00410223() == -1)
			g_p0090bed4->fn_0052280a((tEntity *)aEntity);
		return fn_0051c257(ship->fn_00410223());
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0051c257
tEntity *tAIAdmiral::fn_0051c257(long aID)
{
	tEntity *entity = (aID < 0 || aID >= 0x4000) ? 0 : g_008e1090[aID];
	return (entity != 0 && (entity->fClassification & 0x1000)) ? entity : 0;
}

// The list's insert (0x0051cf6d), which push_back calls.
#include "unsorted/fn_0051cf6d_insert.h"

// HYPOTHESIS: queues a captain's request on the list at +0xb8, the one 0x0051c2a0 answers. The
// object is probably the admiral itself; it keeps the class its callers use.
// FUNCTION: STARFLEETOP 0x0051c280
void tObject_004b94dc::fn_0051c280(struct tObject_0051c280_arg *aArg)
{
	std::list<tObject_0051c280_arg> &requests = *(std::list<tObject_0051c280_arg> *)&((tAIAdmiral *)this)->m_listb8;
	requests.push_back(*aArg);
}

// HYPOTHESIS: an inline accessor of the entity's team with no address of its own, seen only inlined
// in 0x0051c2a0, which reads the team's value again for each test there.
inline tID fn_0051c2a0_inline(const tEntity *aEntity)
{
	return aEntity->fTeam;
}

// HYPOTHESIS: answers the requests the captains queued with 0x0051c280. Kind 0 asks for orders: the
// ship gets a target to attack, or without one defends a player's ship when the team is the
// player's. Kind 1 reports an enemy to overrun. An answered request leaves the list; one whose
// captain is busy stays for the next call.
// FUNCTION: STARFLEETOP 0x0051c2a0
void tAIAdmiral::fn_0051c2a0()
{
	// HYPOTHESIS: the list at +0xb8 holds the requests by value.
	std::list<tObject_0051c280_arg> &requests = *(std::list<tObject_0051c280_arg> *)&m_listb8;
	std::list<tObject_0051c280_arg>::iterator it = requests.begin();
	while (it != requests.end())
	{
		bool answered = false;
		tAICaptain *captain = (tAICaptain *)fn_0051c257((*it).field_0x8);
		if (!captain || captain->fn_0051f0d0() != 1)
		{
			switch ((*it).field_0x0)
			{
			case 0:
			{
				tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fn_004b94dc(captain));
				if (!ship)
					return;
				tObject_0051c81f_result target = fn_0051c81f((*it).field_0x8, 0, 0, ship->field_870 == 0x16);
				if (target.field_0x0 != -1)
				{
					if (field_c4[target.field_0x4] == 3)
					{
						tCommandCombatStyleKill command(target.field_0x8);
						fn_0051c5d1((*it).field_0x4, &command);
					}
					else if (field_c4[target.field_0x4] == 2)
					{
						tCommandCombatStyleCapture command(target.field_0x8);
						fn_0051c5d1((*it).field_0x4, &command);
					}
					if (target.field_0xc)
					{
						tCommandAttackTillDead command(target.field_0x0, target.field_0x8);
						fn_0051c5d1((*it).field_0x4, &command);
					}
					else
					{
						tCommandTacticOverrun command(target.field_0x0, target.field_0x8);
						fn_0051c5d1((*it).field_0x4, &command);
					}
					answered = true;
				}
				else if (field_88 == gObject_0092deb4->vfunction33() &&
					!((tEntityShip *)g_008e1060.fn_0042496f((*it).field_0x4))->fn_00419c87())
				{
					int shipID = gObject_0092deb4->vfunction13(0);
					if (shipID == (*it).field_0x4)
					{
						if ((unsigned int)gObject_0092deb4->vfunction9() <= 1)
							break;
						shipID = gObject_0092deb4->vfunction13(1);
					}
					// The last argument is a float too: the original loads it with fld and
					// stores it with fstp.
					tCommandHelmDefendEntity command(1, shipID, g_00795620, g_00795620);
					fn_0051c5d1((*it).field_0x4, &command);
					answered = true;
				}
				break;
			}
			case 1:
			{
				tEntity *enemy = g_008e1060.mFindID((*it).field_0xc);
				if (enemy)
				{
					if (field_c4[fn_0051c2a0_inline(enemy)] == 3)
					{
						tCommandCombatStyleKill command((*it).field_0x10);
						fn_0051c5d1((*it).field_0x4, &command);
					}
					else if (field_c4[fn_0051c2a0_inline(enemy)] == 2)
					{
						tCommandCombatStyleCapture command((*it).field_0x10);
						fn_0051c5d1((*it).field_0x4, &command);
					}
					tCommandTacticOverrun command((*it).field_0xc, (*it).field_0x10);
					command.field_d = 1;
					fn_0051c5d1((*it).field_0x4, &command);
					answered = true;
				}
				break;
			}
			}
		}
		if (answered)
			it = requests.erase(it);
		else
			++it;
	}
}

// FUNCTION: STARFLEETOP 0x0051c5b6
void tAIAdmiral::vfunction3()
{
	if (m_p114 != 0) {
		m_p114->fn_005257b2();
	}
	fn_0051c2a0();
}

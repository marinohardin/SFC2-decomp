#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tAICaptain.h"
#include "unsorted/tShip.h"
#include "unsorted/fn_0052486f_Owner.h"
#include "unsorted/fn_005224d8_holder.h"
#include "unsorted/tObject_00523644.h"
#include "unsorted/tAIAdmiral.h"
#include "unsorted/tAIHelmOfficer.h"
// FUNCTION: STARFLEETOP 0x00522679
void __fastcall fn_00522679(char* self)
{
	*(char*)(self + 0x16b4) = 0;
}

// HYPOTHESIS: a time in seconds, read as a double (tAICaptain.cpp uses it the same way).
extern double g_0090bef0;

// 0.05 in the exe's data.
extern double g_007b0250;

// FUNCTION: STARFLEETOP 0x00522681
// HYPOTHESIS: the table at +0x10 (16-byte entries: object, time double at +8) and its count at
// +0x210 are not in the header yet, so they are read through tObject_00523644.
void fn_0090bed4_Object::fn_00522681()
{
	double now = g_0090bef0;
	tObject_00523644 *table = (tObject_00523644 *)((char *)this + 0x10);
	for (int i = 0; i < table->m_200; i++) {
		fn_005224d8_holder *entry = &((fn_005224d8_holder *)table->m_0000)[i];
		if (now >= entry->field_8) {
			((fn_0052486f_Owner *)entry->field_0)->fn_00524883();
			entry->field_8 += g_007b0250;
		}
	}
	if (m_16d4) {
		double time = g_0090bef0;
		float current = time;
		if (current - m_16cc > m_16d0) {
			m_16cc = current;
			fn_00523445(m_16d4, m_16d5);
		}
	}
}

// HYPOTHESIS: a member of the object above, called on the same object.
void __fastcall fn_005227c1(char* self);

// HYPOTHESIS: a member of the object above (tAICaptain.h's view of it): makes a new entry,
// adds it to the table of 32 at +0x10 and returns its object.
// FUNCTION: STARFLEETOP 0x00522708
tObject_00524875 *tObject_00522708::fn_00522708()
{
	fn_005224d8_holder entry((int)new fn_0052486f_Owner);
	tObject_00523644 *table = (tObject_00523644 *)((char *)this + 0x10);
	if (table->m_200 < 32) {
		((fn_005224d8_holder *)table->m_0000)[table->m_200] = entry;
		table->m_200++;
	}
	fn_005227c1((char *)this);
	return (tObject_00524875 *)entry.field_0;
}

// FUNCTION: STARFLEETOP 0x0052277b
// HYPOTHESIS: removes the entry that names the object, deletes the object and spreads the times again.
void __fastcall fn_0052277b(char* self, int, void* param_1)
{
	if (param_1 != 0) {
		for (int i = 0; i < *(int*)(self + 0x210); i++) {
			if (*(void**)(self + 0x10 + i * 16) == param_1) {
				((tObject_00523644 *)(self + 0x10))->fn_00523668(i);
				break;
			}
		}
		operator delete(param_1);
		fn_005227c1(self);
	}
}

// HYPOTHESIS: spreads the entries' times evenly over 0.05 seconds; the step is at +8 of the object.
// The count is read through the table and the step through the object, so the store of the step
// makes the original read the count again.
// FUNCTION: STARFLEETOP 0x005227c1
void __fastcall fn_005227c1(char* self)
{
	tObject_00523644 *table = (tObject_00523644 *)(self + 0x10);
	double *step = (double *)(self + 8);
	if (table->m_200 >= 0) {
		*step = g_007b0250 / table->m_200;
		double t = g_0090bef0;
		for (int i = 0; i < table->m_200; i++) {
			((fn_005224d8_holder *)table->m_0000)[i].field_8 = t;
			t += *step;
		}
	}
}

#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"

void fn_007364c0(char *aDest, const char *aSource);	// strcpy
void fn_007364d0(char *aDest, const char *aSource);	// strcat

// HYPOTHESIS: the races' names, indexed by the entity's race.
extern char* g_0083e2ec[];

char __fastcall fn_0052294d(fn_0090bed4_Object* self, int, tEntity* pNew, vfunction33_result* pOwner);

// MATCH-ONLY: 0x0052294d is claimed as a free __fastcall function with a dummy edx argument, which
// would load edx here; the original calls it as a member with two stack arguments.
typedef char (fn_0090bed4_Object::*fn_0052294d_member)(tEntity *, vfunction33_result *);
inline fn_0052294d_member AsMember(char (__fastcall *function)(fn_0090bed4_Object *, int, tEntity *, vfunction33_result *))
{
	union
	{
		char (__fastcall *function)(fn_0090bed4_Object *, int, tEntity *, vfunction33_result *);
		fn_0052294d_member member;
	} call;
	call.function = function;
	return call.member;
}

// FUNCTION: STARFLEETOP 0x0052280a
// HYPOTHESIS: gives the ship a captain made from the two files of its race; the race is at +0x1cc.
char fn_0090bed4_Object::fn_0052280a(tEntity *pEntity)
{
	vfunction33_result *pShip = (vfunction33_result *)pEntity;
	if (pShip != 0) {
		int race = *(int *)((char *)pShip + 0x1cc);
		char path1[260];
		char path2[260];
		fn_007364c0(path1, m_16b8);
		fn_007364d0(path1, "\\");
		fn_007364d0(path1, g_0083e2ec[race]);
		fn_007364c0(path2, m_16bc);
		fn_007364d0(path2, "\\");
		fn_007364d0(path2, g_0083e2ec[race]);
		float scale = *(float *)((char *)this + 0x1b8c);
		int team = pShip->field_60;
		int player = gObject_0092deb4->vfunction33();
		int relation = gObject_0090be60->fn_00427581(team, player);
		if (relation == 2 || relation == 3 || relation == 1)
			scale = 1.0f;
		if (gObject_0090b730.fn_0060ca4f() == 5)
			scale = 0.5f;
		tAICaptain *pCaptain = new tAICaptain(scale, (int)path1, (int)path2, pShip->field_1c);
		return (this->*AsMember(fn_0052294d))(pCaptain, pShip);
	}
	return 0;
}

// HYPOTHESIS: the object 0x00523543 returns for a fleet ID (tObject_0051c7af in fn_00523000.cpp,
// which has no header yet).
class tObject_0051c668 {
public:
	void fn_0051c668(int param_1);
	void fn_0051c5f2(int param_1);
	char fn_0051c5d1(int param_1, tCommandDestination *pDestination);
};

// HYPOTHESIS: an object in the table of 0x4000 object pointers indexed by ID, with a virtual
// at slot 4 that takes no arguments.
class tObject_008e1090 {
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
};

extern tObject_008e1090 *g_008e1090[0x4000];

void __fastcall fn_00522c46(fn_0090bed4_Object *self, int, tEntity *pEntity);

// MATCH-ONLY: 0x00522c46 is claimed as a free __fastcall function with a dummy edx argument too;
// the original calls it as a member with one stack argument.
typedef void (fn_0090bed4_Object::*fn_00522c46_member)(tEntity *);
inline fn_00522c46_member AsMember(void (__fastcall *function)(fn_0090bed4_Object *, int, tEntity *))
{
	union
	{
		void (__fastcall *function)(fn_0090bed4_Object *, int, tEntity *);
		fn_00522c46_member member;
	} call;
	call.function = function;
	return call.member;
}

// HYPOTHESIS: takes the new entity and the one whose fleet ID (+0x60) is looked up; a member of
// fn_0090bed4_Object whose declaration is not in the header yet, so it stands as a fastcall.
// FUNCTION: STARFLEETOP 0x0052294d
char __fastcall fn_0052294d(fn_0090bed4_Object* self, int, tEntity* pNew, vfunction33_result* pOwner)
{
	tID id = ((tEntityMgr*)&gObject_008e1060)->mGetNextHostID();
	pNew->fID = id;
	((tEntityMgr*)&gObject_008e1060)->mAddEntity(pNew);
	pOwner->fn_00410227(id);
	pOwner->field_5c = 1;
	tAIAdmiral* pAdmiral = (tAIAdmiral*)self->fn_00523543(pOwner->field_60);
	if (pAdmiral != 0) {
		pAdmiral->fn_0051c5f2(id);
		int ownerID = pOwner->field_1c;
		if (((tObject_00525081*)&gObject_008e1060)->fn_00525081() == ownerID)
			(self->*AsMember(fn_00522c46))((tEntity*)pOwner);
		return 1;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x005229b9
char fn_0090bed4_Object::fn_005229b9(tEntity *pEntity)
{
	vfunction33_result *pOwner = (vfunction33_result *)pEntity;
	tAIAdmiral *pAdmiral = (tAIAdmiral *)fn_00523543(pOwner->field_60);
	if (pAdmiral != 0)
		pAdmiral->fn_0051c668(((const tShip *)pOwner)->fn_00410223());
	int id = pOwner->fn_00410231();
	tObject_008e1090 *p = (id < 0 || id >= 0x4000) ? 0 : g_008e1090[id];
	if (p != 0)
		p->vfunction4();
	return 0;
}

// The team record 0x00426f1a returns (see fn_00523000.cpp): 0x00426e11 returns the team's ID,
// 0x00426e18 its admiral's entity ID (-1 when it has none), 0x00426e1f sets that ID.
#include "unsorted/fn_00426988_Class.h"






// The entity 0x00522a09 creates for a team is in unsorted/tAIAdmiral.h; empty lines keep the
// line numbers.
#include "unsorted/tAIAdmiral.h"









// HYPOTHESIS: the object 0x00523574 returns for an ID.
int __fastcall fn_004b94dc(void *self);

#include "unsorted/tObject_00522e1b.h"
#include "unsorted/tAIUnitData.h"

// FUNCTION: STARFLEETOP 0x00522a09
char fn_0090bed4_Object::fn_00522a09(void *pTeam)
{
	fn_00426988_Class *team = (fn_00426988_Class *)pTeam;
	int teamID = team->fn_00426e11();
	if (team->fn_00426e18() == -1) {
		tAIAdmiral *pAdmiral = new tAIAdmiral(teamID);
		int id = ((tEntityMgr *)&gObject_008e1060)->mGetNextHostID();
		pAdmiral->fID = id;
		((tEntityMgr *)&gObject_008e1060)->mAddEntity(pAdmiral);
		team->fn_00426e1f(id);
		if (m_16b4 != 0) {
			int index = ((tObject_00522e1b *)this)->fn_00522e1b(teamID);
			pAdmiral->fn_0051c1e1((char *)this + 0x1694 + index * 16);
		}
		for (std::list<int>::iterator it = m_16c0.begin(); it != m_16c0.end(); it++) {
			tAIAdmiral *pOther = (tAIAdmiral *)fn_00523574(*it);
			if (pOther != 0 && gObject_0090be60->fn_00427581(teamID, fn_004b94dc(pOther)) == 6)
				pAdmiral->fn_0051c76f(fn_004b94dc(pOther), 1);
		}
		m_16c0.push_back(id);
	}
	return 1;
}

// HYPOTHESIS: 0x00426e2c returns the team record's admiral entity ID.
int __fastcall fn_00426e2c(void *self);

// FUNCTION: STARFLEETOP 0x00522b29
// HYPOTHESIS: a member of fn_0090bed4_Object taking the team record; removes its admiral's ID from the list at +0x16c0.
char __fastcall fn_00522b29(fn_0090bed4_Object *self, int, void *pTeam)
{
	int id = fn_00426e2c(pTeam);
	tObject_008e1090 *p = (id < 0 || id >= 0x4000) ? 0 : g_008e1090[id];
	if (p != 0)
		p->vfunction4();
	for (std::list<int>::iterator it = self->m_16c0.begin(); it != self->m_16c0.end(); it++) {
		if (*it == id) {
			self->m_16c0.erase(it);
			return 1;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00522b94
// HYPOTHESIS: a member of fn_0090bed4_Object taking the owner and a fleet ID; calls 0x0051c668 on the owner's fleet object and 0x0051c5f2 on the other.
char __fastcall fn_00522b94(fn_0090bed4_Object *self, int, vfunction33_result *pOwner, int param_2)
{
	tObject_0051c668 *pObject = (tObject_0051c668 *)self->fn_00523543(pOwner->field_60);
	int value = ((const tShip *)pOwner)->fn_00410223();
	if (pObject != 0)
		pObject->fn_0051c668(value);
	pObject = (tObject_0051c668 *)self->fn_00523543(param_2);
	if (pObject != 0) {
		pObject->fn_0051c5f2(value);
		return 1;
	}
	return 0;
}

// HYPOTHESIS: 0x00522c00 is a member of fn_0090bed4_Object (this in ecx); it is reached through this one-member class until that header declares it.
class tObject_00522c00 {
public:
	char fn_00522c00(void *pEntity, tCommandDestination *pDestination);
};

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00522bdf
void fn_0090bed4_Object::fn_00522bdf(int param_1, tCommandDestination *pDestination)
{
	void *pEntity = g_008e1060.fn_0042496f(param_1);
	((tObject_00522c00 *)this)->fn_00522c00(pEntity, pDestination);
}

// HYPOTHESIS: 0x0051c5d1 is a member of the object fn_00523543 returns, taking the entity's
// +0x1c value and the destination.

// FUNCTION: STARFLEETOP 0x00522c00
char tObject_00522c00::fn_00522c00(void *pEntity, tCommandDestination *pDestination)
{
	vfunction33_result *pShip = (vfunction33_result *)pEntity;
	fn_0090bed4_Object *self = (fn_0090bed4_Object *)this;
	if (pShip != 0) {
		if (((const tShip *)pShip)->fn_00410223() == -1)
			self->fn_0052280a((tEntity *)pShip);
		tObject_0051c668 *pFleet = (tObject_0051c668 *)self->fn_00523543(pShip->field_60);
		if (pFleet != 0) {
			int value = pShip->field_1c;
			return pFleet->fn_0051c5d1(value, pDestination);
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00522c46
// HYPOTHESIS: the object 0x005235c8 returns for the ship is its AI captain; the ship's byte at +0x5c is cleared after.
// HYPOTHESIS: a member of fn_0090bed4_Object; a fastcall like its neighbours until the header's declaration parses.
void __fastcall fn_00522c46(fn_0090bed4_Object *self, int, tEntity *pEntity)
{
	tAICaptain *pCaptain = (tAICaptain *)self->fn_005235c8((fn_004e2b02_ship_type *)pEntity);
	if (pCaptain != 0) {
		pCaptain->fn_0051f0c3(1);
		*(char *)((char *)pEntity + 0x5c) = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00522c66
// HYPOTHESIS: the counterpart of 0x00522c46: the captain's flag is set and the ship's byte at +0x5c raised.
void __fastcall fn_00522c66(fn_0090bed4_Object *self, int, tEntity *pEntity)
{
	tAICaptain *pCaptain = (tAICaptain *)self->fn_005235c8((fn_004e2b02_ship_type *)pEntity);
	if (pCaptain != 0) {
		pCaptain->fn_0051f0c3(0);
		*(char *)((char *)pEntity + 0x5c) = 1;
	}
}

// FUNCTION: STARFLEETOP 0x00522c86
// HYPOTHESIS: stores a float setting at +0x1b8c; its use is not known.
void __fastcall fn_00522c86(fn_0090bed4_Object *self, int, float param_1)
{
	*(float *)((char *)self + 0x1b8c) = param_1;
}

#include "unsorted/fn_0051d5d9_Holder.h"
#include "unsorted/fn_0096e7c8_Object.h"

// HYPOTHESIS: two times in seconds, read as doubles; the current one is copied into the other.
extern double g_00c7c150;
extern double g_0096e9c8;

// HYPOTHESIS: starts the calculation the object then waits for; the flag at param_1 is cleared
// until it is done, or raised at once when nothing was started.
// FUNCTION: STARFLEETOP 0x00522c93
char fn_0090bed4_Object::fn_00522c93(char *param_1, char param_2)
{
	if (m_16b5) {
		g_0096e9c8 = g_00c7c150;
		if (m_16b6 == -1 && ((tAIUnitData *)&m_218)->fn_00520e5d()) {
			if (param_1 != 0) {
				m_1688 = param_1;
				*param_1 = 0;
			}
			if (param_2)
				m_16b4 = 0;
			else
				m_16b4 = 1;
			m_16b6 = ((fn_0051d5d9_Holder*)&g_0096e7c8)->fn_0051d612(0, (fn_0051d612_Source *)&m_218, (long)this, (long)fn_005235e5);
			bool started = m_16b6 != -1;
			return started;
		}
	}
	if (param_1 != 0)
		*param_1 = 1;
	return 0;
}

// HYPOTHESIS: drops the pending calculation the object waits for and resets its flags.
// FUNCTION: STARFLEETOP 0x00522d1f
void fn_0090bed4_Object::fn_00522d1f()
{
	if (m_16b6 != -1) {
		((fn_0051d5d9_Holder*)&g_0096e7c8)->fn_0051d6de(m_16b6);
		m_16b6 = -1;
	}
	if (m_1688 != 0)
		*m_1688 = 1;
	fn_00523100();
	m_16b4 = 0;
}

// FUNCTION: STARFLEETOP 0x00522d5f
// HYPOTHESIS: a member of fn_0090bed4_Object; the last argument's use is not known.
void fn_0090bed4_Object::fn_00522d5f(int param_1, int param_2, float param_3, int param_4)
{
	char flag = 1;
	if (param_4 < 3)
		flag = 0;
	int index = ((tObject_00522e1b *)this)->fn_00522e1b(param_2);
	if (index != -1)
		((tAIUnitData *)((char *)this + 0x218))->fn_00520cba(param_1, index, param_3, flag);
}

// HYPOTHESIS: the object 0x00523543 returns (tObject_0051c7af, declared only in fn_00523000.cpp)
// has this member, taking an ID and returning a pointer or 0.
class tObject_0051bfce {
public:
	int fn_0051bfce(int param_1);
};

// MATCH-ONLY: 0x00520dad is claimed with an int as its third parameter; the original passes a float
// here (fld, fstp), so the call goes through a member pointer that says so.
typedef void (tAIUnitData::*fn_00520dad_member)(int, int, float, int);

// FUNCTION: STARFLEETOP 0x00522dc6
// HYPOTHESIS: a member of fn_0090bed4_Object, a fastcall like its neighbours.
char __fastcall fn_00522dc6(fn_0090bed4_Object *self, int, int param_1, int param_2, int param_3, float param_4)
{
	tObject_0051bfce *pObject = (tObject_0051bfce *)self->fn_00523543(param_1);
	if (pObject != 0) {
		int iVar1 = pObject->fn_0051bfce(param_2);
		if (iVar1 != 0) {
			int index = ((tObject_00522e1b *)self)->fn_00522e1b(param_1);
			if (index != -1) {
				(((tAIUnitData *)((char *)self + 0x218))->*(fn_00520dad_member)&tAIUnitData::fn_00520dad)(index, param_3, param_4, iVar1);
				return 1;
			}
		}
	}
	return 0;
}

#include "unsorted/fn_0052dab9.h"
// The declaration that stood here is in fn_0052dab9.h, shared with the unit that
// defines its function; the blank lines keep this unit's line numbers.

// FUNCTION: STARFLEETOP 0x00522e1b
int tObject_00522e1b::fn_00522e1b(int param_1)
{
	int iVar1 = gObject_0092deb4->vfunction33();
	int iVar2 = gObject_0090be60->fn_00427581(iVar1, param_1);
	if (iVar2 == 0) {
		iVar2 = gObject_0096ed60.fn_0052dab9(iVar1, param_1);
	}
	if (0 < iVar2) {
		if (iVar2 > 5) {
			if (iVar2 == 6) {
				return 0;
			}
		} else {
			return 1;
		}
	}
	return -1;
}

// The container at +0x1b90 is declared in a header shared with fn_00479000.cpp, which
// defines 0x00479331.
#include "unsorted/tObject_00479331.h"




// FUNCTION: STARFLEETOP 0x00522e6d
// HYPOTHESIS: a member of fn_0090bed4_Object, a fastcall like its neighbours.
void __fastcall fn_00522e6d(fn_0090bed4_Object *self, int, char param_1, int param_2)
{
	*((tObject_00479331 *)((char *)self + 0x1b90))->fn_00479331(&param_1) = param_2;
}

// HYPOTHESIS: a member of fn_0090bed4_Object that runs after the table is filled; it takes no arguments.
void fn_00522f1e();

// FUNCTION: STARFLEETOP 0x00522e86
// HYPOTHESIS: the two vectors at +0x1694 are the ones the admirals pick their targets from (tAIAdmiral.h).
void __fastcall fn_00522e86(char *self)
{
	std::vector<fn_0051bfdc_Record> *targets = (std::vector<fn_0051bfdc_Record> *)(self + 0x1694);
	for (int i = 0; i < 2; i++) {
		for (std::vector<fn_0051bfdc_Record>::iterator it = targets[i].begin(); it != targets[i].end(); ++it) {
			for (int j = 0; j < it->field_190; j++) {
				it->field_0[j * 2] = *((tObject_00479331 *)(self + 0x1b90))->fn_00479331((char *)&it->field_0[j * 2]);
				it->field_0[j * 2 + 1] = *((tObject_00479331 *)(self + 0x1b90))->fn_00479331((char *)&it->field_0[j * 2 + 1]);
			}
		}
	}
	*(char *)(self + 0x16b4) = 1;
	fn_00522f1e();
}

// FUNCTION: STARFLEETOP 0x00522f1e
void fn_0090bed4_Object::fn_00522f1e()
{
	if (m_16b4 != 0) {
		for (std::list<int>::iterator it = m_16c0.begin(); it != m_16c0.end(); it++) {
			tAIAdmiral *pAdmiral = (tAIAdmiral *)fn_00523574(*it);
			if (pAdmiral != 0) {
				int index = ((tObject_00522e1b *)this)->fn_00522e1b(fn_004b94dc(pAdmiral));
				if (index != -1)
					pAdmiral->fn_0051c1e1((char *)this + 0x1694 + index * 16);
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x00522f7c
bool fn_0090bed4_Object::fn_00522f7c(int aID, int aValue, int aTeam)
{
	vfunction33_result *pEntity = (vfunction33_result *)((aID < 0 || aID >= 0x4000) ? 0 : g_008e1090[aID]);
	if (pEntity != 0) {
		if (aTeam == -1) {
			for (std::list<int>::iterator it = m_16c0.begin(); it != m_16c0.end(); it++) {
				tAIAdmiral *pAdmiral = (tAIAdmiral *)fn_00523574(*it);
				if (pAdmiral != 0 && gObject_0090be60->fn_00427581(fn_004b94dc(pAdmiral), pEntity->field_60) == 6)
					pAdmiral->fn_0051c6fc(aID, aValue);
			}
		} else {
			tAIAdmiral *pAdmiral = (tAIAdmiral *)fn_00523543(aTeam);
			if (pAdmiral != 0) {
				pAdmiral->fn_0051c6fc(aID, aValue);
				return true;
			}
		}
	}
	return false;
}


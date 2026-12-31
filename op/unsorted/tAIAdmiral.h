//	tAIAdmiral.h: tAIAdmiral, the entity that commands a team's AI.
// Evidence:  class (RTTI: base tEntity, vftable 0x007b0014; original file unknown)

#ifndef tAIAdmiral_h
#define tAIAdmiral_h 1

#include "unsorted/tEntity.h"
#include <list>
#include "unsorted/fn_005717f7_vector.h"

class tObject_00423831_entity;
class tShipCommand;
struct tObject_0051c81f_result;
struct fn_005248f5_Range;

// HYPOTHESIS: the object at +0x114 is of a class the symbol table does not name; only 0x005257b2 is known.
class fn_005257b2_Object
{
public:
	void fn_005257b2();
};

#include "unsorted/fn_005d6b3c_list.h"































// HYPOTHESIS: a 0x1a0-byte record of the vectors 0x00522e86 walks: up to 50 pairs of IDs, their
// count at +0x190, and the score 0x0051bfdc sorts and draws by.
struct fn_0051bfdc_Record
{
	int field_0[100];
	int field_190;
	int field_194;
	int field_198;
	float field_19c;

	// HYPOTHESIS: the class has a constructor: the library's _Median (0x0051d416) copies its result
	// as VC6 does only for a class with one. What it sets is not known.
	fn_0051bfdc_Record() {}
};

// HYPOTHESIS: the order the records are sorted in, highest score first.
inline bool operator>(const fn_0051bfdc_Record &a, const fn_0051bfdc_Record &b)
{
	return a.field_19c > b.field_19c;
}

// 0x118 bytes (RTTI's estimate, 280). fn_00522a09 creates one for a team with the team's ID,
// gives it an entity ID at +0x1c and adds it with mAddEntity. The vftable overrides slots 0, 2
// and 17 (0x0051bf1e, 0x0051c5b6, 0x0051bf1a; slot 17 returns 0x12).
class tAIAdmiral : public tEntity
{
public:
	tAIAdmiral(int aTeam);
	virtual ~tAIAdmiral();
	virtual void vfunction3();
	virtual int vfunction18();
	void fn_0051c2a0();
	// HYPOTHESIS: a member of this class (it does not use this); returns the entity with the ID
	// when its classification has bit 0x1000.
	tEntity *fn_0051c257(long aID);
	void fn_0051c1e1(void *pSlot);
	// HYPOTHESIS: hands the command to the captain of the ship with the ID (0x0051c2a0).
	char fn_0051c5d1(int aShipID, tShipCommand *aCommand);
	bool fn_0051c76f(int param_1, int param_2);
	// HYPOTHESIS: makes the captain of the ship with the ID one of this admiral's.
	void fn_0051c5f2(int aID);
	// HYPOTHESIS: takes the captain with the ID from this admiral, with the requests it queued.
	bool fn_0051c668(int aID);
	// HYPOTHESIS: gives the captain the value for the ship with the ID (0x0051c76f passes 1).
	bool fn_0051c6fc(int aID, int aValue);
	// HYPOTHESIS: drops the target entry with the ID; true when there was one.
	bool fn_0051c7af(int aID);
	// HYPOTHESIS: drops the entries of every ship of the team.
	bool fn_0051c7e3(int aTeam);
	// HYPOTHESIS: whether the ship is one to attack, from its team's value and relation.
	bool fn_0051cb40(tEntity *aShip, bool aWarOnly);
	// HYPOTHESIS: chooses a target for the captain with the ID and returns it, its ID first. The
	// second argument lets it fall back on the nearest target, the third limits the direction
	// (0 for any), the fourth prefers a near ship of kind 0x16.
	tObject_0051c81f_result fn_0051c81f(int aID, bool param_3, fn_005248f5_Range *param_4, bool param_5);
	bool fn_0051bf99(int aTeam, int aValue);
	int fn_0051bfce(int aTeam);
	void fn_0051bfdc();
	void fn_0051c18a();
	void fn_0051c1f3(long aID);
	tEntity *fn_0051c210(tObject_00423831_entity *aEntity);

	// HYPOTHESIS: the team the constructor is given; 0x0051bf99 passes it as the first team of the relation test.
	int field_88;
	// HYPOTHESIS: member types from the destructor's calls (0x005d6a72, 0x00571a7a); offsets from its this+N.
	std::list<int> m_list8c;
	fn_005717f7_vector m_vector98;
	// HYPOTHESIS: a double, by the constructor's 8-byte store of 0.
	double field_a8;
	// HYPOTHESIS: the team's vector of target records (0x0051bfdc), one of the pair at +0x1694 of
	// the object at 0x0090bed4, and the index of the record picked from its sorted copy, -1 for none.
	std::vector<fn_0051bfdc_Record> *m_pb0;
	int field_b4;
	fn_005d6b3c_list m_listb8;
	// HYPOTHESIS: one value for each team, indexed by team (0x0051bf99, 0x0051bfce); 20 fills the gap to m_p114.
	int field_c4[20];
	fn_005257b2_Object *m_p114;
};

typedef char tAIAdmiral_size_is_0x118[sizeof(tAIAdmiral) == 0x118 ? 1 : -1];

#endif	// tAIAdmiral_h

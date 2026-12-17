//	tAIAdmiral.h: tAIAdmiral, the entity that commands a team's AI.
// Evidence:  class (RTTI: base tEntity, vftable 0x007b0014; original file unknown)

#ifndef tAIAdmiral_h
#define tAIAdmiral_h 1

#include "unsorted/tEntity.h"
#include "unsorted/fn_005d6a72_list.h"
#include "unsorted/fn_005717f7_vector.h"

class tObject_00423831_entity;

// HYPOTHESIS: the object at +0x114 is of a class the symbol table does not name; only 0x005257b2 is known.
class fn_005257b2_Object
{
public:
	void fn_005257b2();
};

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
	void fn_0051c76f(int param_1, int param_2);
	bool fn_0051bf99(int aTeam, int aValue);
	int fn_0051bfce(int aTeam);
	void fn_0051c1f3(long aID);
	void fn_0051c210(tObject_00423831_entity *aEntity);

	// HYPOTHESIS: the team the constructor is given; 0x0051bf99 passes it as the first team of the relation test.
	int field_88;
	// HYPOTHESIS: member types from the destructor's calls (0x005d6a72, 0x00571a7a); offsets from its this+N.
	fn_005d6a72_list m_list8c;
	fn_005717f7_vector m_vector98;
	char m_pad00a8[0xb8 - 0xa8];
	fn_005d6a72_list m_listb8;
	// HYPOTHESIS: one value for each team, indexed by team (0x0051bf99, 0x0051bfce); 20 fills the gap to m_p114.
	int field_c4[20];
	fn_005257b2_Object *m_p114;
};

typedef char tAIAdmiral_size_is_0x118[sizeof(tAIAdmiral) == 0x118 ? 1 : -1];

#endif	// tAIAdmiral_h

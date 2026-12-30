// Unit:      unsorted/fn_00525000.cpp
// Functions: 0x00525001 to 0x00525c0b, 30 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tAICaptain.h"

#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tAIOfficer.h"
#include "unsorted/tObject_004274f4.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/fn_00510a85_object.h"
#include "unsorted/fn_00524f48_List.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/fn_0090be9c_type.h"
#include <list>

// The entity manager, the object at 0x008e1060.
extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
extern float g_00795bf0;
// HYPOTHESIS: data the scrolling text takes by address; its type is not known.
extern const char g_007b0368[];

// The element of the list 0x00525b71 inserts into is in that header; its first member is the
// ship's ID. Empty lines keep the line numbers.
#include "unsorted/fn_00525b71_elem.h"




#include "unsorted/fn_00525bd0_elem.h"












// Defined below; declared here so that it stays a call.
template<> std::list<fn_00525b71_elem>::iterator std::list<fn_00525b71_elem>::insert( iterator _P, const fn_00525b71_elem& _X );
template<> std::list<fn_00525bd0_elem>::iterator std::list<fn_00525bd0_elem>::insert( iterator _P, const fn_00525bd0_elem& _X );
// Defined in unsorted/fn_0046A000.cpp; declared here so that it stays a call.
template<> std::list<int>::iterator std::list<int>::insert( iterator _P, const int& _X );

// HYPOTHESIS: the members 0x00525001 uses: the list at the start and the leader's ID at +0x24.
class fn_00525001_owner
{
public:
	std::list<fn_00525b71_elem>	m_0;
	char	pad0c[0x18];
	int	m_24;
};

// FUNCTION: STARFLEETOP 0x00525001
bool tObject_004274f4::fn_00525001(int param_1, bool param_2)
{
	fn_00525001_owner * self = (fn_00525001_owner *)this;
	fn_00525b71_elem elem;
	for (std::list<fn_00525b71_elem>::iterator it = self->m_0.begin(); it != self->m_0.end(); ++it) {
		if ((*it).field_00 == param_1) {
			self->m_24 = param_1;
			if (param_2 && it != self->m_0.begin()) {
				elem = *it;
				self->m_0.erase(it);
				self->m_0.push_front(elem);
			}
			fn_00525205(param_1, 1);
			return true;
		}
	}
	return false;
}

// HYPOTHESIS: tAIHelmOfficer.h declares tObject_00525081 without placing its members; this
// accessor reads the int at +0x24 by offset.
// FUNCTION: STARFLEETOP 0x00525081
int tObject_00525081::fn_00525081()
{
	return *(int *)((char *)this + 0x24);
}

#include "unsorted/fn_00525085_owner.h"





















// FUNCTION: STARFLEETOP 0x00525085
bool fn_00525085_owner::fn_00525085(int a1, int a2, bool a3)
{
	for (fn_00525085_elem * p = m_4->m_0; p != m_4; p = p->m_0) {
		if (p->m_8 == a1) {
			int mask = 1 << a2;
			if (a3) {
				p->m_c |= mask;
			} else {
				p->m_c &= ~mask;
			}
			return true;
		}
	}
	return false;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005250be_elem
{
public:
	fn_005250be_elem *	m_0;
	char	pad04[0x4];
	int	m_8;
	int	m_c;
	int	m_10;
	int	m_14;
	int	m_18;
};

class fn_005250be_owner
{
public:
	bool fn_005250be(int a1, int a2);

	char	pad00[0x4];
	fn_005250be_elem *	m_4;
};

// FUNCTION: STARFLEETOP 0x005250be
bool fn_005250be_owner::fn_005250be(int a1, int a2)
{
	for (fn_005250be_elem * p = m_4->m_0; p != m_4; p = p->m_0) {
		if (p->m_8 == a1) {
			return 0 < ((unsigned)p->m_c & (1u << a2));
		}
	}
	return false;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005250f1_elem
{
public:
	fn_005250f1_elem *	m_0;
	char	pad04[0x4];
	int	m_8;
	int	m_c;
	int	m_10;
	int	m_14;
	int	m_18;
};

class fn_005250f1_owner
{
public:
	char	pad00[0x4];
	fn_005250f1_elem *	m_4;
	char	pad08[0x28];
	int	m_30;
};

// The code returns a flag in al, so tObject_004274f4.h declares a bool return where
// tFleetEntry.cpp had void; its callers ignore the value.
// FUNCTION: STARFLEETOP 0x005250f1
bool tObject_004274f4::fn_005250f1(int param_1, int param_2)
{
	fn_005250f1_owner * self = (fn_005250f1_owner *)this;
	for (fn_005250f1_elem * p = self->m_4->m_0; p != self->m_4; p = p->m_0) {
		if (p->m_8 == param_1) {
			int & role = p->m_10;
			role = param_2;
			tAICaptain * captain = reinterpret_cast<tAICaptain *>(g_p0090bed4->fn_005235a7(p->m_8));
			if (!captain) {
				return false;
			}
			if (self->m_30 != -1) {
				if (param_2 == 1 || param_2 == 3) {
					captain->fn_0051f9e9(-1);
					captain->fn_0051f958(self->m_30, param_2 == 3);
				} else if (param_2 == 2) {
					captain->fn_0051f9e9(-1);
					captain->fn_0051f9d1(self->m_30);
				} else if (param_2 == 4) {
					captain->fn_0051f9e9(self->m_30);
				} else {
					captain->fn_0051f9e9(-1);
				}
			}
			return true;
		}
	}
	return false;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052518f_elem
{
public:
	fn_0052518f_elem *	m_0;
	char	pad04[0x4];
	int	m_8;
	int	m_c;
	int	m_10;
	int	m_14;
	int	m_18;
};

class fn_0052518f_owner
{
public:
	char	pad00[0x4];
	fn_0052518f_elem *	m_4;
};

// FUNCTION: STARFLEETOP 0x0052518f
int tObject_00525081::fn_0052518f(int a1)
{
	fn_0052518f_elem * m_4 = ((fn_0052518f_owner *)this)->m_4;
	for (fn_0052518f_elem * p = m_4->m_0; p != m_4; p = p->m_0) {
		if (p->m_8 == a1) {
			return p->m_10;
		}
	}
	return 0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005251af_elem
{
public:
	fn_005251af_elem *	m_0;
	char	pad04[0x4];
	int	m_8;
	char	pad0c[0x8];
	int	m_14;
};

class fn_00525205_owner
{
public:
	char	pad00[0x24];
	int	m_24;
};

class fn_005251af_owner
{
public:
	char	pad00[0x4];
	fn_005251af_elem *	m_4;
};

// The code returns a flag in al, so tObject_004274f4.h declares a bool return where
// tFleetEntry.cpp had void; its callers ignore the value.
// FUNCTION: STARFLEETOP 0x005251af
bool tObject_004274f4::fn_005251af(int param_1, int param_2)
{
	fn_005251af_owner * self = (fn_005251af_owner *)this;
	for (fn_005251af_elem * p = self->m_4->m_0; p != self->m_4; p = p->m_0) {
		if (p->m_8 == param_1) {
			p->m_14 = param_2;
			if (param_2) {
				fn_00525205(param_1, 1);
			}
			return true;
		}
	}
	return false;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005251e5_elem
{
public:
	fn_005251e5_elem *	m_0;
	char	pad04[0x4];
	int	m_8;
	int	m_c;
	int	m_10;
	int	m_14;
	int	m_18;
};

class fn_005251e5_owner
{
public:
	char	pad00[0x4];
	fn_005251e5_elem *	m_4;
};

// FUNCTION: STARFLEETOP 0x005251e5
int tObject_00525081::fn_005251e5(int a1)
{
	fn_005251e5_elem * m_4 = ((fn_005251e5_owner *)this)->m_4;
	for (fn_005251e5_elem * p = m_4->m_0; p != m_4; p = p->m_0) {
		if (p->m_8 == a1) {
			return p->m_14;
		}
	}
	return 0;
}

// The code returns a flag in al, so tObject_004274f4.h declares a bool return where
// tFleetEntry.cpp had void; its callers ignore the value.
// FUNCTION: STARFLEETOP 0x00525205
bool tObject_004274f4::fn_00525205(int param_1, int param_2)
{
	if (param_1 == ((fn_00525205_owner *)this)->m_24 && !*(bool *)&param_2) {
		return false;
	}
	return ((fn_00525085_owner *)this)->fn_00525085(param_1, 1, *(bool *)&param_2);
}

// FUNCTION: STARFLEETOP 0x00525228
bool tObject_00525081::fn_00525228(int a1)
{
	return ((fn_005250be_owner *)this)->fn_005250be(a1, 1);
}

// HYPOTHESIS: the function reads a flag of the entity with the ID.
// FUNCTION: STARFLEETOP 0x00525236
bool tObject_004274f4::fn_00525236(int param_1)
{
	return *(bool *)&reinterpret_cast<tEntity *>(g_008e1060.fn_0042496f(param_1))->fField5C;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052524a_elem
{
public:
	fn_0052524a_elem *	m_0;
	char	pad04[0x4];
	int	m_8;
	int	m_c;
	int	m_10;
	int	m_14;
	int	m_18;
};

class fn_0052524a_owner
{
public:
	char	pad00[0x4];
	fn_0052524a_elem *	m_4;
};

// The code returns a flag in al, so tObject_004274f4.h declares a bool return where
// tFleetEntry.cpp had void; its callers ignore the value.
// FUNCTION: STARFLEETOP 0x0052524a
bool tObject_004274f4::fn_0052524a(int param_1, int param_2)
{
	fn_0052524a_owner * self = (fn_0052524a_owner *)this;
	for (fn_0052524a_elem * p = self->m_4->m_0; p != self->m_4; p = p->m_0) {
		if (p->m_8 == param_1) {
			p->m_18 = param_2;
			return true;
		}
	}
	return false;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00525270_elem
{
public:
	fn_00525270_elem *	m_0;
	char	pad04[0x4];
	int	m_8;
	int	m_c;
	int	m_10;
	int	m_14;
	int	m_18;
};

class fn_00525270_owner
{
public:
	char	pad00[0x4];
	fn_00525270_elem *	m_4;
};

// FUNCTION: STARFLEETOP 0x00525270
int tObject_00525270::fn_00525270(int a1)
{
	fn_00525270_elem * m_4 = ((fn_00525270_owner *)this)->m_4;
	for (fn_00525270_elem * p = m_4->m_0; p != m_4; p = p->m_0) {
		if (p->m_8 == a1) {
			return p->m_18;
		}
	}
	return 0;
}

// HYPOTHESIS: the second argument is a byte, as the code reads it; tFleetEntry.cpp passes an int.
// FUNCTION: STARFLEETOP 0x00525290
void tObject_004274f4::fn_00525290(int param_1, int param_2)
{
	((fn_00525085_owner *)this)->fn_00525085(param_1, 0, *(bool *)&param_2);
}

// FUNCTION: STARFLEETOP 0x005252a2
bool tObject_004274f4::fn_005252a2(int param_1)
{
	return ((fn_005250be_owner *)this)->fn_005250be(param_1, 0);
}

// HYPOTHESIS: the members 0x005252b0 uses: the leader's ID, the two values 0x005253d7 sets and
// two 16-bit values passed on.
class fn_005252b0_owner
{
public:
	char	pad00[0x24];
	int	m_24;
	int	m_28;
	int	m_2c;
	char	pad30[0x14];
	short	m_44;
	short	m_46;
};

// HYPOTHESIS: moves the point to a ship's place in the formation; the signature is what
// 0x005252b0 pushes.
void fn_00525c67(int param_1, int param_2, unsigned short param_3, tPoint3 *param_4, unsigned short param_5,
	int param_6, short param_7, short param_8, short param_9);

// FUNCTION: STARFLEETOP 0x005252b0
bool tObject_00525081::fn_005252b0(int aID, tPoint3 *aPoint)
{
	fn_005252b0_owner * self = (fn_005252b0_owner *)this;
	if (aID != self->m_24) {
		if (self->m_24 == -1) {
			return false;
		}
		unsigned short index = ((fn_00524f48_List *)this)->fn_00524f6a(aID);
		if (index == 0xffff) {
			return false;
		}
		unsigned short leaderIndex = ((fn_00524f48_List *)this)->fn_00524f6a(self->m_24);
		if (leaderIndex == 0xffff) {
			return false;
		}
		tPhysicalEntity * leader = (tPhysicalEntity *)g_008e1060.fn_004249d3(self->m_24);
		if (!leader) {
			return false;
		}
		fn_00525c67(self->m_28, self->m_2c, index, aPoint, leaderIndex,
			((fn_00524f48_List *)this)->fn_00524fae(), leader->vfunction66(0), self->m_44, self->m_46);
	}
	return true;
}

// HYPOTHESIS: the owner is unknown; it drops its target (+0x30) when that is dead, or when its
// team's relation to the team of the leader (+0x24) is 1, 2 or 3.
// tAIHelmOfficer.h declares the function on tObject_00525081 without placing its members; this
// layout places the two it reads.
class fn_00525338_owner
{
public:
	char	pad00[0x24];
	int	m_24;
	char	pad28[0x8];
	int	m_30;
};

// HYPOTHESIS: the relation of two teams; inline, since the exe loads both teams before the object.
inline int fn_00525338_relation(int a1, int a2)
{
	return gObject_0090be60->fn_00427581(a1, a2);
}

// FUNCTION: STARFLEETOP 0x00525338
int tObject_00525081::fn_00525338()
{
	fn_00525338_owner * self = (fn_00525338_owner *)this;
	tEntity * target = g_008e1060.mFindID(self->m_30);
	tEntity * leader = g_008e1060.mFindID(self->m_24);
	if (!target || !target->fIsAlive) {
		self->m_30 = -1;
	}
	if (target && leader) {
		if (fn_00525338_relation(target->fTeam, leader->fTeam) == 2 ||
			fn_00525338_relation(target->fTeam, leader->fTeam) == 3 ||
			fn_00525338_relation(target->fTeam, leader->fTeam) == 1) {
			self->m_30 = -1;
		}
	}
	return self->m_30;
}

// The class is in unsorted/fn_005253d7_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_005253d7_owner.h"









// FUNCTION: STARFLEETOP 0x005253d7
void fn_005253d7_owner::fn_005253d7(int a1, int a2)
{
	m_28 = a1;
	m_2c = a2;
}

// HYPOTHESIS: the list node and the members 0x005253e8 and 0x00525458 use: the two flags at
// +0x20 and +0x21 of a node, the leader's ID and the flag at +0x48.
class fn_005253e8_elem
{
public:
	fn_005253e8_elem *	m_0;
	char	pad04[0x4];
	int	m_8;
	char	pad0c[0x14];
	bool	m_20;
	bool	m_21;
};

class fn_005253e8_owner
{
public:
	char	pad00[0x4];
	fn_005253e8_elem *	m_4;
	char	pad08[0x1c];
	int	m_24;
	char	pad28[0x20];
	bool	m_48;
};

// HYPOTHESIS: 82.04%, same size. The original places the shared `return true` between the leader
// tests and the search, here it follows the search; and the original clears bl once, before the
// ID is compared with the leader's, where the rebuild clears it in each of the two branches.
// FUNCTION: STARFLEETOP 0x005253e8
bool tObject_00525081::fn_005253e8(int aID, bool param_2)
{
	fn_005253e8_owner * self = (fn_005253e8_owner *)this;
	if (!fn_00525228(aID)) {
		return true;
	}
	if (self->m_24 == -1) {
		return true;
	}
	if (aID == self->m_24) {
		if (!self->m_48) {
			return true;
		}
	} else if (!self->m_48 && fn_005251e5(aID) != 3) {
		return true;
	}
	for (fn_005253e8_elem * p = self->m_4->m_0; p != self->m_4; p = p->m_0) {
		if (p->m_8 == aID && (p->m_20 || p->m_21)) {
			if (param_2) {
				p->m_20 = false;
				p->m_21 = false;
			}
			return true;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00525458
bool tObject_00525081::fn_00525458(int aID)
{
	fn_005253e8_owner * self = (fn_005253e8_owner *)this;
	if (fn_00525228(aID) && self->m_24 != -1 && aID != self->m_24 &&
		(self->m_48 || fn_005251e5(aID) == 3)) {
		fn_005253e8_elem * p = self->m_4->m_0;
		if (p != self->m_4 && p->m_8 == aID) {
			return p->m_20;
		}
	}
	return false;
}

// HYPOTHESIS: whether the ship answers 0x00415672 for all of 0 to 5.
// FUNCTION: STARFLEETOP 0x005254a3
bool fn_005254a3(tEntityShip * ship)
{
	for (int i = 0; i <= 5; i++) {
		if (!ship->fn_00415672(i)) {
			return false;
		}
	}
	return true;
}

// HYPOTHESIS: the members 0x005254c2 uses: a flag that silences the warning, a list of entity
// IDs and the most entities it may hold.
class fn_005254c2_owner
{
public:
	char	pad00[0x24];
	int	m_24;
	char	pad28[0x2a];
	bool	m_52;
	char	pad53[0x1];
	std::list<int>	m_54;
	unsigned short	m_60;
};

// FUNCTION: STARFLEETOP 0x005254c2
void tObject_004274f4::fn_005254c2(int param_1)
{
	fn_005254c2_owner * self = (fn_005254c2_owner *)this;
	if (param_1 != -1 && g_008e1060.fn_004249d3(param_1)) {
		self->m_54.push_back(param_1);
	}
	for (int count = self->m_54.size(); count > self->m_60; count--) {
		std::list<int>::iterator it = self->m_54.begin();
		if (!self->m_52) {
			g_0096908c->vfunction6("MissileLost", (long)g_007b0368, g_00795bf0);
			g_p0096d5d8->fn_00510a85(0x18);
		}
		tPhysicalEntity * entity = (tPhysicalEntity *)g_008e1060.fn_004249d3(*it);
		if (entity) {
			entity->vfunction27(self->m_24, 0, 100, 0, 0);
		}
		self->m_54.erase(it);
	}
}

#include "unsorted/c_00511881_Field10.h"

// The most IDs the list at +0x54 may hold less its size, or 0 when it holds more.
// FUNCTION: STARFLEETOP 0x0052558c
unsigned short c_00511881_Field10::fn_0052558c()
{
	fn_005254c2_owner * self = (fn_005254c2_owner *)this;
	int count = self->m_54.size();
	if (count <= self->m_60)
		return self->m_60 - count;
	return 0;
}

// HYPOTHESIS: the members 0x0052559e and 0x005257b2 use: the ships of the formation, a second
// list of entities rated by strength, the leader's ID, the target's ID, a count of updates, a
// flag, the IDs of the controlled weapons and the most of them the ships can control.
class fn_005257b2_owner
{
public:
	std::list<fn_00525b71_elem>	m_0;
	std::list<fn_00525bd0_elem>	m_c;
	char	pad18[0xc];
	int	m_24;
	char	pad28[0x8];
	int	m_30;
	char	pad34[0x1c];
	unsigned short	m_50;
	bool	m_52;
	char	pad53[0x1];
	std::list<int>	m_54;
	unsigned short	m_60;
};

// HYPOTHESIS: adds up the weapons the ships' sensors can control, drops the IDs of entities that
// are gone and, now and then, destroys one that no ship's sensors hold.
// FUNCTION: STARFLEETOP 0x0052559e
void tObject_004274f4::fn_0052559e()
{
	fn_005257b2_owner * self = (fn_005257b2_owner *)this;
	int bestLevel = -1;
	tEntityShip * best = 0;
	self->m_60 = 0;
	for (std::list<fn_00525b71_elem>::iterator it = self->m_0.begin(); it != self->m_0.end(); ++it) {
		tEntityShip * ship = (tEntityShip *)g_008e1060.fn_0042496f((*it).field_00);
		if (ship && ship->field_ad4 && ship->field_ad4->vfunction84() && !ship->vfunction32()) {
			self->m_60 += ship->field_ad4->vfunction84()->fn_0043e351();
			int level = ship->field_ad4->vfunction84()->fn_0043e8da();
			if (level > bestLevel) {
				bestLevel = level;
				best = ship;
			}
		}
	}
	bool done = false;
	std::list<int>::iterator next;
	for (std::list<int>::iterator weapon = self->m_54.begin(); weapon != self->m_54.end(); weapon = next) {
		next = weapon;
		++next;
		tPhysicalEntity * entity = (tPhysicalEntity *)g_008e1060.fn_004249d3(*weapon);
		if (!entity) {
			self->m_54.erase(weapon);
		} else if (!done) {
			bool found = false;
			if (best && best->field_ad4 && best->field_ad4->vfunction84()) {
				found = best->field_ad4->vfunction84()->fn_0043eb5f(entity->vfunction12()) != 0;
			}
			if (!found) {
				for (std::list<fn_00525b71_elem>::iterator ally = self->m_0.begin(); !found && ally != self->m_0.end(); ++ally) {
					tEntityShip * ship = (tEntityShip *)g_008e1060.fn_0042496f((*ally).field_00);
					if (ship && ship != best && ship->field_ad4 && ship->field_ad4->vfunction84()) {
						found = ship->field_ad4->vfunction84()->fn_0043eb5f(entity->vfunction12()) != 0;
					}
				}
			}
			if (!found && g_0090be9c->fn_004105b4() <= 0.02) {
				entity->vfunction27(self->m_24, 0, 100, 0, 0);
				self->m_54.erase(weapon);
				done = true;
			}
		}
	}
	fn_005254c2(-1);
}

// HYPOTHESIS: the formation's update: picks a new leader when the old one is gone, hands the
// leader's target to the other ships and rates the entities of the second list.
// FUNCTION: STARFLEETOP 0x005257b2
void tObject_004274f4::fn_005257b2()
{
	fn_005257b2_owner * self = (fn_005257b2_owner *)this;
	tEntityShip * ship = (tEntityShip *)g_008e1060.fn_0042496f(self->m_24);
	if (!ship || (ship->fField5C && !self->m_52)) {
		for (std::list<fn_00525b71_elem>::iterator it = self->m_0.begin(); it != self->m_0.end(); ++it) {
			tEntityShip * other = (tEntityShip *)g_008e1060.fn_0042496f((*it).field_00);
			if (other && (!other->fField5C || self->m_52) &&
				((tObject_00525081 *)this)->fn_00525228((*it).field_00)) {
				fn_00525001((*it).field_00, false);
				break;
			}
		}
		ship = (tEntityShip *)g_008e1060.fn_0042496f(self->m_24);
	}
	if (ship) {
		tAICaptain * captain = reinterpret_cast<tAICaptain *>(
			g_p0090bed4->fn_005235c8(reinterpret_cast<fn_004e2b02_ship_type *>(ship)));
		int role = ((tObject_00525081 *)this)->fn_0052518f(self->m_24);
		if (reinterpret_cast<vfunction33_result *>(ship)->fn_0041021f()) {
			if (role != 1 && role != 3) {
				self->m_30 = captain->field_0xc4;
			} else {
				self->m_30 = captain->field_0xc8;
			}
		} else {
			self->m_30 = ship->vfunction12();
		}
		for (std::list<fn_00525b71_elem>::iterator ally = self->m_0.begin(); ally != self->m_0.end(); ++ally) {
			if (self->m_24 != (*ally).field_00 && (unsigned)(*ally).field_0c >= 2 &&
				((tObject_00525081 *)this)->fn_00525228((*ally).field_00)) {
				(*ally).field_14 = self->m_30;
				tAICaptain * other = reinterpret_cast<tAICaptain *>(g_p0090bed4->fn_005235a7((*ally).field_00));
				if (other) {
					int otherRole = (*ally).field_08;
					if (otherRole != 1 && otherRole != 3) {
						other->fn_0051f9d1(self->m_30);
					} else {
						other->fn_0051f958(self->m_30, otherRole == 3);
					}
				}
			}
		}
	}
	if (++self->m_50 > 100) {
		self->m_50 = 0;
		while (self->m_c.begin() != self->m_c.end()) {
			self->m_c.erase(self->m_c.begin());
		}
	} else {
		for (std::list<fn_00525bd0_elem>::iterator rated = self->m_c.begin(); rated != self->m_c.end(); ++rated) {
			tEntityShip * entity = (tEntityShip *)g_008e1060.fn_0042496f((*rated).field_00);
			if (entity) {
				(*rated).field_04 = (*rated).field_08 = (int)(((entity->vfunction23() + 127) >> 7) * 1.2);
				(*rated).field_14 = entity->vfunction24();
				(*rated).field_0c = 0;
				(*rated).field_10 = fn_005254a3(entity);
			} else {
				(*rated).field_04 = (*rated).field_08 = -65000;
				(*rated).field_0c = 65000;
				(*rated).field_10 = false;
			}
		}
	}
	fn_0052559e();
}

// HYPOTHESIS: whether a ship may fire on a target, counting the damage the formation has already
// promised against it. The arguments are the ship's ID, the target's ID, the damage, where to
// store the strength left and, read as a byte, a flag that makes the test stricter.
// FUNCTION: STARFLEETOP 0x005259b2
bool tObject_00525270::fn_005259b2(int aShipID, int param_2, int param_3, int *param_4, int param_5)
{
	fn_005257b2_owner * self = (fn_005257b2_owner *)this;
	tEntityShip * target = (tEntityShip *)g_008e1060.fn_0042496f(param_2);
	if (!target) {
		return false;
	}
	*param_4 = (target->vfunction23() + 127) >> 7;
	tEntityShip * other = (tEntityShip *)g_008e1060.fn_0042496f(param_2);
	if (!other) {
		return false;
	}
	bool weak = other->vfunction24() < 0.15;
	for (std::list<fn_00525b71_elem>::iterator it = self->m_0.begin(); it != self->m_0.end(); ++it) {
		if ((*it).field_00 == aShipID) {
			if (!((*it).field_04 & 2) || (*it).field_18 || (*it).field_19) {
				return true;
			}
			if ((*it).field_0c == 3) {
				return false;
			}
			if ((*it).field_08 == 3 || (*it).field_08 == 1) {
				std::list<fn_00525bd0_elem>::iterator rated;
				for (rated = self->m_c.begin(); rated != self->m_c.end(); ++rated) {
					if ((*rated).field_00 == param_2) {
						break;
					}
				}
				if (rated == self->m_c.end()) {
					fn_00525bd0_elem elem;
					elem.field_00 = param_2;
					elem.field_04 = elem.field_08 = (int)(((target->vfunction23() + 127) >> 7) * 1.2);
					elem.field_14 = target->vfunction24();
					elem.field_0c = 0;
					elem.field_10 = fn_005254a3(target);
					self->m_c.push_back(elem);
					rated = --self->m_c.end();
				}
				if ((*it).field_08 == 3) {
					if ((*rated).field_08 < 0) {
						return false;
					}
					if (param_3 > (*rated).field_08 - 20 || (*rated).field_14 < 0.25) {
						bool allowed = false;
						if ((*rated).field_10 && (*rated).field_0c <= 0) {
							allowed = (*rated).field_10;
						}
						if (!allowed) {
							return false;
						}
					}
					if (*(bool *)&param_5 && !(*rated).field_10) {
						return false;
					}
				} else {
					if ((*rated).field_08 < -5 && !weak) {
						return false;
					}
					if (*(bool *)&param_5 && (*rated).field_08 < 20 && !weak && (*rated).field_0c > 0) {
						return false;
					}
				}
				(*rated).field_08 -= param_3;
				*param_4 = (*rated).field_08;
				(*rated).field_0c += param_3;
				return true;
			} else {
				return false;
			}
		}
	}
	return true;
}

template<> std::list<fn_00525b71_elem>::_Nodeptr std::list<fn_00525b71_elem>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );
template<> std::list<fn_00525bd0_elem>::_Nodeptr std::list<fn_00525bd0_elem>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );

// The two list elements are declared above; empty lines keep the line numbers.












// MATCH-ONLY: the library's single-element insert, the header's body written out as a
// specialization so that it has source lines in this unit and calls 0x00525bac.
// FUNCTION: STARFLEETOP 0x00525b71
template<> std::list<fn_00525b71_elem>::iterator std::list<fn_00525b71_elem>::insert( iterator _P, const fn_00525b71_elem& _X )
{
	_Nodeptr _S = _P._Mynode();
	_Acc::_Prev( _S ) = _Buynode( _S, _Acc::_Prev( _S ) );
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	allocator.construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return ( iterator( _S ) );
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above.
std::list<fn_00525b71_elem>::iterator (std::list<fn_00525b71_elem>::*g_fn_00525b71)( std::list<fn_00525b71_elem>::iterator, const fn_00525b71_elem& ) = &std::list<fn_00525b71_elem>::insert;

// The library's _Buynode, which the insert above calls: a 0x24-byte node, linked to itself where no
// link is given. MATCH-ONLY: written out as a specialization, so that it stays a call.
// FUNCTION: STARFLEETOP 0x00525bac
template<> std::list<fn_00525b71_elem>::_Nodeptr std::list<fn_00525b71_elem>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
	_Acc::_Next( _S ) = _Narg != 0 ? _Narg : _S;
	_Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
	return ( _S );
}

// MATCH-ONLY: as 0x00525b71; it calls 0x00525c0b.
// FUNCTION: STARFLEETOP 0x00525bd0
template<> std::list<fn_00525bd0_elem>::iterator std::list<fn_00525bd0_elem>::insert( iterator _P, const fn_00525bd0_elem& _X )
{
	_Nodeptr _S = _P._Mynode();
	_Acc::_Prev( _S ) = _Buynode( _S, _Acc::_Prev( _S ) );
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	allocator.construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return ( iterator( _S ) );
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above.
std::list<fn_00525bd0_elem>::iterator (std::list<fn_00525bd0_elem>::*g_fn_00525bd0)( std::list<fn_00525bd0_elem>::iterator, const fn_00525bd0_elem& ) = &std::list<fn_00525bd0_elem>::insert;

// MATCH-ONLY: as 0x00525bac, for a 0x20-byte node.
// FUNCTION: STARFLEETOP 0x00525c0b
template<> std::list<fn_00525bd0_elem>::_Nodeptr std::list<fn_00525bd0_elem>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
	_Acc::_Next( _S ) = _Narg != 0 ? _Narg : _S;
	_Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
	return ( _S );
}
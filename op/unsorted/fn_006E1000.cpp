// Unit:      unsorted/fn_006E1000.cpp
// Functions: 0x006e1160 to 0x006e1f90, 37 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include "unsorted/fn_006e1660_object.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006e0530_lock.h"
#include "unsorted/fn_006e1280_table.h"
#include "unsorted/fn_006e3730_object.h"
#include "unsorted/fn_00424ea9_map.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/tObject_006e3c80.h"

// HYPOTHESIS: the counted pointer to an operation.
class fn_006e1160_ref
{
public:
	fn_006e1160_ref(fn_006e0520_owner* object)
		: mPtr(object ? (::InterlockedIncrement(&object->mRefCount), object) : 0) {}
	~fn_006e1160_ref()
	{
		fn_006e0520_owner* object = mPtr;
		if (object && ::InterlockedDecrement(&object->mRefCount) <= 0)
			delete object;
	}

	fn_006e0520_owner* mPtr;
};

// Takes one entry out of both trees and frees it, as 0x006e36a0 does.
// MATCH-ONLY: the shared members by the names they are claimed with.
inline fn_0060ac82_tree::iterator fn_006e1280_table::fn_erase(fn_0060ac82_tree::iterator where)
{
	tObject_006dbc40* entry = (*where).second;
	fn_0060ac82_tree::iterator old = where;
	((fn_0052e144_Iterator&)where).fn_0052e144();
	((fn_00424ea9_map*)&mTimers)->fn_0060ac82((fn_00424ea9_map::iterator&)old);
	((tObject_006e3c80*)&m14)->FUN_006e3c80(entry->m04);
	((fn_006e3730_object*)entry)->fn_006e3730(1);
	return where;
}

// Drops the entry of one operation; false when there is none.
// MATCH-ONLY: the two trees share the body of find.
inline bool fn_006e1280_table::fn_remove(const fn_006e1160_ref& object)
{
	fn_0060ac82_tree::iterator found = ((fn_0060ac82_tree*)&m14)->FUN_006d3a60((const unsigned long&)object);
	fn_005d9441_tree::iterator& place = (fn_005d9441_tree::iterator&)found;
	if (place._Ptr == m14._Head)
		return false;
	fn_erase((*place).second);
	return true;
}

// HYPOTHESIS: the object at +0x3c of the operation below, the same as fn_006e1280_owner.
class fn_006e1160_object
{
public:
	bool fn_006e1160(int a1);

	CRITICAL_SECTION mSection;
	fn_006e1280_table m18;
};

// Drops the operation a1; false when it is not in the table.
// HYPOTHESIS: not exact in the registers (esi and edi change places), one stack slot (the original
// does not share the erased iterator's with the two results) and the null test of the delete, which
// the original keeps. With the release as a function of its own that test is there, but the result
// goes to bl and the lock's pointer to the stack.
// FUNCTION: STARFLEETOP 0x006e1160
bool fn_006e1160_object::fn_006e1160(int a1)
{
	fn_006e0530_lock lock(&mSection);
	fn_006e1160_ref object(reinterpret_cast<fn_006e0520_owner*>(a1));
	return m18.fn_remove(object);
}

// HYPOTHESIS: an asynchronous operation (state at +0x30, 0x186a0 while it runs) with a fourth
// virtual; its class is not known.
class fn_006e13c0_owner
{
public:
	virtual ~fn_006e13c0_owner();
	virtual void fn_vfunction1();
	virtual void fn_vfunction2();
	virtual void fn_vfunction3(int a1, int a2);
	void fn_006e13c0(int a1, int a2);

	char				pad04[0x2c];
	int					m30;
	char				pad34[0x8];
	fn_006e1160_object	m3c;
};

// FUNCTION: STARFLEETOP 0x006e13c0
void fn_006e13c0_owner::fn_006e13c0(int a1, int a2)
{
	if (m30 == 0x186a0 && m3c.fn_006e1160(a1))
		fn_vfunction3(a1, a2);
}

// HYPOTHESIS: the constructor writes three 16-bit values; the class's two dwords hold them.
// FUNCTION: STARFLEETOP 0x006e1660
fn_006e1660_object::fn_006e1660_object(unsigned short param_1, unsigned short param_2)
{
	unsigned short* words = reinterpret_cast<unsigned short*>(this);
	words[1] = param_1;
	words[2] = param_2;
	words[0] = param_1;
}

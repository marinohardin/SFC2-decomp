// Unit:      unsorted/fn_0046B650.cpp
// Functions: 0x0046b650 to 0x0046bf4d, 22 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)
#include <vector>
#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: the object held at +0x04; only its virtual destructor in slot 3 is used.
class fn_0046b742_Item {
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual ~fn_0046b742_Item();
};

// HYPOTHESIS: the object at 0x00c690d0; slot 5 takes the item and a flag. Other units declare
// only non-virtual members for it.
class fn_0046b742_Owner {
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6( fn_0046b742_Item* item, bool flag );
};

extern fn_0046b742_Owner* g_00c690d0;

// HYPOTHESIS: the symbol table gives no class for 0x0046b6ac, 0x0046b731 or 0x0046b742; they
// are taken to be one class from their adjacency. The vector member at 0x1c is destroyed after
// the destructor's call.
class fn_0046b6ac_Object {
public:
	~fn_0046b6ac_Object();
	void fn_0046b731();
	void fn_0046b742();
	char m00[0x04];
	fn_0046b742_Item* m04;
	char m08[0x08];
	bool m10;
	char m11[0x0b];
	fn_005717f7_vector m1c;
};

// FUNCTION: STARFLEETOP 0x0046b6ac
fn_0046b6ac_Object::~fn_0046b6ac_Object()
{
	fn_0046b731();
}

// FUNCTION: STARFLEETOP 0x0046b742
void fn_0046b6ac_Object::fn_0046b742()
{
	m10 = false;
	if ( m04 ) {
		if ( g_00c690d0 )
			g_00c690d0->vfunction6( m04, true );
		delete m04;
		m04 = 0;
	}
}

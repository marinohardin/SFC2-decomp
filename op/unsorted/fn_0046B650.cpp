// Unit:      unsorted/fn_0046B650.cpp
// Functions: 0x0046b650 to 0x0046bf4d, 22 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)
#include <vector>
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tVisObject.h"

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
// HYPOTHESIS: 0x0046b800 is also a member, from its adjacency and its store of the flag at 0x10.
// HYPOTHESIS: 0x0046b650 is its constructor: it builds the vector that 0x0046b6ac destroys. The
// four-short members are taken to be tRect from the order its default constructor stores them.
// tState_Skirmish.h declares the same object as fn_0046b650_Object.
class fn_0046b6ac_Object {
public:
	fn_0046b6ac_Object();
	~fn_0046b6ac_Object();
	void fn_0046b6df( const tRect* rect, int param2, int param3 );
	void fn_0046b731();
	void fn_0046b742();
	void fn_0046b800( int value );
	void fn_0046b830( int param1 );
	void fn_0046bb11();
	int m00;
	fn_0046b742_Item* m04;
	char m08[0x04];
	int m0c;
	bool m10;
	char m11[0x01];
	tRect m12;
	fn_005717f7_vector m1c;
	char m2c[0x08];
	tRect m34;
	tRect m3c;
	tRect m44;
	int m4c;
	char m50[0x04];
	int m54;
};

// FUNCTION: STARFLEETOP 0x0046b650
fn_0046b6ac_Object::fn_0046b6ac_Object()
{
	m04 = 0;
	m00 = 0;
}

// FUNCTION: STARFLEETOP 0x0046b6ac
fn_0046b6ac_Object::~fn_0046b6ac_Object()
{
	fn_0046b731();
}

// FUNCTION: STARFLEETOP 0x0046b6df
void fn_0046b6ac_Object::fn_0046b6df( const tRect* rect, int param2, int param3 )
{
	m00 = param3;
	fn_0046b731();
	m0c = 0;
	m10 = false;
	m12 = *rect;
	m4c = 0;
	fn_0046b830( param2 );
	fn_0046bb11();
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

// FUNCTION: STARFLEETOP 0x0046b800
void fn_0046b6ac_Object::fn_0046b800( int value )
{
	if ( value == m0c || m0c == 0 )
		m54 = 0;
	else if ( value == 1 )
		m54 = 1;
	else
		m54 = 2;
	m0c = value;
	m10 = true;
}

// HYPOTHESIS: the symbol table gives no class for 0x0046bc50 or 0x0046bc72, and nothing shows
// they share the class above; the two arguments' types are not known.
class fn_0046bc50_Object {
public:
	void fn_0046bc50( int param1, int param2 );
	void fn_0046bc72( int index, int param1, int param2 );
};

// FUNCTION: STARFLEETOP 0x0046bc50
void fn_0046bc50_Object::fn_0046bc50( int param1, int param2 )
{
	for ( int i = 2; i < 0x16; i++ )
		fn_0046bc72( i, param1, param2 );
}

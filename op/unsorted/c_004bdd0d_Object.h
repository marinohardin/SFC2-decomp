//	c_004bdd0d_Object.h: the second text buffer of 500 lines, and its entry.
//	Moved from unsorted/fn_004BD43E.cpp so tListBox_BigChat_Session can read it.

#ifndef c_004bdd0d_Object_h
#define c_004bdd0d_Object_h 1

#include "unsorted/tNetControl.h"	// tString

// HYPOTHESIS: an entry of 0x2c bytes; 0x004bdd5b builds it with tString's default
// constructor and 0x004bd853 destroys it by jumping to tString's destructor.
struct c_004bd805_Entry
{
	c_004bd805_Entry();

	tString text;
	int field_28;
};

// HYPOTHESIS: a second class with the layout of c_004bd805_Object. Its constructor has the same
// bytes as 0x004bd805, and the exe has both call 0x004bdd67 on their own object, so the two may
// share that method through a relation not yet recovered.
class c_004bdd0d_Object
{
public:
	c_004bdd0d_Object();
	~c_004bdd0d_Object();
	void fn_004bde26( tString *text, int value );
	c_004bd805_Entry *fn_004bdf64( int index );

	tString field_0;
	c_004bd805_Entry field_28[ 500 ];
	int field_5618;
	int field_561c;
	int field_5620;
	bool field_5624;
};

// The one instance, defined in unsorted/fn_004BD43E.cpp.
extern c_004bdd0d_Object g_004bdd0d_Object;

#endif	// c_004bdd0d_Object_h

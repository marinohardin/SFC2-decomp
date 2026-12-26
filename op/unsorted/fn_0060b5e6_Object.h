#ifndef fn_0060b5e6_Object_h
#define fn_0060b5e6_Object_h 1

#include "unsorted/fn_005fb14e_tree.h"

// HYPOTHESIS: the object it owns, 0x14 bytes, built by 0x0060b61c.
class fn_0060b61c_Object
{
public:
	fn_0060b61c_Object();
	// HYPOTHESIS: a map at +0x0 (its _Init is the folded string-to-int one); the object is used
	// as c_0060b6d0.
	std::map<std::string, int, fn_0055dd78_less> m_00;
};

// HYPOTHESIS: the class of the global at 0x00c3a6b0 is unnamed; its inline constructor clears
// a flag and a dword; its destructor at 0x0060b909 is registered with atexit.
class fn_0060b5e6_Object
{
public:
	fn_0060b5e6_Object() : field_0(false), field_4(0) {}
	~fn_0060b5e6_Object();
	// HYPOTHESIS: the class is an auto_ptr; 0x0060b8bf assigns it.
	explicit fn_0060b5e6_Object( fn_0060b61c_Object *p ) : field_0( p != 0 ), field_4( (long)p ) {}
	fn_0060b5e6_Object &operator=( const fn_0060b5e6_Object &other ) throw();
	bool field_0;
	long field_4;
};

#endif

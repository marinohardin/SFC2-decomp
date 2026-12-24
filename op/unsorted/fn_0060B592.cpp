#include "unsorted/fn_0074d8ad_Object.h"

// FUNCTION: STARFLEETOP 0x0060b5c6
// FUNCTION: STARFLEETOP 0x0060b5bc
fn_0074d8ad_Object g_00c3a6a0;

// HYPOTHESIS: the object it owns, 0x14 bytes, built by 0x0060b61c.
class fn_0060b61c_Object
{
public:
	fn_0060b61c_Object();
	char m_00[0x14];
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
// FUNCTION: STARFLEETOP 0x0060b5f5
// FUNCTION: STARFLEETOP 0x0060b5e6
fn_0060b5e6_Object g_00c3a6b0;

// FUNCTION: STARFLEETOP 0x0060b666
fn_0060b61c_Object *fn_0060b666()
{
	if ( g_00c3a6b0.field_4 == 0 )
		g_00c3a6b0 = fn_0060b5e6_Object( new fn_0060b61c_Object );
	return (fn_0060b61c_Object *)g_00c3a6b0.field_4;
}

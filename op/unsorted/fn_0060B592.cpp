#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060b57c
void fn_0060b57c()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global of an unnamed class at 0x00c3a6a1; its name is not known.
// FUNCTION: STARFLEETOP 0x0060b5a8
// FUNCTION: STARFLEETOP 0x0060b59c
// FUNCTION: STARFLEETOP 0x0060b592
fn_0074d41f_Object g_00c3a6a1;

// FUNCTION: STARFLEETOP 0x0060b5d2
// FUNCTION: STARFLEETOP 0x0060b5c6
// FUNCTION: STARFLEETOP 0x0060b5bc
fn_0074d8ad_Object g_00c3a6a0;

#include "unsorted/fn_0060b5e6_Object.h"
#include "unsorted/fn_005d0e0c_tree.h"	// the destructor of the map in it (0x005d0dd4)
#include "unsorted/c_0060b6d0.h"








// HYPOTHESIS: a static member, as its guarded destructor shows; its class is not known.
class g_00c3a6b0_Owner
{
public:
	static fn_0060b5e6_Object g_00c3a6b0;
};

// FUNCTION: STARFLEETOP 0x0060b601
// FUNCTION: STARFLEETOP 0x0060b5f5
// FUNCTION: STARFLEETOP 0x0060b5e6
fn_0060b5e6_Object g_00c3a6b0_Owner::g_00c3a6b0;

// FUNCTION: STARFLEETOP 0x0060b61c
fn_0060b61c_Object::fn_0060b61c_Object()
{
	((c_0060b6d0 *)this)->fn_0060b715();
}

// FUNCTION: STARFLEETOP 0x0060b666
fn_0060b61c_Object *fn_0060b666()
{
	if ( g_00c3a6b0_Owner::g_00c3a6b0.field_4 == 0 )
		g_00c3a6b0_Owner::g_00c3a6b0 = fn_0060b5e6_Object( new fn_0060b61c_Object );
	return (fn_0060b61c_Object *)g_00c3a6b0_Owner::g_00c3a6b0.field_4;
}

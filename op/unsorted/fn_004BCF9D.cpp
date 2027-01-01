#include <stdlib.h>
#include "unsorted/c_auto_ptr.h"

// HYPOTHESIS: the owned type is the one 0x004bcfd3 returns; it has no declaration in a header.
#include "unsorted/fn_004bcfd3_class.h"

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global with an empty destructor (the lone
// `ret` at 0x004bd431); the object is not known, so it is written as a function.
// FUNCTION: STARFLEETOP 0x004bcf87
void fn_004bcf87()
{
	atexit( fn_004bd431 );
}

// The class of fn_004bcfd3_class's object under the name the destructor (0x004bd1d1) and the
// assignment (0x004bd187) are claimed with; both are defined in unsorted/fn_004BD000.cpp.
#include "unsorted/fn_004bd1ee_object.h"
template<> c_auto_ptr<fn_004bd1ee_object> &c_auto_ptr<fn_004bd1ee_object>::operator=( const c_auto_ptr<fn_004bd1ee_object> &_Y ) throw();
template<> c_auto_ptr<fn_004bd1ee_object>::~c_auto_ptr();

// HYPOTHESIS: an owning pointer that is a static member (its atexit destructor tests a guard
// byte); the class it belongs to is not known.
class g_0091a288_Owner
{
public:
	static c_auto_ptr<fn_004bd1ee_object> g_0091a288;
};

// FUNCTION: STARFLEETOP 0x004bcfb8
// FUNCTION: STARFLEETOP 0x004bcfac
// FUNCTION: STARFLEETOP 0x004bcf9d
c_auto_ptr<fn_004bd1ee_object> g_0091a288_Owner::g_0091a288;

// FUNCTION: STARFLEETOP 0x004bcfd3
fn_004bcfd3_class *fn_004bcfd3()
{
	if ( g_0091a288_Owner::g_0091a288.get() == 0 )
		g_0091a288_Owner::g_0091a288 = c_auto_ptr<fn_004bd1ee_object>( (fn_004bd1ee_object *)new fn_004bcfd3_class );
	return (fn_004bcfd3_class *)g_0091a288_Owner::g_0091a288.get();
}

#include <memory>

// HYPOTHESIS: the owned type is the one 0x004bcfd3 returns; it has no declaration in a header.
#include "unsorted/fn_004bcfd3_class.h"

// HYPOTHESIS: an owning pointer; the initializer clears a byte flag and then a pointer.
// FUNCTION: STARFLEETOP 0x004bcfac
// FUNCTION: STARFLEETOP 0x004bcf9d
std::auto_ptr<fn_004bcfd3_class> g_0091a288;

// FUNCTION: STARFLEETOP 0x004bcfd3
fn_004bcfd3_class *fn_004bcfd3()
{
	if ( g_0091a288.get() == 0 )
		g_0091a288 = std::auto_ptr<fn_004bcfd3_class>( new fn_004bcfd3_class );
	return g_0091a288.get();
}

#include <string>

#include "unsorted/nChat__tChannelSeed.h"
// The class nChat::tChannelSeed is in unsorted/nChat__tChannelSeed.h; empty lines keep the
// line numbers.









extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005c8a6f
void fn_005c8a6f()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005c8a7b
nChat::tChannelSeed::tChannelSeed(const std::string& name)
    : field_4(name)
{
}

// FUNCTION: STARFLEETOP 0x005c8ab2
std::string nChat::tChannelSeed::fn_005c8ab2()
{
    return fn_005c8acd(field_4);
}

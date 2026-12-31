#include "unsorted/tMetaClientCreator.h"
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060738c
void fn_0060738c()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c3a4a0; its name is not known.
// FUNCTION: STARFLEETOP 0x0060739d
tMatrix g_00c3a4a0;

// FUNCTION: STARFLEETOP 0x006073af
tMetaClientCreator::tMetaClientCreator(const std::string &name)
    : m_0x34(name)
{
}

// MATCH-ONLY: the destructor is empty; its body is the vtable store, the string member's
// destructor and the call to the base destructor that VC6 generates around an empty body. The
// deleting destructor and the destructor itself both come from this definition.
// FUNCTION: STARFLEETOP 0x00607407
// FUNCTION: STARFLEETOP 0x00607423
tMetaClientCreator::~tMetaClientCreator()
{
}

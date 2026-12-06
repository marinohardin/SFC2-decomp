#include "unsorted/tMetaClientCreator.h"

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

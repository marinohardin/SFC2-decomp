// The class nChat::tDecoratedChannelSeed is in unsorted/nChat__tChannelSeed.h.

#include "unsorted/nChat__tChannelSeed.h"
#include "unsorted/fn_0042cd23_Class.h"
#include "unsorted/fn_0042cfd9_Class.h"

// FUNCTION: STARFLEETOP 0x005c8bd4
nChat::tDecoratedChannelSeed::tDecoratedChannelSeed(const std::string& name, const std::string& decoration)
    : tChannelSeed(name), field_14(decoration)
{
}

// The base's implicit destructor, emitted for the constructor's unwinding.
// FUNCTION: STARFLEETOP 0x005c8c2f ??1tChannelSeed@nChat@@QAE@XZ

// HYPOTHESIS: the object fn_0042cfd9 is called on is the one fn_0042cd23 builds; the second
// argument, which that function never reads, is the decoration's address.
// FUNCTION: STARFLEETOP 0x005c8c3a
std::string nChat::tDecoratedChannelSeed::fn_005c8ab2()
{
    fn_0042cd23_Class campaign;
    return fn_005c8acd(((fn_0042cfd9_Class*)&campaign)->fn_0042cfd9(field_4, (int)&field_14));
}

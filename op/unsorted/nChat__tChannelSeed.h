//	unsorted/nChat__tChannelSeed.h: nChat::tChannelSeed and nChat::tDecoratedChannelSeed. Their
//	functions are in unsorted/nChat__tChannelSeed.cpp and unsorted/nChat__tDecoratedChannelSeed.cpp.

#if !defined( nChat__tChannelSeed_h )
#define nChat__tChannelSeed_h

#include <string>

// Name from the exe's RTTI; its one slot is the vtable at 0x007b4528.
// HYPOTHESIS: the class holds a std::string at +0x4 behind its vtable, copied from the argument
// by the constructor 0x005c8a7b; only that constructor confirms it.
namespace nChat { class tChannelSeed
{
public:
    tChannelSeed(const std::string& name);
    virtual std::string fn_005c8ab2();
    // HYPOTHESIS: a member returning std::string; the call keeps this in ecx and the callee pops its arguments.
    std::string fn_005c8acd(const std::string& name);

    std::string field_4;
}; }

typedef char tChannelSeed_size_is_0x14[sizeof(nChat::tChannelSeed) == 0x14 ? 1 : -1];

// Name and base from the exe's RTTI; its vtable 0x007b4530 replaces the one slot with
// 0x005c8c3a. The constructor is 0x005c8bd4.
// HYPOTHESIS: the constructor takes the name as the base's does, and the class adds no member;
// neither is recovered (the class recovery's 0x18 bytes is not confirmed by any use).
namespace nChat { class tDecoratedChannelSeed : public tChannelSeed
{
public:
    tDecoratedChannelSeed(const std::string& name);
    virtual std::string fn_005c8ab2();
}; }

typedef char tDecoratedChannelSeed_size_is_0x14[sizeof(nChat::tDecoratedChannelSeed) == 0x14 ? 1 : -1];

#endif

#include <string>

// HYPOTHESIS: the class holds a std::string at +0x4 behind its vtable, copied from the argument.
namespace nChat { class tChannelSeed
{
public:
    tChannelSeed(const std::string& name);
    virtual std::string fn_005c8ab2();
    // HYPOTHESIS: a member returning std::string; the call keeps this in ecx and the callee pops its arguments.
    std::string fn_005c8acd(const std::string& name);

    std::string field_4;
}; }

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

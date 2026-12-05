#include <string>

// HYPOTHESIS: the class holds a std::string at +0x4 behind its vtable, copied from the argument.
namespace nChat { class tChannelSeed
{
public:
    tChannelSeed(const std::string& name);
    virtual void fn_005c8ab2();

    std::string field_4;
}; }

// FUNCTION: STARFLEETOP 0x005c8a7b
nChat::tChannelSeed::tChannelSeed(const std::string& name)
    : field_4(name)
{
}

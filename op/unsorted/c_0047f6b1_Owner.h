//	c_0047f6b1_Owner.h: the view of the object fn_0047f6b1 works on.
// Evidence:  calls (class and original file unknown)

#ifndef c_0047f6b1_Owner_h
#define c_0047f6b1_Owner_h 1

#include <string>

// HYPOTHESIS: owner class unknown; the std::string member sits at 0x20.
class c_0047f6b1_Owner
{
public:
    void fn_0047f6b1();

    char pad_000[0x20];
    std::string m_20;
    char pad_030[0x74];
    char m_a4;
};

#endif // c_0047f6b1_Owner_h

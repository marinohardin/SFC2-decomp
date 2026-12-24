//	fn_004602b2_class.h: the view of the campaign selector state that 0x004602b2 is written on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004602b2_class_h
#define fn_004602b2_class_h 1

#include <string>
#include "unsorted/fn_004d290d_object.h"

// HYPOTHESIS: the owning class is not identified; members are named by offset. The text at
// +0xbc is a std::string (assigned through std::string::assign at 0x00403b49), and the
// times at +0xd0 and +0xd8 are doubles.
class fn_004602b2_class
{
public:
    void fn_004602b2(const std::string &text, int seconds, bool exit);
    void fn_0046052c();
    double fn_0046034f();
    void fn_00460539(const std::string &text, const std::string &name);
    void fn_00460610();

    char pad_000[0x2c];
    fn_004d290d_object m_2c;
    bool m_90;
    std::string m_94;
    char pad_0a4[0xbc - 0xa4];
    std::string m_bc;
    char pad_0cc[0xd0 - 0xcc];
    double m_d0;
    double m_d8;
    long m_e0;
};

#endif	// fn_004602b2_class_h

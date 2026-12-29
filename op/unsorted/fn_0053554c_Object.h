//	fn_0053554c_Object.h: the class 0x0053554c constructs.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0053554c_Object_h
#define fn_0053554c_Object_h 1

#include <string>

// HYPOTHESIS: the class name and the member types other than the two strings are unknown; the
// constructor leaves +0x00 and +0x14 unset.
class fn_0053554c_Object
{
public:
    fn_0053554c_Object();

    int m_00;
    std::string m_04;
    int m_14;
    std::string m_18;
};

#endif	// fn_0053554c_Object_h

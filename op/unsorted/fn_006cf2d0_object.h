//	fn_006cf2d0_object.h: the 20-byte value fn_0045e63a_record holds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006cf2d0_object_h
#define fn_006cf2d0_object_h 1

#include <string>
#include "unsorted/fn_006cf290_object.h"

// HYPOTHESIS: a 20-byte value built from a text and a number; it is copied as plain data.
// Its default constructor is the base's (0x0045e5f7 calls 0x006cf290).
class fn_006cf2d0_object : public fn_006cf290_object
{
public:
    fn_006cf2d0_object() {}
    fn_006cf2d0_object(const std::string &text, long value);

#ifdef FN_006CF2D0_TEXT_MEMBERS	// MATCH-ONLY: the declarations swap two register loads in 0x005d6617
    static fn_006cf2d0_object FUN_006cf310();
    std::string FUN_006cf6a0() const;
#endif
};

#endif

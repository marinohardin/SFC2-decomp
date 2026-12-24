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
};

#endif

//	fn_006cf2d0_object.h: the 20-byte value fn_0045e63a_record holds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006cf2d0_object_h
#define fn_006cf2d0_object_h 1

#include <string>

// HYPOTHESIS: a 20-byte value built from a text and a number; it is copied as plain data.
class fn_006cf2d0_object
{
public:
    fn_006cf2d0_object(const std::string &text, long value);

    char pad_000[0x14];
};

#endif

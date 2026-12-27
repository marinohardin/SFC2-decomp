//	fn_005d913f_object.h: a string with a counted pointer, and the object it points to.
// Evidence:  calls (original names and files unknown)

#ifndef fn_005d913f_object_h
#define fn_005d913f_object_h 1

#include <string>

#include "unsorted/fn_0046de63_object_data.h"

// HYPOTHESIS: an object holding a std::string at +0x00 (its destructor is the inlined
// _Tidy(true) at the end) and a pointer at +0x10.
class fn_005d913f_object
{
public:
    fn_005d913f_object(const fn_005d913f_object &other);
    ~fn_005d913f_object();

    std::string m00;
    fn_0046de63_object *m10;
};

#endif

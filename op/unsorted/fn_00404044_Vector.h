// unsorted/fn_00404044_Vector.h: the vector 0x00404044 erases from.

#if !defined( fn_00404044_Vector_h )
#define fn_00404044_Vector_h

#include <string>

// HYPOTHESIS: std::vector<std::string>::erase(first, last); the vector's end pointer sits at +8.
class fn_00404044_Vector
{
public:
    char pad_00[0x08];
    std::string* _Last;
    std::string* fn_00404044(std::string* _F, std::string* _L);
};

#endif

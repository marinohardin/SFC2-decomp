//	fn_00402b73_Src.h: the object 0x00402b73 copies a locale out of.

#ifndef fn_00402b73_Src_h
#define fn_00402b73_Src_h 1

#include <locale>

// HYPOTHESIS: std::ios_base::getloc; m20 is its locale member, returned by
// value, so the copy constructor calls the locale's reference increment
class fn_00402b73_Src
{
public:
    std::locale fn_00402b73() const;
    char pad[0x20];
    std::locale m20;
};

#endif

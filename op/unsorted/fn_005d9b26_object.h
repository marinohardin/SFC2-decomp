//	fn_005d9b26_object.h: a string with keyed data, stored in the registry.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d9b26_object_h
#define fn_005d9b26_object_h 1

#include <windows.h>
#include <string>
#include "unsorted/fn_005d91cc_object.h"

class fn_006ed560_object;
class fn_006ee3d0_result;

// HYPOTHESIS: an object built from a string: the string at +0x00, a dword at +0x10 and a
// byte at +0x14, both cleared.
class fn_005d9b26_object
{
public:
    fn_005d9b26_object(const std::string &name);
    char fn_005d9b58(const char *param_1);
    char fn_005d9e88(const unsigned char *data, unsigned int size);
    void fn_005d9bb8(const std::string &param_1);
    std::string fn_005d9be5();
    void fn_005d9cd3(fn_006ed560_object *param_1) const;
    fn_006ee3d0_result fn_005d9db1() const;
    char fn_005d9f33(HKEY root) const;
    char fn_005d9ffe(HKEY root);

    std::string m00;
    fn_005d91cc_object m10;
    char m14;
};

#endif

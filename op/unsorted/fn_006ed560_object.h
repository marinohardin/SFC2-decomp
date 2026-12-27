#ifndef fn_006ed560_object_h
#define fn_006ed560_object_h 1

#include <string>

class fn_006ee3d0_result;
class fn_006ee740_result;

// HYPOTHESIS: an object 0x006ed560 (763 bytes, in the SDK's code) fills from a byte buffer
// and its length; 0x10b4 bytes, built by 0x006ed510. Its name and purpose are not known.
class fn_006ed560_object
{
public:
    fn_006ed560_object();
    ~fn_006ed560_object();
    void fn_006ed560(const unsigned char *data, unsigned int size);
    fn_006ee3d0_result fn_006ee3d0(long data, long size);
    fn_006ee740_result fn_006ee740(const unsigned char *data, unsigned int size);

    char m_0x00[0x1048];
    // HYPOTHESIS: two strings, destroyed by 0x005d9e48 through 0x005da20a (std::string's _Tidy).
    std::string m1048;
    std::string m1058;
    char m_0x1068[0x48];
    bool m_0x10b0;
};

#endif	// fn_006ed560_object_h

//	fn_006e1db0_object.h: a registry key and the buffer its values are read into.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e1db0_object_h
#define fn_006e1db0_object_h 1

#include <windows.h>
#include <string>

class fn_006ee3d0_result;

// HYPOTHESIS: a registry key: 0x006e1db0 opens the key named by the string under a root key,
// 0x006e1e30 closes it, the byte at +0x08 is set while it is open and 0x006e22f0 writes a
// named binary value. The two trailing flags are not known.
class fn_006e1db0_object
{
public:
    fn_006e1db0_object(HKEY root, const std::string &path, bool param_3, bool param_4);
    ~fn_006e1db0_object();
    // HYPOTHESIS: opens a key under the root key of this number.
    bool fn_006e1f60(int root, const std::string &path, bool create, bool keep);
    void fn_006e1e90();
    // HYPOTHESIS: reads a named value into the buffer at +0x1c; returns its type, 0 on failure.
    unsigned long fn_006e1eb0(const std::string &name, unsigned long &size);
    bool fn_006e1f90(HKEY root, const std::string &path, bool create, bool keep);
    bool fn_006e22f0(const std::string &name, long data, long size);
    // HYPOTHESIS: reads a named binary value into the counted result; 0 on success.
    long fn_006e2190(const std::string &name, fn_006ee3d0_result *out);

    char m_0x00[0x04];
    HKEY m04;
    bool m08;
    std::string m0c;    // the key's path
    char *m1c;          // the last value read
    unsigned long m20;  // the size of m1c
    char m_0x24[0x08];
};

#endif

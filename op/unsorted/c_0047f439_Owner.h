//	c_0047f439_Owner.h: the class 0x0047f439 and 0x0047f4ff are written on.
// Evidence:  calls (original name and file unknown)

#ifndef c_0047f439_Owner_h
#define c_0047f439_Owner_h 1

#include <string>

// HYPOTHESIS: owner class unknown; the two helpers are thiscall methods on the same object.
class c_0047f439_Owner
{
public:
    void fn_0047f4ff();
    void fn_0047f62e(const char *text, const std::string &name);
    void fn_0047f439(int code);

    char pad_000[0xac];
    char m_ac;
    char pad_0ad;
    char m_ae;
};

#endif	// c_0047f439_Owner_h

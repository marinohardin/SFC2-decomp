//	c_0047f439_Owner.h: the class 0x0047f439 and 0x0047f4ff are written on.
// Evidence:  calls (original name and file unknown)

#ifndef c_0047f439_Owner_h
#define c_0047f439_Owner_h 1

#include <string>
#include "unsorted/fn_004d27fa_owner.h"

// HYPOTHESIS: owner class unknown; the two helpers are thiscall methods on the same object.
class c_0047f439_Owner
{
public:
    void fn_0047f4ff();
    // HYPOTHESIS: shows a text and a time in seconds; no caller is recovered.
    void fn_0047f53c(const char *text, int seconds);
    void fn_0047f62e(const char *text, const std::string &name);
    void fn_0047f439(int code);

    char pad_000[0x20];
    std::string m_20;
    char pad_030[0x10];
    fn_004d27fa_owner m_40;
    char m_a4;
    char pad_0a5[0x7];
    char m_ac;
    char pad_0ad;
    char m_ae;
};

#endif	// c_0047f439_Owner_h

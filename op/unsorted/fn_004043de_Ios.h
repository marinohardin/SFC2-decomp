//	fn_004043de_Ios.h: the stand-in for the library's basic_ios that 0x004043de (its init) is claimed on.
// Evidence:  calls (the library's own class; the claim cannot use its name)

#ifndef fn_004043de_Ios_h
#define fn_004043de_Ios_h 1

#include <ios>

class fn_004043de_Ios : public std::ios_base
{
public:
    void fn_004043de(std::streambuf* _S, bool _Isstd);
    // HYPOTHESIS: basic_ios's own inline clear and setstate, which add badbit without a buffer.
    void clear(iostate _St = goodbit, bool _Ex = false)
        {ios_base::clear((iostate)(_Sb == 0 ? (int)_St | (int)badbit : (int)_St), _Ex); }
    void setstate(iostate _St, bool _Ex = false)
        {if (_St != goodbit) clear((iostate)((int)rdstate() | (int)_St), _Ex); }
    std::streambuf* _Sb;
    std::ostream* _Tiestr;
    char _Fillch;
};

#endif	// fn_004043de_Ios_h

//	fn_00404184_Locale.h: the stand-in for std::locale that 0x00404184, its default constructor, is claimed on.
// Evidence:  calls (the library's own class; the claim cannot use its name)

#ifndef fn_00404184_Locale_h
#define fn_00404184_Locale_h 1

#include <locale>

// HYPOTHESIS: the out-of-line copy of the library's inline std::locale default constructor (the
// header defines it in the class, so it cannot be redefined); written out as a stand-in class.
// m0 is the implementation pointer, taken from std::locale::_Init at 0x0074c431; the global at
// 0x00c8032c is std::locale::_Locimp::_Global.
// MATCH-ONLY: a template, because the compiler lets a template name those two members, which
// the library's header keeps to its own classes.
template<class T>
class fn_00404184_LocaleT
{
public:
    fn_00404184_LocaleT() throw();
    std::locale::_Locimp* m0;
};

#endif	// fn_00404184_Locale_h

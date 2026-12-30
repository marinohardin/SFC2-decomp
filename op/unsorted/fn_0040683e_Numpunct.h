//	fn_0040683e_Numpunct.h: the library's numpunct<char>, by the name its _Init is claimed under.
// Evidence:  calls (moved from unsorted/fn_00406000.cpp because two units use it)

#ifndef fn_0040683e_Numpunct_h
#define fn_0040683e_Numpunct_h 1

#include <locale>

// HYPOTHESIS: the library's numpunct<char>::_Init instance, written on a stand-in class of
// the facet's layout (vtable and reference count, then grouping, the two separators and the
// two names).
class fn_0040683e_Numpunct
{
public:
    void fn_0040683e(const std::_Locinfo& _Lobj);
    void* m_00;
    size_t m_04;
    const char* _Gr;
    char _Dp;
    char _Ks;
    const char* _Nf;
    const char* _Nt;
};

#endif	// fn_0040683e_Numpunct_h

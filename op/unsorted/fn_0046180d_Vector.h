//	unsorted/fn_0046180d_Vector.h
//
//	The function of this class is in unsorted/fn_00461528.cpp.

#if !defined( fn_0046180d_Vector_h )
#define fn_0046180d_Vector_h

#include <string>

// HYPOTHESIS: the library's vector<std::string> copy constructor, written on a class of the
// vector's layout (allocator byte, first, last, end).
class fn_0046180d_Vector
{
public:
    fn_0046180d_Vector(const fn_0046180d_Vector& _X);
    char _A;
    std::string* _First;
    std::string* _Last;
    std::string* _End;
    // MATCH-ONLY: the library writes this as a conditional expression, which folds into the
    // allocation's clamp; the original keeps the two zero paths apart.
    unsigned int size() const { if (_First == 0) return 0; return _Last - _First; }
};

#endif

#include "unsorted/tCampaignInfo.h"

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

// MATCH-ONLY: calls the string vector's copy constructor by the name its body is claimed under.
template<> inline std::vector<std::string>::vector(const std::vector<std::string>& _X)
{
    ((fn_0046180d_Vector*)this)->fn_0046180d_Vector::fn_0046180d_Vector((const fn_0046180d_Vector&)_X);
}

// MATCH-ONLY: calls the pointer vector's copy constructor by the name its body is claimed under.
inline fn_005717f7_vector::fn_005717f7_vector(const fn_00571b81_vector& x)
{
    ((fn_00571b81_vector*)this)->fn_00571b81_vector::fn_00571b81_vector(x);
}

inline fn_00604f1d_object::fn_00604f1d_object(const fn_00604f1d_object &other)
    : fn_005717f7_vector((const fn_00571b81_vector&)other)
{
}

// FUNCTION: STARFLEETOP 0x00461528
tCampaignInfo::tCampaignInfo(const tCampaignInfo &other)
    : nDatabase::tDatabaseObject(other),
      m_48(other.m_48),
      m_58(other.m_58),
      m_68(other.m_68),
      m_78(other.m_78),
      m_88(other.m_88),
      m_98(other.m_98),
      m_a8(other.m_a8),
      m_b8(other.m_b8),
      m_bc(other.m_bc),
      m_c0(other.m_c0),
      m_c4(other.m_c4),
      m_d4(other.m_d4),
      m_e4(other.m_e4),
      m_f4(other.m_f4),
      m_f8(other.m_f8),
      m_108(other.m_108),
      m_138(other.m_138),
      m_13c(other.m_13c),
      m_140(other.m_140),
      m_144(other.m_144),
      m_148(other.m_148),
      m_158(other.m_158)
{
}

// MATCH-ONLY: the destructor's own code (0x0042ceae) is the member and base destructors the
// compiler runs; its recorded boundary stops after 18 bytes, so it is claimed only through the
// deleting destructor, which is exact.
// FUNCTION: STARFLEETOP 0x004617f1
tCampaignInfo::~tCampaignInfo()
{
}

#include <vector>
#include <stdlib.h>
#include <string>

void fn_004064d5(std::string* _P, const std::string& _V);

// MATCH-ONLY: the library's _Allocate helper, which the original inlined.
inline std::string* fn_0046180d_Allocate(int _N, std::string*)
{
    if (_N < 0)
        _N = 0;
    return (std::string*)operator new((unsigned int)_N * sizeof(std::string));
}

// MATCH-ONLY: the library's _Ucopy helper, which the original inlined.
inline std::string* fn_0046180d_Ucopy(std::string* _F, std::string* _L, std::string* _P)
{
    for (; _F != _L; ++_P, ++_F)
        fn_004064d5(_P, *_F);
    return _P;
}

// FUNCTION: STARFLEETOP 0x0046180d
fn_0046180d_Vector::fn_0046180d_Vector(const fn_0046180d_Vector& _X)
{
    _A = _X._A;
    _First = fn_0046180d_Allocate((int)_X.size(), (std::string*)0);
    _Last = fn_0046180d_Ucopy(_X._First, _X._Last, _First);
    _End = _Last;
}

#include "unsorted/fn_00461875_Iterator.h"
#include "unsorted/fn_00461875_Element.h"

















// FUNCTION: STARFLEETOP 0x00461875
fn_00461875_Iterator fn_00461875(fn_00461875_Element* _F, fn_00461875_Element* _L, fn_00461875_Iterator _O)
{
    for (; _F != _L; ++_F)
    {
        fn_00461875_Iterator* _P = &_O;
        _P->fn_vfunction2(_F);
    }
    return _O;
}

// HYPOTHESIS: the atexit registration of a global whose destructor wrapper is the
// one-byte function at 0x004bd431.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00461903
void fn_00461903()
{
    atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0046190f
void fn_0046190f()
{
    atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0046191b
void fn_0046191b()
{
    atexit(fn_004bd431);
}

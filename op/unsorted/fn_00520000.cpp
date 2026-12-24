#include <list>

// HYPOTHESIS: the symbol table gives std::vector<tObject_0051e3ac_entry>::erase(first, last);
// that element type is declared only inside tAICaptain.cpp, so a reduced layout stands in here
// (16-byte elements, first at +4, last at +8) until it has a shared header.
struct fn_005208d2_Elem {
    int a;
    int b;
    int c;
    int d;
};

struct fn_005208d2_Vec {
    int field_0;
    fn_005208d2_Elem* first;
    fn_005208d2_Elem* last;
    fn_005208d2_Elem* fn_005208d2(fn_005208d2_Elem* dest, fn_005208d2_Elem* src);
};

// MATCH-ONLY: stands for the copy and destroy helpers the original inlined; they take the
// position by reference.
inline fn_005208d2_Elem* fn_005208d2_Copy(fn_005208d2_Elem* f, fn_005208d2_Elem* l, fn_005208d2_Elem* d)
{
    for (; f != l; ++f, ++d) {
        *d = *f;
    }
    return d;
}

inline void fn_005208d2_Destroy(fn_005208d2_Elem*& f, fn_005208d2_Elem* l)
{
    f = l;
}

// Unclaimed: the symbol is std::vector erase of a type declared in tAICaptain.cpp
fn_005208d2_Elem* fn_005208d2_Vec::fn_005208d2(fn_005208d2_Elem* dest, fn_005208d2_Elem* src)
{
    fn_005208d2_Elem* i = fn_005208d2_Copy(src, last, dest);
    fn_005208d2_Destroy(src, last);
    last = i;
    return dest;
}

// The library's std::list<int>::_Buynode: a 0xc-byte node, linked to itself where no link is given.
// MATCH-ONLY: the library's body written as an inline specialization, so that it has source lines.
// FUNCTION: STARFLEETOP 0x0052090a
template<> inline std::list<int>::_Nodeptr std::list<int>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
    _Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
    _Acc::_Next( _S ) = _Narg != 0 ? _Narg : _S;
    _Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
    return _S;
}

// MATCH-ONLY: never called; constructing the list makes VC6 emit the function above.
void fn_0052090a_use()
{
    new std::list<int>;
}

#include "unsorted/tAIData.h"

// FUNCTION: STARFLEETOP 0x00520966
tAIData::tAIData(char param_1, int param_2)
{
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    m_10 = param_1;
    field_14 = param_2;
    field_18 = 0;
    field_1c = 0;
}

// FUNCTION: STARFLEETOP 0x005209db
const char* tAIData::vfunction5()
{
    return "AIData";
}

// HYPOTHESIS: 0x005288cb destroys the object at +0x18; its class is unknown, so it is declared
// here by address (the original calls it as a member).
void fn_005288cb(void* p);

// HYPOTHESIS: the original also stores the tETrait vtable 0x007b01b0 under an EH frame at the end;
// tETrait has no header yet, so that part is missing here.
// FUNCTION: STARFLEETOP 0x005209a3
// FUNCTION: STARFLEETOP 0x005209e1
tAIData::~tAIData()
{
    if (field_18 != 0)
    {
        fn_005288cb(field_18);
    }
}

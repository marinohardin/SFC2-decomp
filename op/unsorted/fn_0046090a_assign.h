//	fn_0046090a_assign.h: std::vector<std::string>::operator=.
// Evidence:  0x0046090a, the library's vector assignment for strings.

#if !defined( fn_0046090a_assign_h )
#define fn_0046090a_assign_h

#include <string>
#include <vector>

// MATCH-ONLY: written out so that every unit that emits it compiles the same copy;
// fn_emit_0046090a in unsorted/fn_00460000.cpp makes that unit emit it.
// FUNCTION: STARFLEETOP 0x0046090a
template<>
inline std::vector<std::string> &std::vector<std::string>::operator=(const std::vector<std::string> &_X)
{
    if (this == &_X)
        ;
    else if (_X.size() <= size())
    {
        iterator _S = copy(_X.begin(), _X.end(), _First);
        _Destroy(_S, _Last);
        _Last = _First + _X.size();
    }
    else if (_X.size() <= capacity())
    {
        const_iterator _S = _X.begin() + size();
        copy(_X.begin(), _S, _First);
        _Ucopy(_S, _X.end(), _Last);
        _Last = _First + _X.size();
    }
    else
    {
        _Destroy(_First, _Last);
        allocator.deallocate(_First, _End - _First);
        _First = allocator.allocate(_X.size(), (void *)0);
        _Last = _Ucopy(_X.begin(), _X.end(), _First);
        _End = _Last;
    }
    return (*this);
}

#endif

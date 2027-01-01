//	fn_00402fe2_sstream.h: <sstream> with the original's string buffer.
//
//	The original's overflow differs from the one in the compiler's own <sstream> (it doubles a large
//	buffer), and it is a virtual function, so every unit that uses a string stream emits it. A unit that
//	sees only the compiler's header emits another function under the same name; include this instead.
#ifndef fn_00402fe2_sstream_h
#define fn_00402fe2_sstream_h 1

#include <sstream>

// MATCH-ONLY: inline, as the library's members are, so that every unit's copy is this one.
// FUNCTION: STARFLEETOP 0x00402fe2
template<> inline int std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> >::overflow(int _C)
{
    if (std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(), _C))
        return (std::char_traits<char>::not_eof(_C));
    else if (pptr() != 0 && pptr() < epptr())
    {
        *_Pninc() = std::char_traits<char>::to_char_type(_C);
        return (_C);
    }
    else if (_Strmode & _Constant)
        return (std::char_traits<char>::eof());
    else
    {
        size_t _Os = gptr() == 0 ? 0 : epptr() - eback();
        // Not as the header writes it (always _Os + _Alsize): the exe doubles a large buffer.
        size_t _Ns = _Os < _Alsize ? _Os + _Alsize : _Os + _Os + 1;
        char *_P = _Al.allocate(_Ns, (void *)0);
        if (0 < _Os)
            std::char_traits<char>::copy(_P, eback(), _Os);
        else if (_ALSIZE < _Alsize)
            _Alsize = _ALSIZE;
        if (_Strmode & _Allocated)
            _Al.deallocate(eback(), _Os);
        _Strmode |= _Allocated;
        if (_Os == 0)
        {
            _Seekhigh = _P;
            setp(_P, _P + _Ns);
            setg(_P, _P, _P);
        }
        else
        {
            _Seekhigh = _Seekhigh - eback() + _P;
            setp(pbase() - eback() + _P, pptr() - eback() + _P, _P + _Ns);
            if (_Strmode & _Noread)
                setg(_P, _P, _P);
            else
                setg(_P, gptr() - eback() + _P, pptr() + 1);
        }
        *_Pninc() = std::char_traits<char>::to_char_type(_C);
        return (_C);
    }
}

#endif	// fn_00402fe2_sstream_h

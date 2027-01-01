#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include <fstream>
#include "unsorted/fn_00402fe2_sstream.h"

#include "unsorted/fn_00404230_open.h"
template<> void std::stringbuf::_Tidy();	// MATCH-ONLY: called (0x004041b2), never emitted here
template<> char* std::streambuf::_Gndec();	// MATCH-ONLY: defined in unsorted/fn_00404000.cpp (0x00404014)

template<> char* std::streambuf::_Pninc();	// MATCH-ONLY: defined in unsorted/fn_00404000.cpp (0x00404034)

// Declared ahead of the first use of stringbuf's vtable; defined below in address order.
template<> inline std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> >::~basic_stringbuf();
template<> inline std::basic_istream<char, std::char_traits<char> >::~basic_istream();

// MATCH-ONLY: the library's stream buffer members that this unit holds, each written out as the
// library header writes it, so that its claim has a line of its own.
// FUNCTION: STARFLEETOP 0x00403131
template<>
inline int std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> >::pbackfail(int _C)
{
    if (gptr() == 0 || gptr() <= eback()
        || !std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(), _C)
            && !std::char_traits<char>::eq(std::char_traits<char>::to_char_type(_C), gptr()[-1])
            && _Strmode & _Constant)
        return (std::char_traits<char>::eof());
    else
    {
        gbump(-1);
        if (!std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(), _C))
            *gptr() = std::char_traits<char>::to_char_type(_C);
        return (std::char_traits<char>::not_eof(_C));
    }
}

// FUNCTION: STARFLEETOP 0x00403179
template<>
inline int std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> >::underflow()
{
    if (gptr() == 0)
        return (std::char_traits<char>::eof());
    else if (gptr() < egptr())
        return (std::char_traits<char>::to_int_type(*gptr()));
    else if (_Strmode & _Noread || pptr() == 0
        || pptr() <= gptr() && _Seekhigh <= gptr())
        return (std::char_traits<char>::eof());
    else
    {
        if (_Seekhigh < pptr())
            _Seekhigh = pptr();
        setg(eback(), gptr(), _Seekhigh);
        return (std::char_traits<char>::to_int_type(*gptr()));
    }
}

// FUNCTION: STARFLEETOP 0x004031ca
template<>
inline std::stringbuf::pos_type std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> >::seekoff(std::stringbuf::off_type _O,
    std::ios_base::seekdir _Way, std::ios_base::openmode _Which)
{
    if (pptr() != 0 && _Seekhigh < pptr())
        _Seekhigh = pptr();
    if (_Which & std::ios_base::in && gptr() != 0)
    {
        if (_Way == std::ios_base::end)
            _O += _Seekhigh - eback();
        else if (_Way == std::ios_base::cur && !(_Which & std::ios_base::out))
            _O += gptr() - eback();
        else if (_Way != std::ios_base::beg)
            _O = std::_BADOFF;
        if (0 <= _O && _O <= _Seekhigh - eback())
        {
            gbump(eback() - gptr() + _O);
            if (_Which & std::ios_base::out && pptr() != 0)
                setp(pbase(), gptr(), epptr());
        }
        else
            _O = std::_BADOFF;
    }
    else if (_Which & std::ios_base::out && pptr() != 0)
    {
        if (_Way == std::ios_base::end)
            _O += _Seekhigh - eback();
        else if (_Way == std::ios_base::cur)
            _O += pptr() - eback();
        else if (_Way != std::ios_base::beg)
            _O = std::_BADOFF;
        if (0 <= _O && _O <= _Seekhigh - eback())
            pbump(eback() - pptr() + _O);
        else
            _O = std::_BADOFF;
    }
    else
        _O = std::_BADOFF;
    return (pos_type(_O));
}

// FUNCTION: STARFLEETOP 0x004032e8
template<>
inline std::stringbuf::pos_type std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> >::seekpos(std::stringbuf::pos_type _P,
    std::ios_base::openmode _Which)
{
    std::streamoff _O = (std::streamoff)_P;
    if (pptr() != 0 && _Seekhigh < pptr())
        _Seekhigh = pptr();
    if (_O == std::_BADOFF)
        ;
    else if (_Which & std::ios_base::in && gptr() != 0)
    {
        if (0 <= _O && _O <= _Seekhigh - eback())
        {
            gbump(eback() - gptr() + _O);
            if (_Which & std::ios_base::out && pptr() != 0)
                setp(pbase(), gptr(), epptr());
        }
        else
            _O = std::_BADOFF;
    }
    else if (_Which & std::ios_base::out && pptr() != 0)
    {
        if (0 <= _O && _O <= _Seekhigh - eback())
            pbump(eback() - pptr() + _O);
        else
            _O = std::_BADOFF;
    }
    else
        _O = std::_BADOFF;
    return (std::streampos(_O));
}

// MATCH-ONLY: exists only to make this unit emit the four functions above; not a function of the
// original.
#pragma inline_depth( 0 )
void fn_emit_00403131()
{
    std::stringbuf buffer;
}
#pragma inline_depth()






namespace std { template<> bool _Ungetc(const char& _C, FILE* _Fi, size_t _N); }	// 0x0040608b

// Declared ahead of the first use of filebuf's vtable; defined below in address order.
template<> inline int std::filebuf::overflow(int _C);
template<> inline int std::filebuf::pbackfail(int _C);
template<> inline int std::filebuf::underflow();
template<> inline int std::filebuf::uflow();
template<> inline std::filebuf::pos_type std::filebuf::seekoff(std::filebuf::off_type _O,
    std::ios_base::seekdir _Way, std::ios_base::openmode);
template<> inline std::filebuf::pos_type std::filebuf::seekpos(std::filebuf::pos_type _P,
    std::ios_base::openmode);
template<> inline std::streambuf* std::filebuf::setbuf(char* _S, std::streamsize _N);

// The library's std::ifstream constructor taking (name, mode); the exe names its vtable
// 0x00795704 basic_ifstream<char>.
// FUNCTION: STARFLEETOP 0x004033ab
std::ifstream::ifstream(const char* _S, std::ios_base::openmode _M)
    : std::basic_istream<char, std::char_traits<char> >(&_Fb)
{
    if (_Fb.open(_S, _M | in) == 0)
        setstate(failbit);
}

// The library's input stream destructor, written as the header writes it.
// FUNCTION: STARFLEETOP 0x00403450
template<>
inline std::basic_istream<char, std::char_traits<char> >::~basic_istream()
{
}

// FUNCTION: STARFLEETOP 0x0040345f
std::ifstream::~ifstream()
{
}

// HYPOTHESIS: a caller in the original constructs a std::ifstream and so uses this instantiation.
template class std::basic_ifstream<char, std::char_traits<char> >;

// FUNCTION: STARFLEETOP 0x00403aaa
// FUNCTION: STARFLEETOP 0x004034a5
std::filebuf::~filebuf()
{
    if (_Closef)
        close();
    delete _Str;
}

// The library's filebuf members, each written as the library header writes it, with the character
// functions of the runtime called by the names they are claimed under.
// FUNCTION: STARFLEETOP 0x0040350a
template<>
inline int std::filebuf::overflow(int _C)
{
    if (std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(), _C))
        return (std::char_traits<char>::not_eof(_C));
    else if (pptr() != 0 && pptr() < epptr())
    {
        *_Pninc() = std::char_traits<char>::to_char_type(_C);
        return (_C);
    }
    else if (_File == 0)
        return (std::char_traits<char>::eof());
    else if (_Pcvt == 0)
        return (fputc(std::char_traits<char>::to_char_type(_C), _File) != EOF
            ? _C : std::char_traits<char>::eof());
    else
    {
        const int _NC = 8;
        const char _X = std::char_traits<char>::to_char_type(_C);
        const char* _S;
        char* _D;
        _Str->erase();
        for (size_t _I = _NC; ; _I += _NC)
        {
            _Str->append(_NC, '\0');
            switch (_Pcvt->out(_State, &_X, &_X + 1, _S, _Str->begin(), _Str->end(), _D))
            {
            case std::codecvt_base::partial:
                if (_S == &_X)
                    return (std::char_traits<char>::eof());
            case std::codecvt_base::ok:	// can fall through
            {
                size_t _N = _D - _Str->begin();
                return (fwrite(_Str->begin(), _N, 1, _File) == _N ? _C : std::char_traits<char>::eof());
            }
            case std::codecvt_base::noconv:
                return (fputc(_X, _File) != EOF ? _C : std::char_traits<char>::eof());
            default:
                return (std::char_traits<char>::eof());
            }
        }
    }
}

// FUNCTION: STARFLEETOP 0x00403640
template<>
inline int std::filebuf::pbackfail(int _C)
{
    if (gptr() != 0 && eback() < gptr()
        && (std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(), _C)
            || std::char_traits<char>::eq_int_type(std::char_traits<char>::to_int_type(gptr()[-1]), _C)))
    {
        _Gndec();
        return (std::char_traits<char>::not_eof(_C));
    }
    else if (_File == 0 || std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(), _C))
        return (std::char_traits<char>::eof());
    else if (_Pcvt == 0)
        return (ungetc((unsigned char)std::char_traits<char>::to_char_type(_C), _File) != EOF
            ? _C : std::char_traits<char>::eof());
    else if (0 < _Str->size()
        && std::_Ungetc(*_Str->begin(), _File, _Str->size()))
    {
        _Str->erase();
        _State = _State0;
        return (_C);
    }
    else
        return (std::char_traits<char>::eof());
}

// FUNCTION: STARFLEETOP 0x004036ed
template<>
inline int std::filebuf::underflow()
{
    if (gptr() != 0 && gptr() < egptr())
        return (std::char_traits<char>::to_int_type(*gptr()));
    else
        return (pbackfail(uflow()));
}

// FUNCTION: STARFLEETOP 0x0040371a
template<>
inline int std::filebuf::uflow()
{
    if (gptr() != 0 && gptr() < egptr())
        return (std::char_traits<char>::to_int_type(*_Gninc()));
    else if (_File == 0)
        return (std::char_traits<char>::eof());
    else if (_Pcvt == 0)
    {
        char _C;
        return (_Fgetc(_C, _File) ? std::char_traits<char>::to_int_type(_C) : std::char_traits<char>::eof());
    }
    else
        for (_State0 = _State, _Str->erase(); ; )
        {
            char _X, *_D;
            const char* _S;
            int _C = fgetc(_File);
            if (_C == EOF)
                return (std::char_traits<char>::eof());	// partial char?
            _Str->append(1, (char)_C);
            _State = _State0;
            switch (_Pcvt->in(_State, _Str->begin(), _Str->end(), _S, &_X, &_X + 1, _D))
            {
            case std::codecvt_base::partial:
                break;
            case std::codecvt_base::noconv:
                if (_Str->size() < sizeof(char))
                    break;
                memcpy(&_X, _Str->begin(), sizeof(char));
            case std::codecvt_base::ok:	// can fall through
                return (std::char_traits<char>::to_int_type(_X));
            default:
                return (std::char_traits<char>::eof());
            }
        }
}

// FUNCTION: STARFLEETOP 0x0040382f
template<>
inline std::filebuf::pos_type std::filebuf::seekoff(std::filebuf::off_type _O,
    std::ios_base::seekdir _Way, std::ios_base::openmode)
{
    fpos_t _Fp;
    if (_File == 0 || fseek(_File, _O, _Way) != 0
        || fgetpos(_File, &_Fp) != 0)
        return (pos_type(_BADOFF));
    return (pos_type(_State, _Fp));
}

// FUNCTION: STARFLEETOP 0x0040388f
template<>
inline std::filebuf::pos_type std::filebuf::seekpos(std::filebuf::pos_type _P,
    std::ios_base::openmode)
{
    fpos_t _Fp = _P.get_fpos_t();
    std::filebuf::off_type _Off = (std::filebuf::off_type)_P - _FPOSOFF(_Fp);
    if (_File == 0 || fsetpos(_File, &_Fp) != 0
        || _Off != 0 && fseek(_File, _Off, SEEK_CUR) != 0
        || fgetpos(_File, &_Fp) != 0)
        return (pos_type(_BADOFF));
    if (_Str != 0)
    {
        _State = _P.state();
        _Str->erase();
    }
    return (pos_type(_State, _Fp));
}

// FUNCTION: STARFLEETOP 0x00403931
template<>
inline std::streambuf* std::filebuf::setbuf(char* _S, std::streamsize _N)
{
    return (_File == 0 || setvbuf(_File, _S, _IOFBF, _N * sizeof(char)) != 0 ? 0 : this);
}

// The library's string buffer destructor, written as the header writes it; it calls the
// buffer's _Tidy (0x004041b2).
// FUNCTION: STARFLEETOP 0x00403a28
// FUNCTION: STARFLEETOP 0x00403a44
template<>
inline std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> >::~basic_stringbuf()
{
    _Tidy();
}

// The library's `vbase destructors' of std::ostream and std::istream, compiler-emitted here.
// FUNCTION: STARFLEETOP 0x00403ac6 ??_D?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEXXZ

// FUNCTION: STARFLEETOP 0x00403adb ??_D?$basic_istream@DU?$char_traits@D@std@@@std@@QAEXXZ

// MATCH-ONLY: exists only to make this unit emit the ostream one; not a function of the original.
void fn_emit_00403ac6( std::streambuf *buffer )
{
    std::ostream out( buffer );
}

#include <string>

// FUNCTION: STARFLEETOP 0x00403af0
std::string& std::string::append(size_type _M, char _C)
{
    if (npos - _Len <= _M)
        _Xlen();
    size_type _N;
    if (0 < _M && _Grow(_N = _Len + _M))
    {
        std::char_traits<char>::assign(_Ptr + _Len, _M, _C);
        _Eos(_N);
    }
    return (*this);
}

// FUNCTION: STARFLEETOP 0x00403b49
std::string& std::string::assign(const std::string& _X, size_type _P, size_type _M)
{
    if (_X.size() < _P)
        _Xran();
    size_type _N = _X.size() - _P;
    if (_M < _N)
        _N = _M;
    if (this == &_X)
        erase((size_type)(_P + _N)), erase(0, _P);
    else if (0 < _N && _N == _X.size() && _Refcnt(_X.c_str()) < _FROZEN - 1
        && allocator == _X.allocator)
    {
        _Tidy(true);
        _Ptr = (char*)_X.c_str();
        _Len = _X.size();
        _Res = _X.capacity();
        ++_Refcnt(_Ptr);
    }
    else if (_Grow(_N, true))
    {
        std::char_traits<char>::copy(_Ptr, &_X.c_str()[_P], _N);
        _Eos(_N);
    }
    return (*this);
}

// HYPOTHESIS: a caller in the original (e.g. string::operator=) references this instantiation.
std::string& (std::string::*g_fn_00403b49)(const std::string&, std::string::size_type, std::string::size_type) = &std::string::assign;

// FUNCTION: STARFLEETOP 0x00403c1a
std::string& std::string::insert(size_type _P0, size_type _M, char _C)
{
    if (_Len < _P0)
        _Xran();
    if (npos - _Len <= _M)
        _Xlen();
    size_type _N;
    if (0 < _M && _Grow(_N = _Len + _M))
    {
        std::char_traits<char>::move(_Ptr + _P0 + _M, _Ptr + _P0, _Len - _P0);
        std::char_traits<char>::assign(_Ptr + _P0, _M, _C);
        _Eos(_N);
    }
    return (*this);
}

// HYPOTHESIS: a caller in the original uses this instantiation.
std::string& (std::string::*g_fn_00403c1a)(std::string::size_type, std::string::size_type, char) = &std::string::insert;

// FUNCTION: STARFLEETOP 0x00403c99
std::string& std::string::erase(size_type _P0, size_type _M)
{
    if (_Len < _P0)
        _Xran();
    if (_Len - _P0 < _M)
        _M = _Len - _P0;
    if (0 < _M)
    {
        _Freeze();
        std::char_traits<char>::move(_Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M);
        size_type _N;
        if (_Grow(_N = _Len - _M))
            _Eos(_N);
    }
    return (*this);
}

// HYPOTHESIS: a caller in the original uses this instantiation.
std::string& (std::string::*g_fn_00403c99)(std::string::size_type, std::string::size_type) = &std::string::erase;

#include "unsorted/fn_00403d05_String.h"











// FUNCTION: STARFLEETOP 0x00403d05
size_t fn_00403d05_String::fn_00403d05(const char* _S, size_t _P, size_t _N) const
{
    size_t _Nm;
    if (_N == 0 && _P <= _Len)
        return (_P);
    else if (_P < _Len && _N <= (_Nm = _Len - _P))
    {
        const char *_U, *_V;
        for (_Nm -= _N - 1, _V = _Ptr + _P;
            (_U = std::char_traits<char>::find(_V, _Nm, *_S)) != 0; _Nm -= _U - _V + 1, _V = _U + 1)
            if (std::char_traits<char>::compare(_U, _S, _N) == 0)
                return (_U - _Ptr);
    }
    return (std::string::npos);
}

// HYPOTHESIS: a caller in the original uses this instantiation.
std::string::size_type (std::string::*g_fn_00403d05)(const char*, std::string::size_type, std::string::size_type) const = &std::string::find;

// FUNCTION: STARFLEETOP 0x00403d87
void std::string::_Freeze()
{
    if (_Ptr != 0 && _Refcnt(_Ptr) != 0)
        _Grow(_Len);
    if (_Ptr != 0)
        _Refcnt(_Ptr) = 0;
}

// FUNCTION: STARFLEETOP 0x00403dae
bool std::string::_Grow(size_type _N, bool _Trim)
{
    if (max_size() < _N)
        _Xlen();
    if (_Trim)
        _Len = 0;
    else if (_N < _Len)
        _Len = _N;
    if (_Ptr == 0 || _Refcnt(_Ptr) == 0)
    {
        if (_N == 0)
        {
            if (_Trim)
            {
                _Tidy(true);
                return (false);
            }
            if (_Ptr == 0)
                return (false);
            _Len = 0;
            _Eos(0);
            return (false);
        }
        if (_Trim)
        {
            if (_Res <= 0x1f && _Res >= _N)
                return (true);
            _Tidy(true);
        }
        else if (_Res >= _N)
            return (true);
    }
    else if (_N == 0)
    {
        _Tidy(true);
        return (false);
    }
    return (_Copy(_N), true);
}

// The library's fpos<int> constructor: the exe names 0x00c81938 fpos<int>::_Stz.














// FUNCTION: STARFLEETOP 0x00403e38
std::fpos<int>::fpos(std::streamoff _O)
    : _Off(_O), _Fpos(_Fpz)
{
    _Lockit _Lk;
    _State = _Stz;
}

// FUNCTION: STARFLEETOP 0x00403e72
std::istream::istream(std::streambuf* _Strbuf, bool _Isstd)
    : _Chcount(0)
{
    init(_Strbuf, _Isstd);
}

#include "unsorted/fn_00403ff1_Streambuf.h"
// The specialization unsorted/fn_00404000.cpp defines (0x00404024).
template<> char* std::streambuf::_Gninc();






// FUNCTION: STARFLEETOP 0x00403ff1
template<> std::streambuf::int_type std::streambuf::sbumpc()
{
    return (gptr() != 0 && gptr() < egptr()
        ? std::char_traits<char>::to_int_type(*_Gninc())
        : uflow());
}
// MATCH-ONLY: never called; makes this unit emit the function above.
#pragma inline_depth( 0 )
void fn_00403ff1_use(std::streambuf& buffer) { buffer.sbumpc(); }
#pragma inline_depth()

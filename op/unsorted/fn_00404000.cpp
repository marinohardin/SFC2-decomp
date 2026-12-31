// HYPOTHESIS: a counter pair held through pointers at +0x1c and +0x2c; class and name unknown.
class fn_00404014_Counters
{
public:
    char pad_00[0x1c];
    int* m_pDown;
    char pad_20[0x0c];
    int* m_pUp;
    int fn_00404014();
};

// FUNCTION: STARFLEETOP 0x00404014
int fn_00404014_Counters::fn_00404014()
{
    *m_pUp += 1;
    *m_pDown -= 1;
    return *m_pDown;
}

#include "unsorted/fn_00404b5e_ctype.h"
#include <string>
#include <iostream>
// The library streambuf's _Pninc: takes one from the room left in the put area (+0x30) and steps
// the put pointer (+0x20).
template<> inline void std::string::_Copy(size_type _N);	// MATCH-ONLY: defined below (0x004042c3)

// The library's use_facet for codecvt<char, char, int> (0x00406355), defined in unsorted/fn_00406000.cpp.
namespace std { template<> const codecvt<char, char, int>& use_facet( const locale&, const codecvt<char, char, int>*, bool ); }


// The library streambuf's _Gninc: takes one from the count of the get area (+0x2c) and steps the
// get pointer (+0x1c).
template<> char* std::streambuf::_Gninc();
// FUNCTION: STARFLEETOP 0x00404024
template<> char* std::streambuf::_Gninc()
{
    --*_IGcnt;
    return ((*_IGnext)++);
}

template<> char* std::streambuf::_Pninc();
// FUNCTION: STARFLEETOP 0x00404034
template<> char* std::streambuf::_Pninc()
{
    --*_IPcnt;
    return ((*_IPnext)++);
}



template<> std::streambuf::int_type std::streambuf::sputc(char _C);	// MATCH-ONLY: defined below (0x00404ece)
#include "unsorted/fn_00404044_Vector.h"
// The class is in the header; empty lines keep the line numbers.







// MATCH-ONLY: the library's copy and _Destroy, inlined by the original.
inline std::string* fn_00404044_Copy(std::string* _F, std::string* _L, std::string* _X)
{
    for (; _F != _L; ++_X, ++_F)
        _X->assign(*_F, 0, std::string::npos);
    return _X;
}

inline void fn_00404044_Destroy(std::string* _F, std::string* _L)
{
    for (; _F != _L; ++_F)
        _F->~basic_string();
}

// FUNCTION: STARFLEETOP 0x00404044
std::string* fn_00404044_Vector::fn_00404044(std::string* _F, std::string* _L)
{
    std::string* _S = fn_00404044_Copy(_L, _Last, _F);
    fn_00404044_Destroy(_S, _Last);
    _Last = _S;
    return _F;
}

// HYPOTHESIS: the library's std::iostream constructor taking a streambuf, written out as a
// stand-in class with the same bases.
class fn_004040a4_Iostream : public std::istream, public std::ostream
{
public:
    fn_004040a4_Iostream(std::streambuf* _S);
};

// FUNCTION: STARFLEETOP 0x004040a4
fn_004040a4_Iostream::fn_004040a4_Iostream(std::streambuf* _S)
    : std::basic_istream<char, std::char_traits<char> >(_S), std::basic_ostream<char, std::char_traits<char> >(_S, false, false)
{
}

#include <sstream>
#include <fstream>
#include "unsorted/fn_00404184_Locale.h"
#include "unsorted/fn_00404b1c_Streambuf.h"
#include "unsorted/fn_0040499a_Obj.h"

// HYPOTHESIS: the buffer setup of a string-stream buffer; the pointers at +0x0c to +0x30 are the
// streambuf's get and put area pointers, held by address.
class fn_004048dd_Buf
{
public:
    void fn_004048dd(char* _G, int _N, int _Mode);
    char pad0[0x0c];
    char** m0c;
    char** m10;
    char pad14[0x08];
    char** m1c;
    char** m20;
    char pad24[0x08];
    char** m2c;
    char** m30;
    char pad34[0x04];
    char* m38;
    char* m3c;
    int m40;
    int m44;
};

// fn_00404184_build, which both library constructors here use, is in this header.
#include "unsorted/fn_004041d0_filebuf.h"

// MATCH-ONLY: the library's streambuf constructor, with its two calls under their claimed names.
template<> inline std::basic_streambuf<char, std::char_traits<char> >::basic_streambuf() : _Loc(fn_00404184_build(&_Loc))
{
    ((fn_00404b1c_Streambuf*)this)->fn_00404b1c();
}

// The library's stringbuf constructor.
// FUNCTION: STARFLEETOP 0x0040411e
template<> std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> >::basic_stringbuf(std::ios_base::openmode _W)
{
    ((fn_004048dd_Buf*)this)->fn_004048dd(0, 0, _Mode(_W));
}
// MATCH-ONLY: never called; makes VC6 emit the specialization above.
#pragma inline_depth(0)
void fn_emit_0040411e(void* p)
{
    new (p) std::stringbuf(std::ios_base::in);
}
#pragma inline_depth()











// HYPOTHESIS: the reference-count increment at 0x00402b90, seen here as a no-throw call.
#define fn_00402b90_NOTHROW
#include "unsorted/fn_00402b90_Obj.h"



// FUNCTION: STARFLEETOP 0x00404184
template<class T>
fn_00404184_LocaleT<T>::fn_00404184_LocaleT() throw()
{
    m0 = std::locale::_Init();
    std::_Lockit lock;
    ((fn_00402b90_Obj*)std::locale::_Locimp::_Global)->fn_00402b90();
}
template class fn_00404184_LocaleT<char>;



// HYPOTHESIS: a locked-state owner; m0c points to a pointer to the lock object released by the
// call at 0x0072eec0, m3c is cleared and bit 0 of m44 marks "held". The real class is unknown.
class fn_004041b2_Obj
{
public:
    void fn_004041b2();
    char pad0[0xc];
    void** m0c;
    char pad10[0x2c];
    unsigned long m3c;
    unsigned long m40;
    unsigned long m44;
};

// FUNCTION: STARFLEETOP 0x004041b2
void fn_004041b2_Obj::fn_004041b2()
{
    if (m44 & 1)
        operator delete(*m0c);
    m3c = 0;
    m44 &= 0xfffffffe;
}

// The library's filebuf constructor is in unsorted/fn_004041d0_filebuf.h.
// MATCH-ONLY: never called; makes VC6 emit that constructor.
#pragma inline_depth(0)
void fn_emit_004041d0(void* p)
{
    new (p) std::filebuf((FILE*)0);
}
#pragma inline_depth()

// The class is declared in a header, which unsorted/fn_00404230_open.h also includes.
#include "unsorted/fn_00404230_Obj.h"
#include <fstream>










fn_00404230_Item* fn_0074c69d(unsigned long a, unsigned long b);
// The library's basic_filebuf<char>::open; the units that call it include unsorted/fn_00404230_open.h.
// FUNCTION: STARFLEETOP 0x00404230
template<> std::filebuf* std::filebuf::open(const char* _S, std::ios_base::openmode _M)
{
    fn_00404230_Obj* self = (fn_00404230_Obj*)this;
    if (self->m50 == 0) {
        fn_00404230_Item* p = fn_0074c69d((unsigned long)_S, _M);
        if (p != 0) {
            self->fn_0040499a(p, 1);
            self->fn_00404a0c();
            return this;
        }
    }
    return 0;
}
// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
#pragma inline_depth(0)
std::filebuf* fn_00404230_use(std::filebuf* buf)
{
    return buf->open("", std::ios_base::in);
}
#pragma inline_depth()
// FUNCTION: STARFLEETOP 0x00404267
fn_00404230_Obj* fn_00404230_Obj::fn_00404267()
{
    if (m50 != 0) {
        if (fclose((FILE*)m50) == 0) {
            this->fn_0040499a(0, 2);
            return this;
        }
    }
    return 0;
}

#include <string>

// FUNCTION: STARFLEETOP 0x0040428e
std::string& std::string::assign(const char* _S, size_type _N)
{
    if (_Grow(_N, true))
    {
        std::char_traits<char>::copy(_Ptr, _S, _N);
        _Eos(_N);
    }
    return (*this);
}

// MATCH-ONLY: never called; it makes VC6 emit 0x0040428e, which nothing else in this unit
// calls out of line. HYPOTHESIS: a caller in the original used it so.
std::string& (std::string::*g_fn_0040428e)(const char*, std::string::size_type) = &std::string::assign;

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized with throw() as in
// unsorted/fn_00461000.cpp: _Copy keeps no unwind state after its try block.
template<> inline void std::string::_Tidy( bool _Built ) throw()
{
	if (!_Built || _Ptr == 0)
		;
	else if (_Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN)
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// The library's basic_string<char>::_Copy. MATCH-ONLY: written as a specialization with the header's
// body, since the copy the header instantiates carries no line of this unit.
// FUNCTION: STARFLEETOP 0x004042c3
template<> inline void std::string::_Copy(size_type _N)
{
    size_type _Ns = _N | _MIN_SIZE;
    if (max_size() < _Ns)
        _Ns = _N;
    char* _S;
    _TRY_BEGIN
        _S = allocator.allocate(_Ns + 2, (void *)0);
    _CATCH_ALL
        _Ns = _N;
        _S = allocator.allocate(_Ns + 2, (void *)0);
    _CATCH_END
    if (0 < _Len)
        std::char_traits<char>::copy(_S + 1, _Ptr, _Len);
    size_type _Olen = _Len;
    _Tidy(true);
    _Ptr = _S + 1;
    _Refcnt(_Ptr) = 0;
    _Res = _Ns;
    _Eos(_Olen);
}

// HYPOTHESIS: the out-of-line copy of the library's std::ostream constructor, which the
// header defines in the class. MATCH-ONLY: written as a specialization with the header's
// body, since the copy the header instantiates carries no line of this unit.
// FUNCTION: STARFLEETOP 0x00404374
template<> std::basic_ostream<char, std::char_traits<char> >::basic_ostream(std::streambuf* _S, bool _Isstd, bool _Doinit)
{
    if (_Doinit)
        init(_S, _Isstd);
}

// HYPOTHESIS: the out-of-line copy of the library's std::ios::init, written on a stand-in
// class derived from ios_base (for its protected members) with basic_ios's own fields after it.
#include "unsorted/fn_004043de_Ios.h"













// FUNCTION: STARFLEETOP 0x004043de
void fn_004043de_Ios::fn_004043de(std::streambuf* _S, bool _Isstd)
{
    _Sb = _S;
    _Tiestr = 0;
    _Fillch = ' ';
    _Init();
    if (_Sb == 0)
        setstate(badbit);
    if (_Isstd)
        _Addstd();
}

// HYPOTHESIS: std::vector<element>::insert(pos, n, x), the out-of-line copy of the library's
// member, written as a specialization with the header's body. The element is 0xb8 bytes with a
// virtual destructor, a copy constructor (0x004064a8) and an assignment (0x00401b2d); the
// analysis calls it tBmpSurf, but there is no evidence for the name yet.
#include <vector>

class fn_0040441e_Elem
{
public:
    virtual ~fn_0040441e_Elem();
    fn_0040441e_Elem(const fn_0040441e_Elem&);
    fn_0040441e_Elem& operator=(const fn_0040441e_Elem&);
    char pad_04[0xb4];
};

// HYPOTHESIS: the vector's insert written on a stand-in class derived from the vector, for its
// protected members and helpers.
class fn_0040441e_Vector : public std::vector<fn_0040441e_Elem>
{
public:
    void fn_0040441e(iterator _P, size_type _M, const fn_0040441e_Elem& _X);
};

// FUNCTION: STARFLEETOP 0x0040441e
void fn_0040441e_Vector::fn_0040441e(iterator _P, size_type _M, const fn_0040441e_Elem& _X)
{
    if (_End - _Last < _M)
    {
        size_type _N = size() + (_M < size() ? size() : _M);
        iterator _S = allocator.allocate(_N, (void *)0);
        iterator _Q = _Ucopy(_First, _P, _S);
        _Ufill(_Q, _M, _X);
        _Ucopy(_P, _Last, _Q + _M);
        _Destroy(_First, _Last);
        allocator.deallocate(_First, _End - _First);
        _End = _S + _N;
        _Last = _S + size() + _M;
        _First = _S;
    }
    else if (_Last - _P < _M)
    {
        _Ucopy(_P, _Last, _P + _M);
        _Ufill(_Last, _M - (_Last - _P), _X);
        std::fill(_P, _Last, _X);
        _Last += _M;
    }
    else if (0 < _M)
    {
        _Ucopy(_Last - _M, _Last, _Last);
        std::copy_backward(_P, _Last - _M, _Last);
        std::fill(_P, _P + _M, _X);
        _Last += _M;
    }
}

void* fn_007365b0(void* dst, const void* src, unsigned int n);

// FUNCTION: STARFLEETOP 0x004048dd
void fn_004048dd_Buf::fn_004048dd(char* _G, int _N, int _Mode)
{
    m38 = 0;
    m3c = 0;
    m40 = 0x20;
    m44 = _Mode;
    if (_N == 0 || (_Mode & 6) == 6)
    {
        *m0c = 0;
        *m1c = 0;
        *m2c = 0;
        *m10 = 0;
        *m20 = 0;
        *m30 = 0;
    }
    else
    {
        int n = _N;
        if (n < 0)
            n = 0;
        char* p = (char*)operator new(n);
        fn_007365b0(p, _G, _N);
        m3c = p + _N;
        if ((m44 & 4) == 0)
        {
            *m0c = p;
            *m1c = p;
            *m2c = (char*)_N;
        }
        if ((m44 & 2) == 0)
        {
            *m10 = p;
            *m20 = p;
            *m30 = (char*)_N;
            if (*m1c == 0)
            {
                *m0c = p;
                *m1c = p;
                *m2c = 0;
            }
        }
        m44 |= 1;
    }
}

// HYPOTHESIS: a stream buffer's area-pointer setup; +0x4c holds a locale object (constructed by
// 0x00404184, released by 0x00402b22), +0x50 the area base, 0x00404b1c resets the buffer state.
#include "unsorted/fn_0040499a_Obj.h"
























extern int g_00c81934;

// FUNCTION: STARFLEETOP 0x0040499a
void fn_0040499a_Obj::fn_0040499a(char** _P, int _M)
{
    m48 = _M == 1;
    if (_M == 0)
    {
        m4c.~locale();
        if (&m4c != 0)
            new (&m4c) std::locale;
        m44 = 0;
    }
    fn_00404b1c();
    if (_P != 0)
    {
        m1c = _P;
        m0c = _P + 2;
        m10 = _P + 2;
        m20 = _P;
        m2c = _P + 1;
        m30 = _P + 1;
    }
    m50 = _P;
    m40 = g_00c81934;
    int t = g_00c81934;
    m38 = 0;
    m3c = t;
}

// HYPOTHESIS: the stream buffer's codecvt setup (basic_filebuf::_Initcvt in shape); the same
// object as fn_00404230_Obj. It is a template member: compiled outside a template, VC6 adds an
// unwind state for the new-expression and tests the bool with cmp, which the original lacks.
template<class _E> class fn_00404230_ObjT
{
public:
    void fn_00404a0c();
    std::locale getloc() const;
    char pad0[0x38];
    std::codecvt<_E, char, int>* m38;
    char pad3c[0x08];
    std::basic_string<_E>* m44;
    char pad48[0x04];
    std::locale m4c;
    unsigned long m50;
};
// FUNCTION: STARFLEETOP 0x00404a0c
template<class _E> void fn_00404230_ObjT<_E>::fn_00404a0c()
{
    m38 = (std::codecvt<_E, char, int>*)&std::use_facet(getloc(), (std::codecvt<_E, char, int>*)0, true);
    m4c = std::_ADDFAC(m4c, m38);
    if (m38->always_noconv())
        m38 = 0;
    if (m44 == 0)
        m44 = new std::basic_string<_E>;
}
template class fn_00404230_ObjT<char>;

// HYPOTHESIS: std::locale's copy constructor: share the implementation and bump its count.
class fn_00404aba_Locale
{
public:
    fn_00404aba_Locale(const fn_00404aba_Locale& other);
    fn_00402b90_Obj* m0;
};

// FUNCTION: STARFLEETOP 0x00404aba
fn_00404aba_Locale::fn_00404aba_Locale(const fn_00404aba_Locale& other)
{
    m0 = other.m0;
    m0->fn_00402b90();
}

// HYPOTHESIS: std::locale::operator=: release the old implementation, share the new one.
class fn_00404ad0_Base
{
public:
    virtual ~fn_00404ad0_Base();
};

class fn_00404ad0_Impl
{
public:
    fn_00404ad0_Base* fn_00402b3a();
    void fn_00402b90() throw();
};

class fn_00404ad0_Locale
{
public:
    fn_00404ad0_Locale& fn_00404ad0(const fn_00404ad0_Locale& other);
    fn_00404ad0_Impl* m0;
};

// FUNCTION: STARFLEETOP 0x00404ad0
fn_00404ad0_Locale& fn_00404ad0_Locale::fn_00404ad0(const fn_00404ad0_Locale& other)
{
    if (m0 != other.m0)
    {
        fn_00404ad0_Base* p = m0->fn_00402b3a();
        delete p;
        m0 = other.m0;
        m0->fn_00402b90();
    }
    return *this;
}

// HYPOTHESIS: std::ios_base::getloc: return a copy of the stream's locale (at +0x34).
class fn_00404aff_Locale
{
public:
    fn_00404aff_Locale(const fn_00404aff_Locale& other) throw()
    {
        m0 = other.m0;
        m0->fn_00402b90();
    }
    ~fn_00404aff_Locale();
    fn_00404ad0_Impl* m0;
};

class fn_00404aff_Ios
{
public:
    fn_00404aff_Locale fn_00404aff() const;
    char m0[0x34];
    fn_00404aff_Locale m34;
};

// FUNCTION: STARFLEETOP 0x00404aff
fn_00404aff_Locale fn_00404aff_Ios::fn_00404aff() const
{
    return m34;
}

// HYPOTHESIS: std::streambuf initialiser: each area pointer pair points at its own slots, then is cleared.
#include "unsorted/fn_00404b1c_Streambuf.h"




















// HYPOTHESIS: the library's setp and setg, inlined into the initialiser.
inline void fn_00404b1c_Streambuf::fn_setp(char* f, char* l)
{
    *m10 = f, *m20 = f;
    *m30 = l - f;
}

inline void fn_00404b1c_Streambuf::fn_setg(char* b, char* n, char* l)
{
    *mc = b, *m1c = n;
    *m2c = l - n;
}

// FUNCTION: STARFLEETOP 0x00404b1c
void fn_00404b1c_Streambuf::fn_00404b1c()
{
    mc = &m4, m10 = &m8;
    m1c = &m14, m20 = &m18;
    m2c = &m24, m30 = &m28;
    fn_setp(0, 0), fn_setg(0, 0, 0);
}

// HYPOTHESIS: the out-of-line copy of the library's ctype<char> constructor, written as a stand-in
// class because the header defines it in the class; +0x10 is the table, +0x14 the delete flag, and
// 0x00404d6e is the private _Init taking a _Locinfo.
extern const short *g_00c80334;

class fn_00404cb2_Ctype : public std::locale::facet
{
public:
    fn_00404cb2_Ctype(const short *_Tab, bool _Df, size_t _Refs);
    void fn_00404d6e(const std::_Locinfo&);
    void fn_00404dd0(unsigned char);
    char *fn_00404de4(char *, const char *);
    char fn_00404e0f(unsigned char);
    char *fn_00404e23(char *, const char *);
    void *fn_00404e4e(unsigned char flags);
    size_t m08;
    size_t m0c;
    const short *m10;
    size_t m14;
};

// HYPOTHESIS: the library's use_facet for ctype<char>, the out-of-line instantiation of the
// header template; written here as a plain function with the header's body.
// MATCH-ONLY: the constructor (0x00404cb2) is called by its claimed name, so that this unit emits no
// copy of the library's, whose _Init 0x0074c811 would then be bound to.
// FUNCTION: STARFLEETOP 0x00404b5e
const std::ctype<char>& __cdecl fn_00404b5e(const std::locale& _L,
    const std::ctype<char> *, bool _Cfacet)
{
    static const std::locale::facet *_Psave = 0;
    std::_Lockit _Lk;
    size_t _Id = std::ctype<char>::id;
    const std::locale::facet *_Pf = _L._Getfacet(_Id, true);
    if (_Pf != 0)
        ;
    else if (!_Cfacet || !_L._Iscloc())
        throw std::bad_cast("missing locale facet");
    else if (_Psave == 0)
        _Pf = _Psave = std::_Tidyfac<std::ctype<char> >::_Save((std::ctype<char>*)new fn_00404cb2_Ctype(0, false, 0));
    else
        _Pf = _Psave;
    return (*(const std::ctype<char> *)_Pf);
}

// HYPOTHESIS: the library's bad_cast::_Doraise and its deleting destructor, which the header
// defines in the class, written on a stand-in class.
class fn_00404c31_Cast : public std::bad_cast
{
public:
    void fn_00404c31() const;
    void *fn_00404c4e(unsigned char flags);
};

// FUNCTION: STARFLEETOP 0x00404c31
void fn_00404c31_Cast::fn_00404c31() const
{
    throw *(const std::bad_cast *)this;
}

// MATCH-ONLY: the original calls the destructor out of line.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x00404c4e
void *fn_00404c31_Cast::fn_00404c4e(unsigned char flags)
{
    typedef std::bad_cast _Bc;
    ((_Bc *)this)->_Bc::~_Bc();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
#pragma inline_depth()

// The library's bad_cast copy constructor, which the compiler generates.
// FUNCTION: STARFLEETOP 0x00404c6a ??0bad_cast@std@@QAE@ABV01@@Z

// The atexit handler that frees the shared "C" table; defined below (0x00404dc3).
extern void __cdecl fn_00404dc3();

// FUNCTION: STARFLEETOP 0x00404d6e
void fn_00404cb2_Ctype::fn_00404d6e(const std::_Locinfo& _Lobj)
{
    std::_Lockit _Lk;
    *(_Ctypevec *)&m08 = _Lobj._Getctype();
    if (g_00c80334 == 0)
    {
        g_00c80334 = m10;
        atexit(fn_00404dc3);
        m14 = 0;
    }
}

// FUNCTION: STARFLEETOP 0x00404cb2
fn_00404cb2_Ctype::fn_00404cb2_Ctype(const short *_Tab, bool _Df, size_t _Refs)
    : std::locale::facet(_Refs)
{
    std::_Lockit _Lk;
    fn_00404d6e(std::_Locinfo("C"));
    if (m14)
    {
        operator delete((void *)m10);
        m14 = 0;
    }
    if (_Tab == 0)
        m10 = g_00c80334;
    else
        m10 = _Tab, m14 = _Df;
}

// The library facet's deleting destructor, which the compiler generates.
// FUNCTION: STARFLEETOP 0x00404d51 ??_Gfacet@locale@std@@UAEPAXI@Z

// HYPOTHESIS: callee 0x0074cdc8 is a library helper taking a flag and the facet's _Ctypevec at +8.
extern char __cdecl fn_0074cdc8(int, void *);

// FUNCTION: STARFLEETOP 0x00404dc3
void __cdecl fn_00404dc3()
{
    operator delete((void *)g_00c80334);
}

// FUNCTION: STARFLEETOP 0x00404dd0
void fn_00404cb2_Ctype::fn_00404dd0(unsigned char flag)
{
    fn_0074cdc8(flag, &m08);
}

// FUNCTION: STARFLEETOP 0x00404de4
char *fn_00404cb2_Ctype::fn_00404de4(char *first, const char *last)
{
    for (; first != last; ++first)
        *first = fn_0074cdc8(*first, &m08);
    return first;
}

// HYPOTHESIS: callee 0x0074cfd7 is the sibling library helper of 0x0074cdc8, same arguments.
extern char __cdecl fn_0074cfd7(int, void *);

// FUNCTION: STARFLEETOP 0x00404e0f
char fn_00404cb2_Ctype::fn_00404e0f(unsigned char c)
{
    return fn_0074cfd7(c, &m08);
}

// FUNCTION: STARFLEETOP 0x00404e23
char *fn_00404cb2_Ctype::fn_00404e23(char *first, const char *last)
{
    for (; first != last; ++first)
        *first = fn_0074cfd7(*first, &m08);
    return first;
}

// HYPOTHESIS: the deleting destructor of the library's ctype<char>, written on the stand-in class.
// MATCH-ONLY: the original calls the destructor out of line.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x00404e4e
void *fn_00404cb2_Ctype::fn_00404e4e(unsigned char flags)
{
    typedef std::ctype<char> _Ct;
    ((_Ct *)this)->_Ct::~_Ct();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
#pragma inline_depth()

// HYPOTHESIS: the library's string insertion: writes each character of the string through the
// streambuf's sputc (0x00404ece), stopping when it reports failure.
// FUNCTION: STARFLEETOP 0x00404e8a
std::ostream& __cdecl fn_00404e8a(std::ostream& os, const std::string& str)
{
    for (size_t i = 0; i < str.size(); ++i)
    {
        if (os.rdbuf()->sputc(str[i]) == EOF)
            break;
    }
    return os;
}

#include "unsorted/fn_00402b73_Src.h"

#include "unsorted/fn_00402bb6_Streambuf.h"
#include "unsorted/fn_00403ff1_Streambuf.h"











// FUNCTION: STARFLEETOP 0x00404ece
template<> std::streambuf::int_type std::streambuf::sputc(char _C)
{
    return (pptr() != 0 && pptr() < epptr()
        ? std::char_traits<char>::to_int_type(*_Pninc() = _C)
        : overflow(std::char_traits<char>::to_int_type(_C)));

}


// The library's operator>>(istream&, string&), written as a plain function. MATCH-ONLY: getloc, sgetc
// and snextc are called by the names 0x00402b73, 0x00402cc1 and 0x00402cdf are claimed under.
// FUNCTION: STARFLEETOP 0x00404f00
std::istream& __cdecl fn_00404f00(std::istream& _I, std::string& _X)
{
    using namespace std;
    typedef std::ctype<char> _Ctype;
    std::ios_base::iostate _St = std::ios_base::goodbit;
    bool _Chg = false;
    _X.erase(0, (std::string::size_type)-1);
    const std::istream::sentry _Ok(_I);
    if (_Ok)
    {
        const _Ctype& _Fac = fn_00404b5e(((const fn_00402b73_Src*)((const char*)&_I + (*(const int**)&_I)[1]))->fn_00402b73(), 0, true);
        _TRY_IO_BEGIN
        std::string::size_type _N = 0 < _I.width() && _I.width() < _X.max_size()
            ? _I.width() : _X.max_size();
        int _C = ((fn_00402bb6_Streambuf*)_I.rdbuf())->fn_00402cc1();
        for (; 0 < --_N; _C = ((fn_00402bb6_Streambuf*)_I.rdbuf())->fn_00402cdf())
            if (_C == EOF)
            {
                _St |= std::ios_base::eofbit;
                break;
            }
            else if (_Fac.is(_Ctype::space, (char)_C))
                break;
            else
            {
                _X.append(1, (char)_C);
                _Chg = true;
            }
        _CATCH_IO_(_I)
    }
    _I.width(0);
    if (!_Chg)
        _St |= std::ios_base::failbit;
    _I.setstate(_St);
    return _I;
}

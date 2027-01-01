#include <ios>
#include <string>
#include <string.h>
#include <streambuf>
// Declared ahead of the first use of streambuf's vtable; defined below in address order.
template<> inline std::basic_streambuf<char, std::char_traits<char> >::~basic_streambuf();
template<> inline std::basic_ios<char, std::char_traits<char> >::~basic_ios();
template<> inline int std::basic_streambuf<char, std::char_traits<char> >::underflow();
template<> inline std::basic_streambuf<char, std::char_traits<char> >::pos_type std::basic_streambuf<char, std::char_traits<char> >::seekoff(std::basic_streambuf<char, std::char_traits<char> >::off_type,
    std::ios_base::seekdir, std::ios_base::openmode);
template<> inline std::basic_streambuf<char, std::char_traits<char> >::pos_type std::basic_streambuf<char, std::char_traits<char> >::seekpos(std::basic_streambuf<char, std::char_traits<char> >::pos_type,
    std::ios_base::openmode);
template<> inline std::streambuf* std::basic_streambuf<char, std::char_traits<char> >::setbuf(char*, std::streamsize);
template<> inline int std::basic_streambuf<char, std::char_traits<char> >::sync();
#include "unsorted/fn_00404230_open.h"

// The library's `vbase destructor' of std::ifstream (it matches the SDK libraries' copy).
// FUNCTION: STARFLEETOP 0x004021b8 ??_D?$basic_ifstream@DU?$char_traits@D@std@@@std@@QAEXXZ

// MATCH-ONLY: exists only to make this unit emit the function claimed above; not a function of
// the original.
void fn_emit_004021b8( const char *name )
{
    std::ifstream in( name );
}
#include "unsorted/tFighterSpecMgr.h"












#include "unsorted/fn_004021cc_Object.h"








// FUNCTION: STARFLEETOP 0x004021cc
void fn_004021cc_Object::fn_004021cc()
{
    m08 = 0;
}

#include "unsorted/fn_004021d1_Holder.h"

















































// FUNCTION: STARFLEETOP 0x004021d1
void fn_004021d1_Holder::fn_004021d1(const fn_004021d1_Record* rec)
{
    if (m0c == 0)
    {
        m0c = new fn_004021d1_Checksum;
        m0c->m04 = -1;
    }
    m0c->Update(&rec->m04, 4);
    m0c->Update(&rec->m18, 4);
    m0c->Update(&rec->m1c, 4);
    m0c->Update(&rec->m20, 4);
    m0c->Update(&rec->m24, 4);
    m0c->Update(&rec->m28, 4);
    m0c->Update(&rec->m2c, 4);
    m0c->Update(&rec->m30, 4);
    m0c->Update(&rec->m34, 4);
    m0c->Update(&rec->m38, 4);
    m0c->Update(&rec->m3c, 4);
    m0c->Update(&rec->m40, 4);
    m0c->Update(&rec->m44, 4);
    for (int i = 0; i < 5; i++)
    {
        int a = rec->items[i].a;
        int b = rec->items[i].b;
        int c = rec->items[i].c;
        char d = rec->items[i].d;
        m0c->Update(&a, 4);
        m0c->Update(&b, 4);
        m0c->Update(&c, 4);
        m0c->Update(&d, 1);
    }
    m08 = ~m0c->m04;
}

#include "unsorted/fn_0040233b_Object.h"









// FUNCTION: STARFLEETOP 0x0040233b
bool fn_0040233b_Object::fn_0040233b(std::string text, int arg)
{
    bool result;
    char count;
    std::string parsed = fn_0040257f(text, &count);
    if (count > 0)
        result = fn_004026ec(parsed, arg, count);
    return result;
}

#include "unsorted/fn_004023bb_Object.h"






































extern char g_0083a3dc[];
char fn_0040503b(fn_00402407_B* self, char* key);
















// FUNCTION: STARFLEETOP 0x004023bb
fn_004023bb_Sub* fn_004023bb_Object::fn_004023bb(int a, int b)
{
    if (a == m24 && m20 == b)
        return &m28;
    fn_004023bb_Sub* sub = &m28;
    sub->fn_00404044(sub->m04, sub->m08);
    fn_00402407(a, b);
    fn_00402452(a, b);
    return sub;
}

// FUNCTION: STARFLEETOP 0x00402407
void fn_004023bb_Object::fn_00402407(int a, int b)
{
    for (fn_00402407_Item* it = m14; it != m18; it++)
    {
        if (b >= it->m38 && a == it->m04)
        {
            if (!fn_0040503b(&it->m48, g_0083a3dc))
                m28.fn_00402d77(&it->m08);
        }
    }
}

// HYPOTHESIS: the global at 0x008949a0 is a list of 0x5e8-byte records; 0x005e8f21 counts
// them and 0x0040a699 fetches one by index (or 0).
struct fn_00402452_Record
{
    char m00[0xc];
    int m0c;
    char m10[4];
    char m14[0x20];
    int m34;
    char m38[0x5a8];
    int m5e0;
};

#include "unsorted/fn_0040a621_List.h"
#include "unsorted/fn_00402d77_Obj.h"
#include "unsorted/tHexPoint.h"

extern fn_0040a621_List g_008949a0;

// HYPOTHESIS: 0x005e8f21 is tHexPoint's accessor in the symbol table; the list shares the getter
// (its count).
// FUNCTION: STARFLEETOP 0x00402452
void fn_004023bb_Object::fn_00402452(int a, int b)
{
    for (int i = 0; i < ((tHexPoint*)&g_008949a0)->fn_005e8f21(); i++)
    {
        fn_00402452_Record* rec = g_008949a0.dc_GetSpecsAt(i);
        if (rec == 0)
            break;
        if (rec->m34 == 1)
        {
            int first = rec->m5e0;
            if (b >= first)
            {
                int id = rec->m0c;
                if (a == id)
                    ((fn_00402d77_Obj*)&m28)->fn_00402d77(std::string(rec->m14));
            }
        }
    }
}

// A member that never uses `this' (its caller 0x00401ff6 loads ecx for the call); a second
// tab directly after a tab gets a '0' inserted before it.
// FUNCTION: STARFLEETOP 0x00402501
void tFighterSpecMgr::fn_00402501(std::string& s)
{
    s.reserve(s.capacity() * 2);
    std::string::iterator it = s.begin();
    bool prevTab = false;
    for (; it != s.end(); it++)
    {
        if (*it == '\t')
        {
            if (prevTab)
            {
                s.insert(it, '0');
                it++;
                if (it == s.end())
                    return;
            }
            else
                prevTab = true;
        }
        else
            prevTab = false;
    }
}

// FUNCTION: STARFLEETOP 0x0040257f
// HYPOTHESIS: splits "text:N" into the text before the colon and sets *found from the
// digit after it; without a colon, the whole string is the result and *found is true.
std::string __stdcall fn_0040257f(std::string src, char* found)
{
    std::string result("");
    std::string second;
    *found = false;
    int pos = src.find(':');
    if (pos != std::string::npos && pos > 0)
    {
        result.assign(src.substr(0, pos));
        second.assign(src.substr(pos + 1, 1));
        *found = atoi(second.c_str());
    }
    else if (src.size() > 0)
    {
        result.assign(src);
        *found = true;
    }
    return result;
}

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
extern char g_0083a3e0[];
char fn_0040503b(const std::string& self, char* key);

// HYPOTHESIS: the names and layouts below are guesses from the access pattern.
struct fn_004026ec_Name : public std::string
{
    int fn_0040651e(void* p);
};

struct fn_004027c8_Rec
{
    int a;
    int b;
    int c;
    char d;
};

struct fn_004026ec_Entry
{
    int pad[2];
    char data[0xb0];
};

#include "unsorted/fn_004026ec_Dest.h"











class fn_004026ec_Owner
{
public:
    int pad[5];
    fn_004026ec_Entry* m14;
    fn_004026ec_Entry* m18;
    void fn_00402763(fn_004026ec_Dest* d, int a);
    void fn_004027c8(fn_004026ec_Entry* e, fn_004026ec_Dest* d, int a);
    char fn_004026ec(fn_004026ec_Name* name, fn_004026ec_Dest* d, int a);
};

// FUNCTION: STARFLEETOP 0x004026ec
char fn_004026ec_Owner::fn_004026ec(fn_004026ec_Name* name, fn_004026ec_Dest* d, int a)
{
    fn_00402763(d, a);
    for (fn_004026ec_Entry* e = m14; e != m18; e++)
    {
        if (name->fn_0040651e(e->data) == 0)
        {
            strcpy(d->m14, name->c_str());
            fn_004027c8(e, d, a);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x00402763
void fn_004026ec_Owner::fn_00402763(fn_004026ec_Dest* d, int a)
{
    int* p = (int*)d;
    p[0x398 / 4] = 0;
    p[0x39c / 4] = 0;
    p[900 / 4] = 0x3e800000;
    p[0x620 / 4] = 0x1e;
    p[0x5d8 / 4] = 100;
    p[0x628 / 4] = 1;
    p[0x614 / 4] = 6;
    p[0x610 / 4] = 6;
    p[0x380 / 4] = 0;
    p[0x388 / 4] = 0;
    p[0x38c / 4] = 0;
    p[0x10 / 4] = 0x16;
}

// FUNCTION: STARFLEETOP 0x004027c8
void fn_004026ec_Owner::fn_004027c8(fn_004026ec_Entry* e, fn_004026ec_Dest* d, int a)
{
    int n = (char)a;
    int i;
    int* pe = (int*)e;
    int* p = (int*)d;
    p[0x628 / 4] = n;
    p[0x570 / 4] = pe[0x20 / 4] * n;
    p[0x5dc / 4] = pe[0x30 / 4] * n;
    int m = pe[0x44 / 4] * n;
    int* q = &p[0x618 / 4];
    *q = m;
    p[0xc / 4] = pe[4 / 4];
    *q = 6;
    p[0x5e0 / 4] = pe[0x38 / 4];
    p[0x5e4 / 4] = 999;
    strcpy((char*)&p[0x38 / 4], ((std::string*)&pe[0x58 / 4])->c_str());
    strcpy((char*)&p[0x238 / 4], ((std::string*)&pe[0x8 / 4])->c_str());
    strcpy((char*)&p[0x138 / 4], ((std::string*)&pe[0x48 / 4])->c_str());
    // HYPOTHESIS: the name string at +8 ends in a two-character suffix compared with g_0083a3e0.
    if (fn_0040503b(((std::string*)&pe[0x8 / 4])->substr(((std::string*)&pe[0x8 / 4])->size() - 2, std::string::npos), g_0083a3e0))
        p[0x10 / 4] = 0x17;
    d->fn_00407db2(pe[0x1c / 4]);
    d->fn_00407dd9(pe[0x2c / 4]);
    d->fn_00407de6(pe[0x28 / 4]);
    d->fn_00407df3(pe[0x18 / 4]);
    d->fn_00407dbf(pe[0x34 / 4]);
    d->fn_00407dcc(pe[0x40 / 4]);
    for (i = 0; i < n; i++)
    {
        char j = i * 5;
        for (int k = 0; k < 5; k++)
        {
            fn_004027c8_Rec* src = (fn_004027c8_Rec*)((char*)e + 0x68) + k;
            fn_004027c8_Rec* dst = (fn_004027c8_Rec*)((char*)d + 0x3c8) + (j + k);
            dst->a = src->a;
            dst->b = src->b;
            dst->c = src->c;
            dst->d = src->d;
        }
    }
}

#include "unsorted/tFighterSpecMgr.h"

// FUNCTION: STARFLEETOP 0x0040297d
// FUNCTION: STARFLEETOP 0x00402971
// FUNCTION: STARFLEETOP 0x00402967
tFighterSpecMgr g_fn_00402967_Obj;

// std::string's copy constructor, out of line, as the library header writes it.
// FUNCTION: STARFLEETOP 0x00402987
template <>
std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string(const _Myt& _X)
    : allocator(_X.allocator)
{
    _Tidy(), assign(_X, 0, npos);
}

// The library's num_get specializations that unsorted/fn_00405000.cpp defines.
#include "unsorted/fn_004055d4_do_get.h"





















// std::string::insert(iterator, char), out of line, as the library header writes it.
// FUNCTION: STARFLEETOP 0x004029b1
template <>
std::basic_string<char, std::char_traits<char>, std::allocator<char> >::iterator std::basic_string<char, std::char_traits<char>, std::allocator<char> >::insert(iterator _P, char _C)
{
    size_type _P0 = _Pdif(_P, begin());
    insert(_P0, 1, _C);
    return (begin() + _P0);
}

// std::string::substr(pos, n), out of line, as the library header writes it.
// FUNCTION: STARFLEETOP 0x004029e8
template <>
std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_string<char, std::char_traits<char>, std::allocator<char> >::substr(size_type _P, size_type _M) const
{
    return (_Myt(*this, _P, _M));
}

// HYPOTHESIS: std::istream::operator>>(long&) as the library header writes it (num_get's do_get for
// long sits at vtable +0x18), around ipfx (0x00403eda); the class stands in for basic_istream<char>.
// The analysis ends the function at the jump over its catch funclet, so the rebuilt tail scores as extra.
#include "unsorted/fn_00402a26_Istream.h"






#include "unsorted/fn_00402b73_Src.h"

// The library's stream base destructor, written as the header writes it.
// FUNCTION: STARFLEETOP 0x00402a1b
template<>
inline std::basic_ios<char, std::char_traits<char> >::~basic_ios()
{
}

// FUNCTION: STARFLEETOP 0x00402a26
fn_00402a26_Istream& fn_00402a26_Istream::fn_00402a26(long& x)
{
    iostate _St = goodbit;
    const bool _Ok = fn_00403eda(false);
    if (_Ok)
        {const _Nget& _Fac = std::use_facet(((const fn_00402b73_Src *)((const char *)this + (*(const int **)this)[1]))->fn_00402b73(), (_Nget *)0, true);
        _TRY_IO_BEGIN
        _Fac.get(_Iter(rdbuf()), _Iter(0), *this, _St, x);
        _CATCH_IO_END}
    setstate(_St);
    return (*this);
}

// The classes are in unsorted/fn_00402b22_Inner.h; empty lines keep the line numbers.
#include "unsorted/fn_00402b22_Inner.h"












// HYPOTHESIS: an owner that deletes what its first member yields; 0x00402b3a is a method of that member
#include "unsorted/fn_00402b22_Obj.h"






// FUNCTION: STARFLEETOP 0x00402b22
void fn_00402b22_Obj::fn_00402b22()
{
    if (m0 != 0)
    {
        fn_00402b22_Base* p = m0->fn_00402b3a();
        delete p;
    }
}

// FUNCTION: STARFLEETOP 0x00402b3a
fn_00402b22_Base* fn_00402b22_Inner::fn_00402b3a()
{
    std::_Lockit lock;
    if (0 < m4 && m4 < (unsigned long)-1)
        --m4;
    return m4 == 0 ? this : 0;
}

// The class is in unsorted/fn_00402b73_Src.h; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x00402b73
std::locale fn_00402b73_Src::fn_00402b73() const
{
    return (m20);
}

// HYPOTHESIS: the reference-count increment of a facet-like object (m4 is its count).
#include "unsorted/fn_00402b90_Obj.h"







// FUNCTION: STARFLEETOP 0x00402b90
void fn_00402b90_Obj::fn_00402b90()
{
    std::_Lockit lock;
    if (m4 < (unsigned long)-1)
        ++m4;
}
// HYPOTHESIS: std::istream::getline(char *, streamsize, char) as the library header writes it; the
// streambuf's sgetc, snextc and sbumpc are out-of-line instances at 0x00402cc1, 0x00402cdf and 0x00403ff1.

// MATCH-ONLY: sgetc and snextc are on a stand-in class.
#include "unsorted/fn_00402bb6_Streambuf.h"
















#include "unsorted/fn_00402bb6_Istream.h"
#include "unsorted/fn_00403ff1_Streambuf.h"



// FUNCTION: STARFLEETOP 0x00402bb6
fn_00402bb6_Istream& fn_00402bb6_Istream::fn_00402bb6(char* _S, long _N, char _D)
{
    iostate _St = goodbit;
    _Chcount = 0;
    const bool _Ok = fn_00403eda(true);
    if (_Ok && 0 < _N)
        {int _M = (unsigned char)_D;
        _TRY_IO_BEGIN
        int _C = rdbuf()->sgetc();
        for (; ; _C = rdbuf()->snextc())
            if (_C == -1)
                {_St |= eofbit;
                break;}
            else if (_C == _M)
                {++_Chcount;
                rdbuf()->sbumpc();
                break;}
            else if (--_N <= 0)
                {_St |= failbit;
                break;}
            else
                {++_Chcount;
                *_S++ = (char)_C;}
        _CATCH_IO_END}
    *_S = 0;
    setstate(_Chcount == 0 ? _St | failbit : _St);
    return (*this);
}

// FUNCTION: STARFLEETOP 0x00402cc1
template<> std::streambuf::int_type std::streambuf::sgetc()
{
    return (gptr() != 0 && gptr() < egptr() ? std::char_traits<char>::to_int_type(*gptr()) : underflow());
}

// FUNCTION: STARFLEETOP 0x00402cdf
template<> std::streambuf::int_type std::streambuf::snextc()
{
    return (std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(), sbumpc()) ? std::char_traits<char>::eof() : sgetc());
}

#include "unsorted/fn_00402cf9_Vec.h"















// FUNCTION: STARFLEETOP 0x00402cf9
void fn_00402cf9_Vec::fn_00402cf9()
{
    fn_00402cf9_Elem* last = m8;
    for (fn_00402cf9_Elem* it = m4; it != last; ++it)
        it->~fn_00402cf9_Elem();
    operator delete(m4);
    m4 = 0;
    m8 = 0;
    mc = 0;
}

#include "unsorted/fn_00402d31_Obj.h"













// FUNCTION: STARFLEETOP 0x00402d31
void fn_00402d31_Obj::fn_00402d31(int a)
{
    fn_00402d31_Target::fn_0040441e(m8, 1, a);
}

#include <vector>

// MATCH-ONLY: the library's vector destructor for strings (the inlined ~basic_string calls _Tidy(true)),
// written out so that the claim has a line of its own; fn_emit_00402d42 makes this unit emit it.
// FUNCTION: STARFLEETOP 0x00402d42
template<>
inline std::vector<std::string>::~vector()
{
    _Destroy( _First, _Last );
    allocator.deallocate( _First, _End - _First );
    _First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: exists only to make this unit emit the destructor above out of line; not a function of
// the original.
#pragma inline_depth( 0 )
void fn_emit_00402d42( std::vector<std::string> *v )
{
    v->~vector();
}
#pragma inline_depth()

#include "unsorted/fn_00402d77_Obj.h"
// The class is in unsorted/fn_00402d77_Obj.h; empty lines keep the line numbers.





// FUNCTION: STARFLEETOP 0x00402d77
void fn_00402d77_Obj::fn_00402d77(const std::string& a)
{
    m0.insert(m0.end(), 1, a);
}

// The library's string stream and stream buffer members that this unit holds.
#include "unsorted/fn_00402fe2_sstream.h"
// Declared ahead of the first use of stringbuf's vtable; defined below in address order.
template<> inline int std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> >::overflow(int _C);

// MATCH-ONLY: each is written out as the library header writes it, so that its claim has a line of
// its own; fn_emit_00402d88 makes this unit emit them.
// FUNCTION: STARFLEETOP 0x00402d88
template<>
inline std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::basic_stringstream(int _W)
    : std::basic_iostream<char, std::char_traits<char> >(&_Sb), _Sb(_W)
{
}

// FUNCTION: STARFLEETOP 0x00402dfe
template<>
inline std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::~basic_stringstream()
{
}

// The library's stream buffer destructor, written as the header writes it.
// FUNCTION: STARFLEETOP 0x004039b6
// FUNCTION: STARFLEETOP 0x00402e5d
template<>
inline std::basic_streambuf<char, std::char_traits<char> >::~basic_streambuf()
{
}

// FUNCTION: STARFLEETOP 0x00402e71
template<>
inline int std::basic_streambuf<char, std::char_traits<char> >::underflow()
{
    return (std::char_traits<char>::eof());
}

// FUNCTION: STARFLEETOP 0x00402e75
template<>
inline int std::basic_streambuf<char, std::char_traits<char> >::uflow()
{
    return (std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(), underflow())
        ? std::char_traits<char>::eof() : std::char_traits<char>::to_int_type(*_Gninc()));
}

// FUNCTION: STARFLEETOP 0x00402e92
template<>
inline int std::basic_streambuf<char, std::char_traits<char> >::xsgetn(char* _S, int _N)
{
    int _C;
    int _M, _Size;
    for (_Size = 0; 0 < _N; )
        if (gptr() != 0 && 0 < (_M = egptr() - gptr()))
        {
            if (_N < _M)
                _M = _N;
            std::char_traits<char>::copy(_S, gptr(), _M);
            _S += _M, _Size += _M, _N -= _M, gbump(_M);
        }
        else if (std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(), _C = uflow()))
            break;
        else
            *_S++ = std::char_traits<char>::to_char_type(_C), ++_Size, --_N;
    return (_Size);
}

// FUNCTION: STARFLEETOP 0x00402f06
template<>
inline int std::basic_streambuf<char, std::char_traits<char> >::xsputn(const char* _S, int _N)
{
    int _M, _Size;
    for (_Size = 0; 0 < _N; )
        if (pptr() != 0 && 0 < (_M = epptr() - pptr()))
        {
            if (_N < _M)
                _M = _N;
            std::char_traits<char>::copy(pptr(), _S, _M);
            _S += _M, _Size += _M, _N -= _M, pbump(_M);
        }
        else if (std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(), overflow(std::char_traits<char>::to_int_type(*_S))))
            break;
        else
            ++_S, ++_Size, --_N;
    return (_Size);
}

// FUNCTION: STARFLEETOP 0x00402f7c
template<>
inline std::basic_streambuf<char, std::char_traits<char> >::pos_type std::basic_streambuf<char, std::char_traits<char> >::seekoff(std::basic_streambuf<char, std::char_traits<char> >::off_type,
    std::ios_base::seekdir, std::ios_base::openmode)
{
    return (std::streampos(_BADOFF));
}

// FUNCTION: STARFLEETOP 0x00402f8e
template<>
inline std::basic_streambuf<char, std::char_traits<char> >::pos_type std::basic_streambuf<char, std::char_traits<char> >::seekpos(std::basic_streambuf<char, std::char_traits<char> >::pos_type,
    std::ios_base::openmode)
{
    return (std::streampos(_BADOFF));
}

// FUNCTION: STARFLEETOP 0x00402fa0
template<>
inline std::streambuf* std::basic_streambuf<char, std::char_traits<char> >::setbuf(char*, std::streamsize)
{
    return (this);
}

// FUNCTION: STARFLEETOP 0x00402fa5
template<>
inline int std::basic_streambuf<char, std::char_traits<char> >::sync()
{
    return (0);
}

// FUNCTION: STARFLEETOP 0x004039fd
// FUNCTION: STARFLEETOP 0x00402fa8
template<>
inline std::basic_iostream<char, std::char_traits<char> >::~basic_iostream()
{
}

// The string buffer's overflow (0x00402fe2) is in unsorted/fn_00402fe2_sstream.h, which every unit that
// sees <sstream> includes; the empty lines keep the line numbers.












































// MATCH-ONLY: exists only to make this unit emit the functions claimed above; not a function of
// the original.
#pragma inline_depth( 0 )
void fn_emit_00402d88()
{
    std::stringstream stream;
}
#pragma inline_depth()





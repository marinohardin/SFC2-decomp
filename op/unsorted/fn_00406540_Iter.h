//	fn_00406540_Iter.h: std::istreambuf_iterator<char>::equal.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00406540_Iter_h
#define fn_00406540_Iter_h 1

#include <iterator>
#include <streambuf>

// The library's istreambuf_iterator<char>::equal instance, which std::num_get's do_get (0x004055d4)
// calls. MATCH-ONLY: a stand-in class of the iterator's layout names _Peek as it is claimed.
class fn_00406540_Iter
{
public:
    char fn_00405fdf();
    std::streambuf* _Sbuf;
    bool _Got;
    char _Val;
};

// FUNCTION: STARFLEETOP 0x00406540
template<> inline bool std::istreambuf_iterator<char, std::char_traits<char> >::equal(const std::istreambuf_iterator<char, std::char_traits<char> >& _X) const
{
    if (!_Got)
        ((fn_00406540_Iter *)this)->fn_00405fdf();
    if (!_X._Got)
        ((fn_00406540_Iter *)&_X)->fn_00405fdf();
    return (_Sbuf == 0 && _X._Sbuf == 0
        || _Sbuf != 0 && _X._Sbuf != 0);
}

#endif // fn_00406540_Iter_h

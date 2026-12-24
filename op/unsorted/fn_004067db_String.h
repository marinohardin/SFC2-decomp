//	fn_004067db_String.h: the string whose compare is 0x004067db.
// Evidence:  calls (original file unknown)

#ifndef fn_004067db_String_h
#define fn_004067db_String_h 1

#include <string>

// HYPOTHESIS: the library's string::compare(pos, n, const char*, m) instance, written on a
// stand-in class of the string's layout (allocator byte, pointer, length, reserve).
class fn_004067db_String
{
public:
    int fn_004067db(size_t _P0, size_t _N0, const char* _S, size_t _M) const;
    // HYPOTHESIS: the library's inline string::compare(const char*).
    int compare(const char* _S) const
        {return (fn_004067db(0, _Len, _S, std::char_traits<char>::length(_S))); }
    char _A;
    char* _Ptr;
    size_t _Len;
    size_t _Res;
    static const char* _Psum(const char* _P, size_t _N)
        {return (_P == 0 ? 0 : _P + _N); }
    // HYPOTHESIS: the out-of-line copy of compare(const char*), called by 0x005b7c89.
    int fn_005bd3b9(const char* _S) const;
};

#endif // fn_004067db_String_h

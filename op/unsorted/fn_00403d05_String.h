//	fn_00403d05_String.h: the stand-in class of std::string::find(const char*, pos, n), 0x00403d05.
// Evidence:  calls (original file unknown)

#ifndef fn_00403d05_String_h
#define fn_00403d05_String_h 1

#include <stddef.h>

// HYPOTHESIS: the library's string::find(const char*, pos, n) instance, written on a stand-in
// class of the string's layout (allocator byte, pointer, length, reserve).
class fn_00403d05_String
{
public:
    size_t fn_00403d05(const char* _S, size_t _P, size_t _N) const;
    char _A;
    char* _Ptr;
    size_t _Len;
    size_t _Res;
};

#endif // fn_00403d05_String_h

//	fn_00460e13_class.h: the string buffer whose str the game's units call out of line.
// Evidence:  shape (original file unknown)

#ifndef fn_00460e13_class_h
#define fn_00460e13_class_h 1

#include <string>

// HYPOTHESIS: 0x00460e13 is the library's basic_stringbuf<char>::str(const string&): it tidies
// the buffer (0x004041b2) and initialises it again (0x004048dd) with the mode at +0x44.
class fn_00460e13_class
{
public:
    void str(const std::string &_Newstr);
    void _Tidy();
    void _Init(const char *_S, unsigned int _N, int _M);

    char pad_000[0x44];
    int _Strmode;
};

#endif	// fn_00460e13_class_h

//	fn_0040233b_Object.h: the object 0x0040233b is called on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0040233b_Object_h
#define fn_0040233b_Object_h 1

#include <string>

// HYPOTHESIS: an object whose 0x0040257f turns a string into another string and a count,
// and whose 0x004026ec consumes that result; neither is written yet.
class fn_0040233b_Object
{
public:
    std::string fn_0040257f(std::string text, char* count);
    bool fn_004026ec(const std::string& text, int arg, char count);
    bool fn_0040233b(std::string text, int arg);
};

#endif	// fn_0040233b_Object_h

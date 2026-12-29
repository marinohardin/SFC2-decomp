//	fn_0042cfaf_string.h: the std::string subclass whose copy constructor is 0x0042cfaf.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0042cfaf_string_h
#define fn_0042cfaf_string_h 1

#include <string>

// HYPOTHESIS: a class derived from std::string, whose copy constructor has the string's inlined;
// its name is not known.
class fn_0042cfaf_string : public std::string
{
public:
	fn_0042cfaf_string( const fn_0042cfaf_string& other );
};

#endif // fn_0042cfaf_string_h

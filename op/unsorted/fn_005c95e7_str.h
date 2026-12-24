//	fn_005c95e7_str.h: a std::string subclass used by 0x005c95e7.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005c95e7_str_h
#define fn_005c95e7_str_h 1

#include <string>

// HYPOTHESIS: a string-like class (a std::string inside) with an out-of-line constructor; two of its members take a string and return one.
class fn_005c95e7_str : public std::string
{
public:
	fn_005c95e7_str();
	std::string fn_0042d171( const std::string & a1 );
	std::string fn_0042d1de( const std::string & a1 );
};

#endif // fn_005c95e7_str_h

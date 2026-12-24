//	fn_005d5643_object.h: the object 0x005d5643 returns.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d5643_object_h
#define fn_005d5643_object_h 1

#include <string>

class fn_0046de28_object;

// HYPOTHESIS: the object 0x005d5643 returns; the result of 0x005d5c03 is only compared with 0.
class fn_005d5643_object
{
public:
	int fn_005d5c03();
	// HYPOTHESIS: a jump to 0x005d64f4; 0x0046d9cf passes no argument and ignores any result.
	void fn_005d586b();
	// HYPOTHESIS: 0x0046db64 passes 1 last and ignores any result.
	void fn_005d58ee( const std::string& a1, const std::string& a2, const std::string& a3,
		std::wstring a4, fn_0046de28_object& a5, int a6 );
};

fn_005d5643_object *fn_005d5643();

#endif	// fn_005d5643_object_h

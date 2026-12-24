//	c_0060b6d0.h: the class of 0x0060b6d0.
// Evidence:  calls (original name and file unknown)

#ifndef c_0060b6d0_h
#define c_0060b6d0_h 1

#include <map>
#include <string>

// HYPOTHESIS: the class owning 0x0060b6d0 and 0x0060b7f4 is unnamed in the exe; both are
// thiscall members that share this. 0x0060b7f4 returns the text stored for a key (it is
// assigned through std::string::assign at 0x0040428e).
class c_0060b6d0
{
public:
	void fn_0060b6d0( int key );
	std::string& fn_0060b7f4( int* key );
	void fn_0060b715();

	// HYPOTHESIS: the key and value types; the validate text names the member, and its
	// size() is read at +0x10.
	std::map< int, std::string > fStringMap;
};

#endif	// c_0060b6d0_h

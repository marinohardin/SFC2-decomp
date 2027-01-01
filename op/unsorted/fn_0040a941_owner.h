//	fn_0040a941_owner.h
//
//	The functions of this class are in unsorted/fn_0040A000.cpp.

#if !defined( fn_0040a941_owner_h )
#define fn_0040a941_owner_h

#include <string>

// HYPOTHESIS: the owner is unknown; it holds an array of strings at +0x66c.
class fn_0040a941_owner
{
public:
	void fn_0040a941(short a1, std::string a2);
	std::string fn_0040a98a(short a1);

	char	pad00[0x66c];
	std::string	m_66c[1];
};

#endif

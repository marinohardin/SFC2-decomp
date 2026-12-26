//	fn_0054ba13_owner.h: the class 0x0054ba13 is claimed on.

#if !defined( fn_0054ba13_owner_h )
#define fn_0054ba13_owner_h

#include <string>

// HYPOTHESIS: the owner is unknown; it holds a string at +0x10 that this member returns by copy.
class fn_0054ba13_owner
{
public:
	std::string fn_0054ba13() const;

	char	pad00[0x10];
	std::string	m_10;
};

#endif

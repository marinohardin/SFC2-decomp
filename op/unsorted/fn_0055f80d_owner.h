//	fn_0055f80d_owner.h: shared by unsorted/fn_0055F80D.cpp and unsorted/nAsyncSecurityProcedures__tChallengeClient_005CF599.cpp.

#if !defined( fn_0055f80d_owner_h )
#define fn_0055f80d_owner_h 1

#include <string>

// HYPOTHESIS: the owner is unknown; it holds a string at +0x10 that this member assigns.
class fn_0055f80d_owner
{
public:
	void fn_0055f80d(const std::string &text);

	char	pad00[0x10];
	std::string	m_10;
};

#endif

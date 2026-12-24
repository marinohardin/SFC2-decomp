//	fn_00606f87_owner.h: the class of 0x00606f0a to 0x00606f87.
#if !defined( fn_00606f87_owner_h )
#define fn_00606f87_owner_h

#include <string>
#include "Common/Thread/Optex.h"

class fn_00606f87_object;

// HYPOTHESIS: the owner is unknown; it holds an optex at +0xb8 and a string at +0xd4.
class fn_00606f87_owner
{
public:
	void fn_00606f0a( std::string value );
	std::string fn_00606f4b() const;
	void fn_00606f87( fn_00606f87_object **out );

	char	pad00[0xb8];
	tOptex	m_b8;
	char	pad_cc[0xd4 - 0xb8 - 0x14];
	std::string	m_d4;
};

#endif

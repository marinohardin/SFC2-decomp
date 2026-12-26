// unsorted/fn_00549d90_owner.h

#if !defined( fn_00549d90_owner_h )
#define fn_00549d90_owner_h

#include <iosfwd>
#include <string>

// HYPOTHESIS: the owner is unknown; it reads one entry of a generic file into its string at +0x58.
class fn_00549d90_owner
{
public:
	void fn_00549d90( std::istream* stream );

	char		pad00[0x58];
	std::string	m_58;
};

#endif

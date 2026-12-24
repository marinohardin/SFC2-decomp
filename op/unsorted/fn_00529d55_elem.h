//	fn_00529d55_elem.h: the element fn_00583884 copy-constructs.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00529d55_elem_h
#define fn_00529d55_elem_h 1

#include <string>
#include <vector>

#include "unsorted/fn_00529e49_owner.h"

// HYPOTHESIS: the record fn_00529e49_owner under the name the claim of 0x00583884 carries; the
// copy constructor 0x00529d55 builds the same members and ends in that record's 0x00529f6c.
class fn_00529d55_elem
{
public:
	fn_00529d55_elem(const fn_00529d55_elem& other);
	~fn_00529d55_elem();	// 0x00529e92

	int	m_00;
	std::string	m_04;
	std::string	m_14;
	std::string	m_24;
	std::string	m_34;
	int	m_44;
	int	m_48;
	tMetaLocationSpec	m_4c;
	char	m_64[0x88 - 0x64];
	int	m_88;
	std::vector<fn_0052a343_elem>	m_8c;
	tObject_00529e0f	m_9c;
	std::vector<fn_0052a343_elem>	m_c4;
	int	m_d4;
	fn_00529e49_item	*m_d8[20];
	int	m_128;
	int	m_12c;
};

#endif

//	fn_00529e49_owner.h: the record 0x00531306 fills through 0x00529e49.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00529e49_owner_h
#define fn_00529e49_owner_h 1

#include <string>
#include <vector>

#include "unsorted/tMetaLocationSpec.h"
#include "unsorted/fn_0052a343_elem.h"
#include "unsorted/tObject_00529e0f.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tTeamSpec.h"

// HYPOTHESIS: the class's name is unknown. tSecurityPanel's 0x0048d2b4 builds one on its stack
// (0x130 bytes), hands it to 0x0052ce47, which passes it on to 0x00531306, and destroys it.
class fn_00529e49_owner
{
public:
	fn_00529e49_owner();	// 0x00529c78
	~fn_00529e49_owner();	// 0x00529e92
	fn_00529e49_owner &fn_00529e49(void *p);
	void fn_00529f6c(void *p);

	int	m_00;	// not set by the constructor
	std::string	m_04;
	std::string	m_14;
	std::string	m_24;
	std::string	m_34;
	int	m_44;
	int	m_48;
	tMetaLocationSpec	m_4c;
	// HYPOTHESIS: words the constructor does not set and 0x00529f6c copies one by one.
	int	m_64;
	int	m_68;
	int	m_6c;
	int	m_70;
	int	m_74;
	int	m_78;
	int	m_7c;
	int	m_80;
	int	m_84;
	int	m_88;
	// HYPOTHESIS: the element type is not proven.
	std::vector<fn_0052a343_elem>	m_8c;
	tObject_00529e0f	m_9c;
	// HYPOTHESIS: a vector of plain 0xc-byte elements (0x0052a93d erases them); its destructor is
	// the folded 0x00571a7a, so it is declared as that claim's type.
	fn_005717f7_vector	m_c4;
	int	m_d4;	// HYPOTHESIS: flags; 0x0048d2b4 tests 0x10
	tTeamSpec	*m_d8[20];
	int	m_128;	// HYPOTHESIS: the number of items
	int	m_12c;
};

#endif	// fn_00529e49_owner_h

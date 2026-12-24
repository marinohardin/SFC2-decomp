//	fn_004bcf06_owner.h: the owner of the race, hull and class drop lists.

#ifndef fn_004bcf06_owner_h
#define fn_004bcf06_owner_h 1

#include <vector>

#include "Tiger/tstring.h"
#include "unsorted/tDropListData.h"

// The object behind the race, hull and class drop lists; the exe does not name its class. The
// constructor (0x004bcb55) binds the three value objects to their names and fills the lists;
// 0x004bc7d7 calls 0x004bcf06, 0x004bcf15 and 0x004bcf32 on the same object.
class fn_004bcf06_owner
{
public:
	fn_004bcf06_owner();
	~fn_004bcf06_owner();
	void fn_004bcf06(int a1);
	void fn_004bcf15(int a1);
	void fn_004bcf32(int a1);
	void fn_004bce26();

	tDropListData	m_00;	// "RaceDropList"
	tDropListData	m_2c;	// "HullDropList"
	tDropListData	m_58;	// "ClassList"
	// HYPOTHESIS: the entries each drop list shows, "Random" first.
	std::vector<tString>	m_84;
	std::vector<tString>	m_94;
	std::vector<tString>	m_a4;
};

#endif	// fn_004bcf06_owner_h

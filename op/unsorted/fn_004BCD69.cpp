// HYPOTHESIS: layout inferred from the stores in 0x004bcd69.
class fn_004bcd69_class
{
public:
    fn_004bcd69_class();
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
};

// FUNCTION: STARFLEETOP 0x004bcd69
fn_004bcd69_class::fn_004bcd69_class()
{
    field_10 = 0;
    field_00 = 1;
    field_04 = 25;
}

#include <vector>

#include "Tiger/tstring.h"
#include "unsorted/tDropListData.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf

// The object behind the race, hull and class drop lists; the exe does not name its class. The
// constructor (0x004bcb55) binds the three value objects to their names and fills the lists;
// 0x004bc7d7 calls 0x004bcf06, 0x004bcf15 and 0x004bcf32 on the same object.
class fn_004bcf06_owner
{
public:
	~fn_004bcf06_owner();
	int fn_004bcf06(int a1);

	tDropListData	m_00;	// "RaceDropList"
	tDropListData	m_2c;	// "HullDropList"
	tDropListData	m_58;	// "ClassList"
	// HYPOTHESIS: the entries each drop list shows, "Random" first.
	std::vector<tString>	m_84;
	std::vector<tString>	m_94;
	std::vector<tString>	m_a4;
};

// The analysis names this address for tValueBase, whose destructor it inlines three times. The
// function starts at 0x004bcd7d: its 10-byte exception prolog is split off in the function list,
// so the score compares the whole function with a body that starts 10 bytes late.
// FUNCTION: STARFLEETOP 0x004bcd87
fn_004bcf06_owner::~fn_004bcf06_owner()
{
	fn_004d35bf( "ClassList", false );
	fn_004d35bf( "HullDropList", false );
	fn_004d35bf( "RaceDropList", false );
}

// FUNCTION: STARFLEETOP 0x004bcf06
int fn_004bcf06_owner::fn_004bcf06(int a1)
{
	return m_58.fn_004cf594(a1);
}

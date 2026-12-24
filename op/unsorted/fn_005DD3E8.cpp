// Unit:      unsorted/fn_005DD3E8.cpp
// Functions: 0x005dd3e8 to 0x005ddf18, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "unsorted/fn_004cf594_class.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/tMetaMapControl.h"
#include "unsorted/tMetaClientNewsCtlrC.h"

extern char g_00c38458;    // "ASCIICharacterSet"
// The strings are defined in unsorted/fn_005DD000.cpp and unsorted/fn_005DCB96.cpp.
extern std::string g_00c389b0;
extern std::string g_00c389c0;
extern std::string g_00c38a38;
extern std::string g_00c38a48;

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern int g_0091f8b8;

// HYPOTHESIS: the class is unnamed; its one known member is a string at +0x8.
class fn_005dd986_owner
{
public:
	~fn_005dd986_owner();

	char m_00[8];
	std::string m_08;
};

// HYPOTHESIS: the class of 0x005dda1c and 0x005dda37 is unnamed.
class fn_005dda1c_owner
{
public:
	void fn_005dda1c();
	void fn_005dda37(int param_1);
};

class fn_005ddcb5_owner
{
public:
	int fn_005ddcb5();
};

// FUNCTION: STARFLEETOP 0x005dd5f6
const std::string& fn_005dd5f6()
{
	return g_00c38458 ? g_00c389c0 : g_00c38a48;
}

// FUNCTION: STARFLEETOP 0x005dd60a
const std::string& fn_005dd60a()
{
	return g_00c38458 ? g_00c389b0 : g_00c38a38;
}

// FUNCTION: STARFLEETOP 0x005dd986
fn_005dd986_owner::~fn_005dd986_owner()
{
}

// HYPOTHESIS: the symbol table gives 0x005e488e to tMetaMapNormalHex, though the object here is
// the one 0x00607d61 returns (identical code folded); the int at +0x18 of the result is unnamed.
// FUNCTION: STARFLEETOP 0x005dda1c
void fn_005dda1c_owner::fn_005dda1c()
{
	fn_005dda37(*(const int*)((const char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e() + 0x18));
}

// FUNCTION: STARFLEETOP 0x005ddcb5
int fn_005ddcb5_owner::fn_005ddcb5()
{
	return g_0091f8b8;
}

// HYPOTHESIS: the four functions below act on three objects 0x2c apart at the address 0x005e488e
// returns (identical code folded, as at 0x005dda1c). The caller of the first three (0x005df3bc)
// passes the news controller, and an argument they do not read.
// FUNCTION: STARFLEETOP 0x005ddcbb
void tMetaClientNewsCtlrC::fn_005ddcbb( long* param_1 )
{
	char* views = (char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	((fn_004cf594_class*)(views + 0x2c))->fn_004c2288();
	((fn_004cf594_class*)(views + 0x58))->fn_004c2288();
}

// FUNCTION: STARFLEETOP 0x005ddd1d
void tMetaClientNewsCtlrC::fn_005ddd1d( long* param_1 )
{
	char* views = (char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	((fn_004cf594_class*)views)->fn_004c2288();
	((fn_004cf594_class*)(views + 0x58))->fn_004c2288();
}

// FUNCTION: STARFLEETOP 0x005ddd7e
void tMetaClientNewsCtlrC::fn_005ddd7e( long* param_1 )
{
	char* views = (char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	((fn_004cf594_class*)views)->fn_004c2288();
	((fn_004cf594_class*)(views + 0x2c))->fn_004c2288();
}

// FUNCTION: STARFLEETOP 0x005dddd1
void fn_005dddd1()
{
	char* views = (char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	for (int i = 0; i < 3; i++)
	{
		((fn_004cf594_class*)(views + i * 0x2c))->fn_004c2288();
	}
}

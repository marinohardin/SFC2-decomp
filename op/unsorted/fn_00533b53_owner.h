//	fn_00533b53_owner.h: fn_00533b53_owner, shared by the units that use it.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00533b53_owner_h
#define fn_00533b53_owner_h 1

#include <string>

// HYPOTHESIS: the class is not known; only the string it compares, at +0x18, is declared.
class fn_00533b53_owner
{
public:
	int fn_00533b53(const std::string& aName);

	char		field_00[0x18];
	std::string	field_18;
	// HYPOTHESIS: 0x0060d234 walks an array of these in steps of 0x2c; the word is unknown.
	int			field_28;
};

#endif	// fn_00533b53_owner_h

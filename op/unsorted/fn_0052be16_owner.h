//	fn_0052be16_owner.h: the class 0x0052be16 destroys.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0052be16_owner_h
#define fn_0052be16_owner_h 1

#include <string>

// HYPOTHESIS: the class is not known; only the two strings its destructor destroys, at +0x04 and
// +0x18, are declared.
class fn_0052be16_owner
{
public:
	~fn_0052be16_owner();

	long		field_00;
	std::string	field_04;
	long		field_14;
	std::string	field_18;
};

#endif	// fn_0052be16_owner_h

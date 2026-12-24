//	tTeamSpec.h: tTeamSpec, a team's record, 0x18c bytes.
// Evidence:  class name from the exe's RTTI; original file unknown

#ifndef tTeamSpec_h
#define tTeamSpec_h 1

#include <string>

#include "unsorted/tStrength.h"

// The destructor gives the members it destroys; the copy constructor (0x0052a18f) copies the rest
// one by one, and 0x00529f6c allocates 0x18c bytes for one. The 18 strings' destructor is folded
// with others of the same code.
// HYPOTHESIS: the types of the plain members are those of unsorted/C_0052a2b5.h, whose readers
// show them; that class looks like this one under another name.
class tTeamSpec
{
public:
	// The copy constructor, 0x0052a18f, is the compiler's own.
	virtual ~tTeamSpec(); // 0x00529c13

	std::string field_0x4;
	int field_0x14;
	float field_0x18;
	int field_0x1c;
	float field_0x20;
	bool field_0x24;
	bool field_0x25;
	tStrength field_0x28;
	int32u field_0x4c;
	int32u field_0x50;
	std::string field_0x54;
	std::string field_0x64[18];
	int field_0x184;
	int field_0x188;
};

typedef char tTeamSpec_size_check[ sizeof( tTeamSpec ) == 0x18c ? 1 : -1 ];

#endif // tTeamSpec_h

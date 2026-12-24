//	fn_005505f1_Record.h
//
#if !defined( fn_005505f1_Record_h )
#define fn_005505f1_Record_h

#include <string>

// HYPOTHESIS: the class and its member names are not known; the layout follows the offsets the
// function uses (+4 a dword, +8 a byte, +0xc a std::string, +0x1c a byte).
class fn_005505f1_Record
{
public:
	fn_005505f1_Record& fn_005505f1( const fn_005505f1_Record* other );

	int field_00;
	int field_04;
	char field_08;
	std::string field_0c;
	char field_1c;
};

#endif

// Unit:      unsorted/fn_005505F1.cpp
// Evidence:  marker (original file unknown)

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

// FUNCTION: STARFLEETOP 0x005505f1
fn_005505f1_Record& fn_005505f1_Record::fn_005505f1( const fn_005505f1_Record* other )
{
	field_04 = other->field_04;
	field_08 = other->field_08;
	field_0c.assign( other->field_0c, 0, (unsigned int) -1 );
	field_1c = other->field_1c;
	return *this;
}

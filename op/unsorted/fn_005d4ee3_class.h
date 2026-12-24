//	fn_005d4ee3_class.h: the object 0x005d5643 returns.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d4ee3_class_h
#define fn_005d4ee3_class_h 1

#include <string>

class fn_0045e63a_record;

// HYPOTHESIS: the 0x1b4-byte object 0x005d4ee3 constructs; its name is not settled.
class fn_005d4ee3_class
{
public:
	fn_005d4ee3_class();
	virtual ~fn_005d4ee3_class();

	// HYPOTHESIS: fills the record of the server with that name; its assertion reads
	// "serverInfo != NULL", and the caller at 0x005d795f tests AL.
	bool fn_005d5e44( const std::string& param_1, fn_0045e63a_record* serverInfo );

	char field_004[0x1b0];
};

#endif

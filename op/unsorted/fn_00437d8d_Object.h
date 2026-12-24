//	fn_00437d8d_Object.h: the class of 0x00437d8d.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00437d8d_Object_h
#define fn_00437d8d_Object_h 1

class fn_00437d8d_Source;

class fn_00437d8d_Object
{
public:
	bool fn_00437d8d();

	// HYPOTHESIS: the roles of the members.
	char	pad00[0x2c];
	fn_00437d8d_Source	*field_2c;
	char	pad30[0x94];
	int	field_c4;
};

#endif	// fn_00437d8d_Object_h

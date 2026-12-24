//	fn_004a9803_Object.h: what the slot 83 of a ship's system object returns.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004a9803_Object_h
#define fn_004a9803_Object_h 1

class fn_004a9803_Object
{
public:
	unsigned short fn_004380e2( long param_1 );
	// 0x00437a2f reads the count as a signed word and the choice as a byte.
	void fn_00437a2f( short param_1, bool param_2 );
	float fn_00438105();

	// HYPOTHESIS: the roles of the members.
	char	pad00[0x94];
	float	field_94;
	char	pad98[0x4];
	float	field_9c;
};

#endif	// fn_004a9803_Object_h

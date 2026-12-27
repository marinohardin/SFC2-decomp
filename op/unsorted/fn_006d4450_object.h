#ifndef fn_006d4450_object_h
#define fn_006d4450_object_h 1

// HYPOTHESIS: something that expires: the time at +0x14, valid only with the flag at +0x18.
class fn_006d4450_object
{
public:
	bool fn_006d4450( int margin );

	char m_00[ 0x14 ];
	int field_14;
	bool field_18;
};

#endif	// fn_006d4450_object_h

//	fn_00680420_owner.h: the reader of a machine's code, as 0x00680420 to 0x00680480 see it.
//	Moved from unsorted/fn_00680270.cpp so unsorted/tNotifiee.cpp can call its members.

#ifndef fn_00680420_owner_h
#define fn_00680420_owner_h 1

struct fn_00680420_value;
struct fn_00680420_table;

// HYPOTHESIS: the object that runs a machine's code: the bytes at +8, the table at +0xc, the
// position in the bytes at +0xfe4.
class fn_00680420_owner
{
public:
	fn_00680420_value *fn_00680420( short index );
	int *fn_00680460( short index );
	int fn_00680480();

	char	pad_000[ 8 ];
	unsigned char	*field_008;
	fn_00680420_table	*field_00c;
	char	pad_010[ 0xfe4 - 0x10 ];
	int	field_fe4;
};

#endif	// fn_00680420_owner_h

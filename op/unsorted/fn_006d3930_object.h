//	fn_006d3930_object.h: the object 0x006d3930 is a member of.
// Evidence:  0x006d3930 and its caller 0x006d2360 (original name and file unknown)

#ifndef fn_006d3930_object_h
#define fn_006d3930_object_h 1

// HYPOTHESIS: 0x14 bytes, a tree with an unsigned key; 0x006d3930 takes the address of a handle and
// returns how many elements it erased.
class fn_006d3930_object
{
public:
	unsigned int fn_006d3930( void **handle );

	char field_0[ 0x14 ];
};

#endif	// fn_006d3930_object_h

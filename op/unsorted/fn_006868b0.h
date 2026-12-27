//	fn_006868b0.h: the value 0x006868b0 builds from a rectangle; original file unknown.

#ifndef fn_006868b0_h
#define fn_006868b0_h 1

struct tRect;

// HYPOTHESIS: an eight-byte value built from a rectangle by its constructor (0x006868b0) and
// passed by value to 0x0068a700; its members are the rectangle's four words.
class fn_006868b0
{
public:
	fn_006868b0( const tRect *rect );
	// HYPOTHESIS: declared, so the value is built in place in the argument.
	fn_006868b0( const fn_006868b0 &other );
	short field_00;
	short field_02;
	short field_04;
	short field_06;
};

#endif	// fn_006868b0_h

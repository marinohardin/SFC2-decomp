//	fn_004c229e_owner.h: the object of 0x1c bytes a drop-down list measures its entries with.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004c229e_owner_h
#define fn_004c229e_owner_h 1

class tString;

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
// HYPOTHESIS: the member at tDropList +0x1cc is one: its constructor 0x004c2292, 0x004c22b0 and
// 0x004c22e8 stand next to 0x004c229e, and 0x004ce434, which ends it, next to 0x004ce4ea.
class fn_004c229e_owner
{
public:
	fn_004c229e_owner * fn_004c229e(int a1);
	int fn_004ce4ea(int);
	// 0x004c22e8: HYPOTHESIS: the width of a text.
	int fn_004c22e8( const tString &text );

	unsigned char field_00[ 0x1c ];
};

#endif	// fn_004c229e_owner_h

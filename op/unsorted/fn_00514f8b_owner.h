//	fn_00514f8b_owner.h: fn_00514f8b_owner, the 0x24-byte record 0x00514f8b copies.
// Evidence:  shape (original name and file unknown)

#ifndef fn_00514f8b_owner_h
#define fn_00514f8b_owner_h 1

// HYPOTHESIS: the owner is unknown; the shape is the only evidence. 0x00514f8b copies a 0x24-byte
// record (eight words and a byte) from its argument and returns the destination.
class fn_00514f8b_owner
{
public:
	fn_00514f8b_owner *fn_00514f8b(const fn_00514f8b_owner *source);

	int m_0[8];
	char m_20;
};

#endif	// fn_00514f8b_owner_h

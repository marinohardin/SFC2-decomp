//	fn_004321f9_owner.h: the object whose byte at +0x11 the function at 0x004321f9 returns.
// Evidence:  calls (original name and file unknown); 0x004725e5 calls it on 0x008f5b98

#ifndef fn_004321f9_owner_h
#define fn_004321f9_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004321f9_owner
{
public:
	char fn_004321f9();

	char	pad00[0x11];
	char	m_11;
};

#endif	// fn_004321f9_owner_h

//	fn_004321ef_owner.h: the object whose byte at +0x11 the function at 0x004321ef sets.
// Evidence:  calls (original name and file unknown); 0x0046ed6a calls it on 0x008f5b98

#ifndef fn_004321ef_owner_h
#define fn_004321ef_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004321ef_owner
{
public:
	void fn_004321ef(char a1);

	char	pad00[0x11];
	char	m_11;
};

#endif	// fn_004321ef_owner_h

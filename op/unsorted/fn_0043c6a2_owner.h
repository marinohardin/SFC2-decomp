//	fn_0043c6a2_owner.h: the class of 0x0043c6a2, which clears the member at +0xfc.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0043c6a2_owner_h
#define fn_0043c6a2_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0043c6a2_owner
{
public:
	void fn_0043c6a2();

	char	pad00[0xfc];
	int	m_fc;
};

#endif	// fn_0043c6a2_owner_h

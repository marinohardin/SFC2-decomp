//	fn_004c560c_owner.h: fn_004c560c_owner, the class of 0x004c560c.
// Evidence:  use (0x004c5790 calls it on the frame's tHelpWinMgr_SFC; the name is a placeholder)

#ifndef fn_004c560c_owner_h
#define fn_004c560c_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004c560c_owner
{
public:
	void fn_004c560c();

	char	pad00[0x8];
	int	m_8;
	char	m_c;
};

#endif	// fn_004c560c_owner_h

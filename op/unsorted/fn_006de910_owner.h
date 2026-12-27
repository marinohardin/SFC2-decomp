//	fn_006de910_owner.h: an operation with three time limits.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006de910_owner_h
#define fn_006de910_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006de910_owner
{
public:
	void fn_006de910(int a1, int a2, int a3);
	unsigned int fn_006de940();
	unsigned int fn_006de970();
	unsigned int fn_006de9a0();
	void fn_006de9d0(fn_006de910_owner* other);

	char	pad00[0x2c];
	int	m_2c;
	char	pad30[0x60];
	// HYPOTHESIS: unsigned, from the compare in 0x006de940 and 0x006de970
	unsigned int	m_90;
	unsigned int	m_94;
	int	m_98;
};

#endif

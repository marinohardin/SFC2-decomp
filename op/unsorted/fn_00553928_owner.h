//	fn_00553928_owner.h: the class 0x00553928 is claimed on, its member and its argument.

#if !defined( fn_00553928_owner_h )
#define fn_00553928_owner_h

// HYPOTHESIS: the member at +0x18 takes two dwords of the argument.
struct fn_00553928_arg
{
	int	m_00;
	int	m_04;
	int	m_08;
};

class fn_00553928_member
{
public:
	void fn_0053f46d(int a, int b);
};

class fn_00553928_owner
{
public:
	void fn_00553928(const fn_00553928_arg &arg);

	char	pad00[0x18];
	fn_00553928_member	m_18;
};

#endif

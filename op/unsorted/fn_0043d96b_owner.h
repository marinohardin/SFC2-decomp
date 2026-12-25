//	fn_0043d96b_owner.h: the class of 0x0043d96b.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0043d96b_owner_h
#define fn_0043d96b_owner_h 1

// HYPOTHESIS: the owner is unknown; the function resets four members and clamps m_68 to zero.
class fn_0043d96b_owner
{
public:
	void fn_0043d96b();

	char	pad00[0x58];
	int		m_58;
	int		m_5c;
	float	m_60;
	int		m_64;
	float	m_68;
	char	pad6c[0x8];
	int		m_74;
};

#endif	// fn_0043d96b_owner_h

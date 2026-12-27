#ifndef UNSORTED_FN_00618850_OWNER_H
#define UNSORTED_FN_00618850_OWNER_H

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence (vftable 0x007b662c).
class fn_00618850_elem
{
public:
	int	m_0;
	int	m_4;
	int	m_8;
	int	m_c;
};

class fn_00618850_owner
{
public:
	fn_00618850_owner(const fn_00618850_elem * a1, int a2, const void * a3, int a4);
	// MATCH-ONLY: throw(); 0x00618c80 stores no unwind state before it calls this destructor.
	virtual ~fn_00618850_owner() throw();

	int	m_4;
	fn_00618850_elem	m_8;
	char	m_18;
	void *	m_1c;
	int	m_20;
};

#endif

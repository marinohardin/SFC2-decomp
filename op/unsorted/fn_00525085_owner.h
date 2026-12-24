//	fn_00525085_owner.h: the owner of 0x00525085, shared by the units that call it.
// Evidence:  the shape of 0x00525085 (original class unknown)

#ifndef fn_00525085_owner_h
#define fn_00525085_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00525085_elem
{
public:
	fn_00525085_elem *	m_0;
	char	pad04[0x4];
	int	m_8;
	int	m_c;
	int	m_10;
	int	m_14;
	int	m_18;
};

class fn_00525085_owner
{
public:
	bool fn_00525085(int a1, int a2, bool a3);

	char	pad00[0x4];
	fn_00525085_elem *	m_4;
};

#endif // fn_00525085_owner_h

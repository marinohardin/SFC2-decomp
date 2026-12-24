//	fn_0052db22_owner.h: the vector 0x0052db22 destroys, shared with the unit of 0x0052b1f2.
// Evidence:  its own functions (original name and file unknown)

#ifndef fn_0052db22_owner_h
#define fn_0052db22_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052db22_elem
{
public:
	void fn_0052e1cd();
	void fn_0052e176(const fn_0052db22_elem & other);

	char	pad00[0x30];
};

class fn_0052db22_owner
{
public:
	void fn_0052db22();
	fn_0052db22_elem * fn_0052dbd3(fn_0052db22_elem * first, fn_0052db22_elem * last);

	char	pad00[0x4];
	fn_0052db22_elem *	m_4;
	fn_0052db22_elem *	m_8;
	fn_0052db22_elem *	m_c;
};

#endif // fn_0052db22_owner_h

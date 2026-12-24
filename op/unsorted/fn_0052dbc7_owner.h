//	fn_0052dbc7_owner.h: the class of 0x0052dbc7; a container of three words.

#ifndef fn_0052dbc7_owner_h
#define fn_0052dbc7_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052dbc7_owner
{
public:
	int fn_0052dbc7();
	int fn_0052dc9d(int, int);
	// HYPOTHESIS: the first and last words are a range, read through inline accessors.
	int begin() const { return m_4; }
	int end() const { return m_8; }
	void clear() { fn_0052dc9d(begin(), end()); }

	char	pad00[0x4];
	int	m_4;
	int	m_8;
};

#endif	// fn_0052dbc7_owner_h

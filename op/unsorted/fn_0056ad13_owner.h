//	fn_0056ad13_owner.h: the vector 0x0056ad13 destroys, shared with the unit of 0x0056b097.

#if !defined( fn_0056ad13_owner_h )
#define fn_0056ad13_owner_h

// HYPOTHESIS: a vector-like class (first at 4, last at 8, end at 0xc) of 0xa8-byte elements with a
// virtual destructor; this member is its tidy. The names are placeholders.
class fn_0056ad13_elem
{
public:
	virtual ~fn_0056ad13_elem();

	char m_04[0xa4];
};

class fn_0056ad13_owner
{
public:
	void fn_0056ad13();

	long m_00;
	fn_0056ad13_elem *m_04;
	fn_0056ad13_elem *m_08;
	fn_0056ad13_elem *m_0c;
};

#endif

//	fn_0056edfe_owner.h: the vector destroyed by 0x0056edfe.
// Evidence:  the loop's step and its virtual call; tClientCharacter's member at +0xb4 is one

#ifndef fn_0056edfe_owner_h
#define fn_0056edfe_owner_h 1

// HYPOTHESIS: a vector's _Tidy for an element of 0x4c bytes with a virtual destructor, as
// 0x0056ad13; the table's name (vector<int>'s destructor) cannot hold such an element.
class fn_0056edfe_elem
{
public:
	virtual ~fn_0056edfe_elem();

	char	pad04[0x48];
};

class fn_0056edfe_owner
{
public:
	void fn_0056edfe();

	int			m_00;
	fn_0056edfe_elem*	m_04;
	fn_0056edfe_elem*	m_08;
	fn_0056edfe_elem*	m_0c;
};

// MATCH-ONLY: the same vector for a unit that deletes it (0x0042cc05); its destructor is the call.
class fn_0042cc05_vector : public fn_0056edfe_owner
{
public:
	~fn_0042cc05_vector() { fn_0056edfe(); }
};

#endif	// fn_0056edfe_owner_h

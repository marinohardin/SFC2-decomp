//	fn_00544725_elem.h
//
#if !defined( fn_00544725_elem_h )
#define fn_00544725_elem_h

// HYPOTHESIS: the element class of this vector is not known: 0x10 bytes with a virtual
// destructor, a dword at +4, a byte at +8 and a dword at +0xc, which the assignment copies.
class fn_00544725_elem
{
public:
	virtual ~fn_00544725_elem();

	int m_04;
	char m_08;
	int m_0c;
};

#endif

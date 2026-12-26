//	fn_0057e9e3_owner.h
//
//	The function of this class is in unsorted/fn_0057E9E3.cpp.
//
#if !defined( fn_0057e9e3_owner_h )
#define fn_0057e9e3_owner_h

// HYPOTHESIS: an indexed accessor over 16-byte elements that start at the pointer at +0x04.
struct fn_0057e9e3_elem
{
	char	m00[0x10];
};

class fn_0057e9e3_owner
{
public:
	fn_0057e9e3_elem *fn_0057e9e3( unsigned int index );

	char	pad00[4];
	fn_0057e9e3_elem	*m_04;
};

#endif

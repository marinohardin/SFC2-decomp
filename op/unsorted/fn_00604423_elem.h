//	fn_00604423_elem.h: the element of the vector 0x00604423 destroys (unsorted/fn_00604000.cpp).

#ifndef fn_00604423_elem_h
#define fn_00604423_elem_h 1

// HYPOTHESIS: a stand-in of 0xfc bytes with a virtual destructor; by 0x00603a5f, which appends
// them, it is tMetaClientPlayerListPanel::tAddItem, a tClientCharacter and a flag.
class fn_00604423_elem
{
public:
	virtual ~fn_00604423_elem();
	bool operator<( const fn_00604423_elem & other ) const;
	bool operator==( const fn_00604423_elem & other ) const;

	char	pad04[0xf8 - 0x4];
	bool	field_f8;	// 0x00602bc7 tests it
	char	pad_f9[0xfc - 0xf9];
};

#endif // fn_00604423_elem_h

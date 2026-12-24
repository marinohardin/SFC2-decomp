//	fn_0054cacb_elem.h
//
#if !defined( fn_0054cacb_elem_h )
#define fn_0054cacb_elem_h

// HYPOTHESIS: an element of 0x2c bytes with a virtual destructor and an out-of-line copy
// constructor (the _Construct at 0x0054ca35); its class and its owner are not recovered.
class fn_0054cacb_elem
{
public:
	fn_0054cacb_elem( const fn_0054cacb_elem& other );
	virtual ~fn_0054cacb_elem();

	char	pad04[0x28];
};

// The library's _Construct for that element (0x0054ca35, claimed in unsorted/fn_0054C000.cpp).
namespace std { void _Construct( fn_0054cacb_elem* _P, const fn_0054cacb_elem& _V ); }

#endif

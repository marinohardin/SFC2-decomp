//	unsorted/fn_0055dc6c_map.h
//
//	The functions of this class are in unsorted/fn_0055DC6C.cpp.

#if !defined( fn_0055dc6c_map_h )
#define fn_0055dc6c_map_h

// HYPOTHESIS: the assignment of the map whose range erase is 0x0055dca2; the comparison byte is
// at +1 and 0x0055dd16 copies the other tree's nodes.
struct fn_0055dc6c_map
{
	fn_0055dc6c_map& fn_0055dc6c( const fn_0055dc6c_map& other );
	void fn_0055dd16( const fn_0055dc6c_map& other );

	char m_00;
	char m_comp;
};

#endif

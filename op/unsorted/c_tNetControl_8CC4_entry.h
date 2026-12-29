//	c_tNetControl_8CC4_entry.h: the element of tNetControl's vector at +0x8cc4.

#if !defined( c_tNetControl_8CC4_entry_h )
#define c_tNetControl_8CC4_entry_h

// HYPOTHESIS: field_8CC4's 0xc-byte element; 0x0043458a calls its virtual destructor on each.
struct c_tNetControl_8CC4_entry
{
	virtual ~c_tNetControl_8CC4_entry();
	int m_04;
	int m_08;
};

#include <vector>

// The vector's destructor (0x0043458a) is written out in unsorted/tNetControl_00434289.cpp.
template<> std::vector< c_tNetControl_8CC4_entry >::~vector();

#endif // c_tNetControl_8CC4_entry_h

//	fn_005ccd8e_elem.h: the 16-byte element of the vector of 0x005ccd8e, and the destructor of the
//	vector of data handlers, which destroys such elements.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005ccd8e_elem_h
#define fn_005ccd8e_elem_h 1

#include <vector>

namespace nSwitch { class tDataHandler; }
class fn_005cd4b1_tree;

struct fn_005ccd8e_elem
{
	// HYPOTHESIS: the element's destructor and assignment operator.
	void fn_005cce00();
	fn_005ccd8e_elem& fn_005cde70( const fn_005ccd8e_elem& _X );
	// HYPOTHESIS: the element's resize(), as 0x005ccd8e is the outer vector's.
	void fn_005cce33( unsigned int count, const fn_005cd4b1_tree& value );

	char	m_00[16];
};

// HYPOTHESIS: the table names this destructor for a vector of nSwitch::tDataHandler*, but it walks
// 16-byte elements and destroys each with 0x005cce00.
// FUNCTION: STARFLEETOP 0x005ccd5b
template<> inline std::vector<nSwitch::tDataHandler*>::~vector()
{
	fn_005ccd8e_elem* l = (fn_005ccd8e_elem*)_Last;
	for( fn_005ccd8e_elem* p = (fn_005ccd8e_elem*)_First; p != l; p++ )
		p->fn_005cce00();
	operator delete( _First );
	_First = 0, _Last = 0, _End = 0;
}

#endif // fn_005ccd8e_elem_h

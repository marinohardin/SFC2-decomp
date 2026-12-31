//	fn_006d4160_tree.h: the tree of 4-byte values whose iterators 0x006d4160 (std::_Distance) counts.
// Evidence:  calls (original class unknown)

#ifndef fn_006d4160_tree_h
#define fn_006d4160_tree_h 1

#include <set>

// HYPOTHESIS: the tree's value type is not known; a stand-in of its size (0x4 bytes) stands for it.
class fn_006d4160_elem
{
public:
	int	m_0;
	bool operator<( const fn_006d4160_elem & other ) const { return m_0 < other.m_0; }
};

typedef std::set<fn_006d4160_elem>::_Imp fn_006d4160_tree;

// MATCH-ONLY: the library's _Inc (<xtree>) as an inline specialization, so that 0x006d4160 and
// 0x006d1540 expand it; the header's own is defined out of the class and stays a call.
template<> inline void fn_006d4160_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}

// Defined in unsorted/fn_006D4000.cpp.
namespace std
{
template<> void _Distance( set<fn_006d4160_elem>::iterator _F, set<fn_006d4160_elem>::iterator _L, unsigned int& _N, bidirectional_iterator_tag );
}

#endif	// fn_006d4160_tree_h

// Unit:      unsorted/fn_006D4000.cpp
// Functions: 0x006d4050 to 0x006d4ee0, 24 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <set>

// HYPOTHESIS: the _Min of a tree, as 0x00672510: a node starts with its left pointer and has its
// nil flag at +0x15; the node's value type is not known.
// FUNCTION: STARFLEETOP 0x006d4050
char **fn_006d4050(char **node)
{
	while (!(*node)[0x15])
		node = (char **)*node;
	return node;
}

// HYPOTHESIS: the tree's value type is not known; a stand-in of its size (0x4 bytes) stands for it.
class fn_006d4160_elem
{
public:
	int	m_0;
	bool operator<( const fn_006d4160_elem & other ) const { return m_0 < other.m_0; }
};

typedef std::set<fn_006d4160_elem>::_Imp fn_006d4160_tree;

// MATCH-ONLY: the library's _Inc (<xtree>) as an inline specialization, so that the copy below
// expands it; the header's own is defined out of the class and stays a call.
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

// HYPOTHESIS: the library's std::_Distance over the iterators of a tree of 0x4-byte values.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x006d4160
template<> void _Distance( set<fn_006d4160_elem>::iterator _F, set<fn_006d4160_elem>::iterator _L, unsigned int& _N )
{
	for ( ; _F != _L; ++_F )
		++_N;
}
}

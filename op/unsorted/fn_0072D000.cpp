// Unit:      unsorted/fn_0072D000.cpp
// Functions: 0x0072d010 to 0x0072d730, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <set>

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the deleting destructor of an unnamed class; fn_0072d270 is its destructor.
struct fn_0072d150_type
{
	void fn_0072d270();
	fn_0072d150_type *fn_0072d150( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0072d150
fn_0072d150_type *fn_0072d150_type::fn_0072d150( unsigned char flags )
{
	fn_0072d270();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the deleting destructor of an unnamed class; fn_00722c10 is its destructor.
struct fn_0072d210_type
{
	void fn_00722c10();
	fn_0072d210_type *fn_0072d210( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0072d210
fn_0072d210_type *fn_0072d210_type::fn_0072d210( unsigned char flags )
{
	fn_00722c10();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the deleting destructor of an unnamed class; fn_0072a330 is its destructor.
struct fn_0072d230_type
{
	void fn_0072a330();
	fn_0072d230_type *fn_0072d230( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0072d230
fn_0072d230_type *fn_0072d230_type::fn_0072d230( unsigned char flags )
{
	fn_0072a330();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the deleting destructor of an unnamed class; fn_0072a340 is its destructor.
struct fn_0072d250_type
{
	void fn_0072a340();
	fn_0072d250_type *fn_0072d250( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0072d250
fn_0072d250_type *fn_0072d250_type::fn_0072d250( unsigned char flags )
{
	fn_0072a340();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the tree's value type is not known; a stand-in of its size (0x4c bytes) stands for it.
class fn_0072d3b0_elem
{
public:
	int	m_0[19];
	bool operator<( const fn_0072d3b0_elem & other ) const { return m_0[0] < other.m_0[0]; }
};

typedef std::set<fn_0072d3b0_elem>::_Imp fn_0072d3b0_tree;

// MATCH-ONLY: the library's _Inc (<xtree>) as an inline specialization, so that the copy below
// expands it; the header's own is defined out of the class and stays a call.
template<> inline void fn_0072d3b0_tree::iterator::_Inc()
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

// HYPOTHESIS: the library's std::_Distance over the iterators of a tree of 0x4c-byte values.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x0072d3b0
template<> void _Distance( set<fn_0072d3b0_elem>::iterator _F, set<fn_0072d3b0_elem>::iterator _L, unsigned int& _N )
{
	for ( ; _F != _L; ++_F )
		++_N;
}
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0072d460
void fn_0072d460()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0072d470
void fn_0072d470()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0072d480
void fn_0072d480()
{
	atexit(fn_004bd431);
}

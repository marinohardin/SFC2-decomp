// Unit:      unsorted/fn_00698000.cpp
// Functions: 0x00698480 to 0x00698a90, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#define TCONTROL_INLINE_DESTRUCTOR	// MATCH-ONLY: ~tTextEdit has it expanded
#include "unsorted/tTextEdit.h"
#include "unsorted/fn_006868b0.h"
#include <vector>

class tCoopThread;

// MATCH-ONLY: a whole-class specialization that only declares, so that VC6 calls the folded
// _Destroy (0x006dfe40) and emits none of its own; as unsorted/fn_0067aef0_vector.h does.
namespace std
{
template<> class vector< tCoopThread* >
{
protected:
	void _Destroy( tCoopThread** first, tCoopThread** last );
};
}

// MATCH-ONLY: for the protected _Destroy (0x006dfe40), under the element type the symbol table
// knows the folded copy by.
struct fn_006985f0_access : public std::vector< tCoopThread* >
{
	void destroy( void *first, void *last ) { _Destroy( (tCoopThread**)first, (tCoopThread**)last ); }
};

// HYPOTHESIS: the object 0x006985f0 works on is a vector of rectangles, though its callers hand it
// on as a tRect.
// MATCH-ONLY: the library vector's members, written out so that the calls the original makes out of
// line name their targets.
struct fn_006987e0_vector
{
	typedef tRect *iterator;

	fn_006987e0_vector( const std::allocator< tRect > &al = std::allocator< tRect >() )
		: m_allocator( al ), m_first( 0 ), m_last( 0 ), m_end( 0 ) {}
	~fn_006987e0_vector()
	{
		operator delete( m_first );
		m_first = 0, m_last = 0, m_end = 0;
	}
	iterator begin() { return m_first; }
	iterator end() { return m_last; }
	static iterator copy( iterator first, iterator last, iterator dest )
	{
		// HYPOTHESIS: 0x006868b0 is the rectangle's copy; the tree knows it as a constructor.
		for ( ; first != last; ++dest, ++first )
			( (fn_006868b0*)dest )->fn_006868b0::fn_006868b0( first );
		return dest;
	}
	iterator erase( iterator where )
	{
		copy( where + 1, end(), where );
		( (fn_006985f0_access*)this )->destroy( m_last - 1, m_last );
		--m_last;
		return where;
	}
	void fn_006987e0( iterator where, unsigned int n, const tRect &x );
	void push_back( const tRect &x ) { fn_006987e0( end(), 1, x ); }

	std::allocator< tRect > m_allocator;
	iterator m_first;
	iterator m_last;
	iterator m_end;
};

// FUNCTION: STARFLEETOP 0x00698480
tTextEdit::~tTextEdit()
{
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x00698560
void *tTextEdit::scalar_deleting_destructor( unsigned char flags )
{
	this->tTextEdit::~tTextEdit();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// Adds a rectangle to the list, unless one there encloses it; those it encloses go.
// FUNCTION: STARFLEETOP 0x006985f0
void tRect::fn_006985f0( const tRect *r )
{
	fn_006987e0_vector &list = *(fn_006987e0_vector*)this;
	bool add = true;
	tRect rect( *r );
	fn_006987e0_vector unused;

	fn_006987e0_vector::iterator it = list.begin();
	while ( it != list.end() )
	{
		tRect other = *it;
		if ( rect.mIntersects( &other ) )
		{
			if ( rect.mIsEnclosedBy( &other ) )
				goto done;
			if ( it->mIsEnclosedBy( &rect ) )
			{
				if ( add )
				{
					*it = rect;
					add = false;
					++it;
				}
				else
					it = list.erase( it );
				continue;
			}
		}
		++it;
	}
	if ( add )
		list.push_back( rect );
done:
	;
}

// Unit:      unsorted/fn_005CCC03.cpp
// Functions: 0x005ccc03 to 0x005ccf59, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <vector>

#include "unsorted/fn_005cd4b1_tree.h"
#include "unsorted/fn_005ccd56_class.h"

#include "unsorted/fn_005ccd8e_elem.h"
#include "unsorted/fn_005ccea0_vector.h"
#include "unsorted/fn_005cd45b_elem.h"



// The vector of 0x005ccd8e is in unsorted/fn_005ccd8e_vector.h; empty lines keep the line numbers.
#include "unsorted/fn_005ccd8e_vector.h"





















































#include "Common/Thread/Optex.h"
#include "unsorted/fn_005fb14e_tree.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/fn_005B7000.cpp; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; its out-of-line copy (0x004297fa) is claimed in
// unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's release, so
// the compiler knew Leave cannot throw; here that takes the throw().
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

// The find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
typedef std::map< long, float >::_Imp fn_0053aa7a_tree;
template<> fn_0053aa7a_tree::iterator fn_0053aa7a_tree::find( const long& _Kv );

// The constructor of the tree of 0x0055dd78, claimed in unsorted/fn_00533000.cpp (0x00533da0).
template<> fn_0055dd78_tree::_Tree( const fn_0055dd78_less& _Parg, bool _Marg, const std::allocator<int>& _Al );

// HYPOTHESIS: a std::map from an id to a vector of pointers, and 0x005ccea0 is its operator[],
// as 0x005719df is for the database's index.
class fn_005ccea0_object;
struct fn_005ccea0_map : public std::map<long, std::vector<fn_005ccea0_object*> > {
	std::vector<fn_005ccea0_object*>& fn_005ccea0(const long& key);
};

// MATCH-ONLY: an empty element and an empty map with the constructors and destructors the
// original's resize() default arguments call, each by the one symbol it has.
struct fn_005ccc03_elem : public fn_005ccd8e_elem
{
	fn_005ccc03_elem( const std::allocator<int>& _Al = std::allocator<int>() )
		{*(std::allocator<int>*)m_00 = _Al;
		*(char**)( m_00 + 4 ) = 0;
		*(char**)( m_00 + 8 ) = 0;
		*(char**)( m_00 + 12 ) = 0; }
	~fn_005ccc03_elem() { fn_005cce00(); }
};

struct fn_005ccc03_map : public fn_005cd4b1_tree
{
	fn_005ccc03_map()
		{((fn_0055dd78_tree*)this)->fn_0055dd78_tree::_Tree( fn_0055dd78_less(), false, std::allocator<int>() ); }
	~fn_005ccc03_map() { fn_005ccf19(); }
};

// HYPOTHESIS: the owner is unknown; a vector of vectors of maps, guarded by the optex at +0x18.
class fn_005ccc03_owner
{
public:
	std::vector<fn_005ccea0_object*>* fn_005ccc03( unsigned int a1, unsigned char a2, long key, bool create );

	// MATCH-ONLY: the inner vector, as the library's own.
	std::vector<fn_005cd4b1_tree>& fn_Maps( unsigned int i )
		{return *(std::vector<fn_005cd4b1_tree>*)( m_04.begin() + i ); }

	char				pad00[0x4];
	fn_005ccd8e_vector	m_04;
	char				pad14[0x4];
	tOptex				m_18;
};

// HYPOTHESIS: finds the entry of a key in the map of two indices; it is made when create is set.
// FUNCTION: STARFLEETOP 0x005ccc03
std::vector<fn_005ccea0_object*>* fn_005ccc03_owner::fn_005ccc03( unsigned int a1, unsigned char a2, long key, bool create )
{
	tOptex::tGuard guard( &m_18 );
	std::vector<fn_005ccea0_object*>* result = 0;

	if( a1 >= m_04.size() )
	{
		if( !create )
			return result;
		m_04.fn_005ccd8e( a1 + 1, fn_005ccc03_elem() );
	}
	if( a2 >= fn_Maps( a1 ).size() )
	{
		if( !create )
			return 0;
		( m_04.begin() + a1 )->fn_005cce33( a2 + 1, fn_005ccc03_map() );
	}
	if( create )
		result = &( (fn_005ccea0_map&)fn_Maps( a1 )[a2] ).fn_005ccea0( key );
	else
	{
		fn_0053aa7a_tree::iterator it = ( (fn_0053aa7a_tree&)fn_Maps( a1 )[a2] ).find( key );
		if( it == ( (fn_0053aa7a_tree&)fn_Maps( a1 )[a2] ).end() )
			return 0;
		result = (std::vector<fn_005ccea0_object*>*)&( *it ).second;
	}
	return result;
}

// MATCH-ONLY: nothing here destroys such a vector; this makes the unit emit the destructor below.
// Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_tDataHandler_vector( std::vector<nSwitch::tDataHandler*>* v )
{
	typedef std::vector<nSwitch::tDataHandler*> tVector;
	v->~tVector();
}
#pragma inline_depth()

// The destructor of 0x005ccd5b is in unsorted/fn_005ccd8e_elem.h; empty lines keep the line numbers.











// FUNCTION: STARFLEETOP 0x005ccd8e
void fn_005ccd8e_vector::fn_005ccd8e(unsigned int count, const fn_005ccd8e_elem& value)
{
	if( size() < count )
		fn_005ccf59( end(), count - size(), value );
	else if( count < size() )
		fn_005cd17c( begin() + count, end() );
}

// The class is in unsorted/fn_005ccdef_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_005ccdef_owner.h"









// FUNCTION: STARFLEETOP 0x005ccdef
int fn_005ccdef_owner::fn_005ccdef(int a1)
{
	return fn_005cd590(m_8, 1, a1);
}

// HYPOTHESIS: the element is itself a vector, of 0x14-byte objects that 0x005ccd56 destroys.
// MATCH-ONLY: auto_inline off keeps the call in 0x005ccf59, as the original has it.
#pragma auto_inline( off )
// FUNCTION: STARFLEETOP 0x005cce00
void fn_005ccd8e_elem::fn_005cce00()
{
	char*& first = *(char**)( m_00 + 4 );
	char*& last = *(char**)( m_00 + 8 );
	char* l = last;
	for( char* p = first; p != l; p += 0x14 )
		((fn_005ccd56_class*)p)->~fn_005ccd56_class();
	operator delete( first );
	first = 0, last = 0, *(char**)( m_00 + 12 ) = 0;
}
#pragma auto_inline()

// MATCH-ONLY: the library member claimed at 0x005cd208 and 0x005cd45b, by a name of its own: named as the library's, VC6 would emit a second copy here.
struct fn_005cd208_owner
{
	void fn_005cd208( fn_005cd45b_elem* _P, unsigned int _M, const fn_005cd45b_elem& _X );
	fn_005cd45b_elem* fn_005cd45b( fn_005cd45b_elem* first, fn_005cd45b_elem* last );
};

// HYPOTHESIS: the element is a vector of 0x14-byte maps, and this is its resize().
// MATCH-ONLY: auto_inline off keeps the call in 0x005ccc03, as the original has it.
#pragma auto_inline( off )
// FUNCTION: STARFLEETOP 0x005cce33
void fn_005ccd8e_elem::fn_005cce33( unsigned int count, const fn_005cd4b1_tree& value )
{
	std::vector<fn_005cd45b_elem>& v = *(std::vector<fn_005cd45b_elem>*)this;
	if( v.size() < count )
		( (fn_005cd208_owner*)&v )->fn_005cd208( v.end(), count - v.size(), *(const fn_005cd45b_elem*)&value );
	else if( count < v.size() )
		( (fn_005cd208_owner*)&v )->fn_005cd45b( v.begin() + count, v.end() );
}
#pragma auto_inline()

// FUNCTION: STARFLEETOP 0x005ccea0
std::vector<fn_005ccea0_object*>& fn_005ccea0_map::fn_005ccea0(const long& key)
{
	iterator it = insert(value_type(key, std::vector<fn_005ccea0_object*>())).first;
	return (*it).second;
}

// FUNCTION: STARFLEETOP 0x005ccf19
void fn_005cd4b1_tree::fn_005ccf19()
{
	fn_005cd4b1(begin(), end());
	operator delete(m_head);
	m_head = 0, m_size = 0;
	operator delete(m_nil);
	m_nil = 0;
}

// The destructor of the tree value: destroys the vector held after the key.
// MATCH-ONLY: the vector's destructor is called, not expanded, and the member is raw bytes so that
// the value's other users see no vector.
#include "unsorted/fn_005ccf51_value.h"
#pragma inline_depth( 0 )
// FUNCTION: STARFLEETOP 0x005ccf51
fn_005ccf51_value::~fn_005ccf51_value()
{
	typedef std::vector<fn_005ccea0_object*> tVector;
	( (tVector*)m04 )->tVector::~tVector();
}
#pragma inline_depth()

// HYPOTHESIS: the STL vector's insert(_P, _M, _X).
// FUNCTION: STARFLEETOP 0x005ccf59
void fn_005ccd8e_vector::fn_005ccf59( iterator _P, unsigned int _M, const fn_005ccd8e_elem& _X )
{
	if( (unsigned int)(m_end - m_last) < _M )
		{unsigned int _N = size() + (_M < size() ? size() : _M);
		iterator _S = _Allocate( _N, (iterator)0 );
		iterator _Q = _Ucopy( m_first, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, m_last, _Q + _M );
		_Destroy( m_first, m_last );
		operator delete( m_first );
		m_end = _S + _N;
		m_last = _S + size() + _M;
		m_first = _S; }
	else if( (unsigned int)(m_last - _P) < _M )
		{_Ucopy( _P, m_last, _P + _M );
		_Ufill( m_last, _M - (m_last - _P), _X );
		_Fill( _P, m_last, _X );
		m_last += _M; }
	else if( 0 < _M )
		{_Ucopy( m_last - _M, m_last, m_last );
		_Copy_backward( _P, m_last - _M, m_last );
		_Fill( _P, _P + _M, _X );
		m_last += _M; }
}

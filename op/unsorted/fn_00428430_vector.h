//	fn_00428430_vector.h
//
//	MATCH-ONLY: the library's vector of bytes as an explicit specialization whose growing members are
//	declared only. The game kept one copy of each, built for size (0x00428430 and 0x0042b396 the
//	inserts, 0x0053bbc7 reserve). A unit built for speed that calls them would emit larger copies
//	under the same names: the compiler takes the library's in-class bodies even where a member is
//	declared as a specialization. Include it before any other header that names the vector. The
//	members with bodies act as the library's. A unit whose original expands reserve or the range
//	insert defines VECTOR_BYTE_INLINE_RESERVE or _RANGE_INSERT; one that defines clear or _Destroy
//	itself, VECTOR_BYTE_OWN_CLEAR or _OWN_DESTROY. One whose original calls the folded destructor
//	(0x00571a7a) defines VECTOR_BYTE_FOLDED_DESTRUCTOR; the folded constructor (0x006dbb20),
//	VECTOR_BYTE_FOLDED_CONSTRUCTOR, after it has declared the vector that constructor is named for.
#if !defined( fn_00428430_vector_h )
#define fn_00428430_vector_h

#include <vector>
#ifdef VECTOR_BYTE_FOLDED_DESTRUCTOR
#include "unsorted/fn_005717f7_vector.h"
#endif

// The two declarations of DataStoreBuffer.h are members of this class.
#define DATASTORE_INLINE_BUFFER_INSERT
#define DATASTORE_NO_VECTOR_COPY

namespace std
{

template<> class vector< unsigned char, allocator< unsigned char > >
{
public:
	typedef allocator< unsigned char > _A;
	typedef unsigned char _Ty;
	typedef vector< _Ty, _A > _Myt;
	typedef _A allocator_type;
	typedef _A::size_type size_type;
	typedef _A::difference_type difference_type;
	typedef _A::reference reference;
	typedef _A::const_reference const_reference;
	typedef _A::value_type value_type;
	typedef _A::pointer iterator;
	typedef _A::const_pointer const_iterator;

#ifdef VECTOR_BYTE_FOLDED_CONSTRUCTOR	// MATCH-ONLY: the linker folded it with the vector of 16-bit words' one
	explicit vector( const _A& _Al = _A() )
	{
		typedef vector< unsigned short, std::allocator< unsigned short > > _Words;
		( (_Words*)this )->_Words::vector( (const std::allocator< unsigned short >&)_Al );
	}
#else
	explicit vector( const _A& _Al = _A() ) : allocator( _Al ), _First( 0 ), _Last( 0 ), _End( 0 ) {}
#endif
	vector( const _Myt& _X );
#ifdef VECTOR_BYTE_FOLDED_DESTRUCTOR	// MATCH-ONLY: the linker folded it with the one claimed on fn_005717f7_vector
	~vector() { ( (fn_005717f7_vector*)this )->fn_005717f7_vector::~fn_005717f7_vector(); }
#else
	~vector()
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = 0, _Last = 0, _End = 0;
	}
#endif

#ifdef VECTOR_BYTE_INLINE_ASSIGN	// MATCH-ONLY: set by the unit whose 0x00715500 expands the assignment
	// _Destroy_elements is the library's _Destroy: that unit's own _Destroy names a folded copy.
	void _Destroy_elements( iterator _F, iterator _L )
	{
		for( ; _F != _L; ++_F )
			allocator.destroy( _F );
	}
	_Myt& operator=( const _Myt& _X )
	{
		if( this == &_X )
			;
		else if( _X.size() <= size() )
		{
			iterator _S = copy( _X.begin(), _X.end(), begin() );
			_Destroy_elements( _S, _Last );
			_Last = _First + _X.size();
		}
		else if( _X.size() <= capacity() )
		{
			const_iterator _S = _X.begin() + size();
			copy( _X.begin(), _S, begin() );
			_Ucopy( _S, _X.end(), _Last );
			_Last = _First + _X.size();
		}
		else
		{
			_Destroy_elements( _First, _Last );
			allocator.deallocate( _First, _End - _First );
			_First = allocator.allocate( _X.size(), (void *)0 );
			_Last = _Ucopy( _X.begin(), _X.end(), _First );
			_End = _Last;
		}
		return ( *this );
	}
#endif

	size_type capacity() const { return ( _First == 0 ? 0 : _End - _First ); }
#ifdef VECTOR_BYTE_INLINE_RESERVE
	void reserve( size_type _N )
	{
		if( capacity() < _N )
		{
			iterator _S = allocator.allocate( _N, (void *)0 );
			_Ucopy( _First, _Last, _S );
			_Destroy( _First, _Last );
			allocator.deallocate( _First, _End - _First );
			_End = _S + _N;
			_Last = _S + size();
			_First = _S;
		}
	}
#else
	void reserve( size_type _N );
#endif
	void insert( iterator _P, size_type _M, const _Ty& _X );
#ifdef VECTOR_BYTE_INLINE_RANGE_INSERT
	void insert( iterator _P, const_iterator _F, const_iterator _L )
	{
		size_type _M = 0;
		_Distance( _F, _L, _M );
		if( _End - _Last < _M )
		{
			size_type _N = size() + ( _M < size() ? size() : _M );
			iterator _S = allocator.allocate( _N, (void *)0 );
			iterator _Q = _Ucopy( _First, _P, _S );
			_Q = _Ucopy( _F, _L, _Q );
			_Ucopy( _P, _Last, _Q );
			_Destroy( _First, _Last );
			allocator.deallocate( _First, _End - _First );
			_End = _S + _N;
			_Last = _S + size() + _M;
			_First = _S;
		}
		else if( _Last - _P < _M )
		{
			_Ucopy( _P, _Last, _P + _M );
			_Ucopy( _F + ( _Last - _P ), _L, _Last );
			copy( _F, _F + ( _Last - _P ), _P );
			_Last += _M;
		}
		else if( 0 < _M )
		{
			_Ucopy( _Last - _M, _Last, _Last );
			copy_backward( _P, _Last - _M, _Last );
			copy( _F, _L, _P );
			_Last += _M;
		}
	}
#else
	void insert( iterator _P, const_iterator _F, const_iterator _L );
#endif

#ifndef VECTOR_BYTE_OUT_OF_LINE_INSERT_ONE	// MATCH-ONLY: set by a unit whose original calls 0x0071e600
	iterator insert( iterator _P, const _Ty& _X = _Ty() )
	{
		size_type _O = _P - begin();
		insert( _P, 1, _X );
		return ( begin() + _O );
	}
#else
	iterator insert( iterator _P, const _Ty& _X = _Ty() );
#endif

	iterator begin() { return ( _First ); }
	const_iterator begin() const { return ( (const_iterator)_First ); }
	iterator end() { return ( _Last ); }
	const_iterator end() const { return ( (const_iterator)_Last ); }
	size_type size() const { return ( _First == 0 ? 0 : _Last - _First ); }
	bool empty() const { return ( size() == 0 ); }
	const_reference operator[]( size_type _P ) const { return ( *( begin() + _P ) ); }
	reference operator[]( size_type _P ) { return ( *( begin() + _P ) ); }
	void push_back( const _Ty& _X ) { insert( end(), _X ); }

	iterator erase( iterator _F, iterator _L )
	{
		iterator _S = copy( _L, end(), _F );
		_Destroy( _S, end() );
		_Last = _S;
		return ( _F );
	}
#ifndef VECTOR_BYTE_OWN_CLEAR
	void clear() { erase( begin(), end() ); }
#else
	void clear();
#endif

protected:
#ifndef VECTOR_BYTE_OWN_DESTROY
	void _Destroy( iterator _F, iterator _L )
	{
		for( ; _F != _L; ++_F )
			allocator.destroy( _F );
	}
#else
	void _Destroy( iterator _F, iterator _L );
#endif

	iterator _Ucopy( const_iterator _F, const_iterator _L, iterator _P )
	{
		for( ; _F != _L; ++_P, ++_F )
			allocator.construct( _P, *_F );
		return ( _P );
	}

	_A allocator;
	iterator _First, _Last, _End;
};

}

#endif

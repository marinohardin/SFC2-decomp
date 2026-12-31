//	fn_00757310_vector.h: the vector of directories as tFile::mInit (STARFLEETOP 0x00757310) uses it.

#ifndef fn_00757310_vector_h
#define fn_00757310_vector_h 1

#include <vector>
#include "Tiger/tgfsys.h"

// MATCH-ONLY: a whole-class specialization that declares the members mInit calls out of line: the
// destructor (0x00671eb0, folded), the assignment (0x00759660), erase (0x00759860) and the two
// inserts (0x00759930, 0x00759b00). VC6 otherwise expands erase and the destructor in mInit.
namespace std
{
template<> class vector< tDir >
{
public:
	typedef allocator< tDir > _A;
	typedef tDir* iterator;
	typedef const tDir* const_iterator;
	explicit vector( const _A& _Al = _A() ): _Alloc( _Al ), _First( 0 ), _Last( 0 ), _End( 0 ) {}
	~vector();
	vector& operator=( const vector& _X );
	iterator begin() { return _First; }
	iterator end() { return _Last; }
	iterator insert( iterator _P, const tDir& _X );
	void insert( iterator _P, unsigned int _M, const tDir& _X );
	iterator erase( iterator _P );
	void push_back( const tDir& _X ) { insert( end(), 1, _X ); }
#ifdef FN_00757310_VECTOR_ASSIGN
	// MATCH-ONLY: the library's inline members, for the unit that defines the assignment alone.
	const_iterator begin() const { return _First; }
	const_iterator end() const { return _Last; }
	size_t size() const { return _First == 0 ? 0 : _Last - _First; }
	size_t capacity() const { return _First == 0 ? 0 : _End - _First; }
protected:
	void _Destroy( iterator _F, iterator _L )
	{
		for( ; _F != _L; ++_F )
			_Alloc.destroy( _F );
	}
	iterator _Ucopy( const_iterator _F, const_iterator _L, iterator _P )
	{
		for( ; _F != _L; ++_P, ++_F )
			_Alloc.construct( _P, *_F );
		return _P;
	}
#endif
protected:
	_A _Alloc;
	iterator _First, _Last, _End;
};
}

#endif	// fn_00757310_vector_h

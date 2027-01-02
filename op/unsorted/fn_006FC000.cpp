// Unit:      unsorted/fn_006FC000.cpp
// Functions: 0x006fcc80 to 0x006fcfb0, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// MATCH-ONLY: _Xran calls the game's copies of these members of basic_string; none is emitted here.
#define OUT_OF_RANGE_VFTABLE_BY_ADDRESS	// MATCH-ONLY: see unsorted/logic_error.h
#define XSTRING_OUT_OF_LINE_ASSIGN	// 0x00403b49
#define XSTRING_OUT_OF_LINE_COPY_BUFFER
#define XSTRING_OUT_OF_LINE_DESTRUCTOR	// 0x005f762d
#define XSTRING_OUT_OF_LINE_GROW	// 0x00403dae
#define XSTRING_OUT_OF_LINE_TIDY	// 0x005da20a
#include "unsorted/fn_006fcc80_string.h"	// MATCH-ONLY: the copy constructor that _Xran expands
#define LOGIC_ERROR_COPIES_DECLARED	// MATCH-ONLY: the exceptions' copy constructors are called, never emitted here
#include "unsorted/logic_error.h"	// MATCH-ONLY: the exception classes' other members are called, never emitted here
#include <string>







#define DYNAMIC_ALLOCATOR_PUBLIC_INFO	// MATCH-ONLY: the list's element type is private to tDynamicAllocator
#include "unsorted/fn_006fcc80_vector.h"

// The library's vector::_Xran and vector::insert( iterator, size_type, const T& ) of the allocator list.
// MATCH-ONLY: written as specializations so their bodies sit in this unit.
// FUNCTION: STARFLEETOP 0x006fcc80
template<> void std::vector< tDynamicAllocator::tAllocatorInfo >::_Xran() const
{
	throw std::out_of_range( "invalid vector<T> subscript" );
}

// FUNCTION: STARFLEETOP 0x006fcd60
template<> void std::vector< tDynamicAllocator::tAllocatorInfo >::insert( iterator _P, size_type _M, const tDynamicAllocator::tAllocatorInfo& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; the two specializations above are inline, and this makes VC6 emit them.
void fn_emit_006fcc80( std::vector< tDynamicAllocator::tAllocatorInfo >* list, const tDynamicAllocator::tAllocatorInfo& value )
{
	void (std::vector< tDynamicAllocator::tAllocatorInfo >::*insert)( tDynamicAllocator::tAllocatorInfo*, unsigned int, const tDynamicAllocator::tAllocatorInfo& ) = &std::vector< tDynamicAllocator::tAllocatorInfo >::insert;
	(list->*insert)( list->end(), 1, value );
	list->at( 0 );
}

// The deleting destructor of tCleanupGlobalPointer<tDynamicAllocator>.
// ~tCleanupGlobalPointer is expanded in it, so no source line leads to it.
// FUNCTION: STARFLEETOP 0x006fcfb0 ??_G?$tCleanupGlobalPointer@VtDynamicAllocator@@@@UAEPAXI@Z

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCleanupGlobalPointer< tDynamicAllocator >;

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x006fd020
void fn_006fd020()
{
	atexit( fn_004bd431 );
}

//	fn_00571e33_insert.h: the body of the library's vector::insert(iterator, size_type, const T&)
//	(as 0x00571e33), written once for the copies with other element types. A unit declares
//	fn_00571e33_construct and fn_00571e33_assign for its element before it includes this.

#ifndef fn_00571e33_insert_h
#define fn_00571e33_insert_h 1

// MATCH-ONLY: the allocator's clamp, inlined by the original
template<class T> inline T* fn_00571e33_new( int n, T* )
{
	if( n < 0 )
		n = 0;
	return (T*)::operator new( (unsigned int)n * sizeof( T ) );
}

// MATCH-ONLY: the library's uninitialized copy, inlined by the original
template<class T> inline T* fn_00571e33_uninit_copy( T* f, T* l, T* d )
{
	for( ; f != l; ++d, ++f )
		fn_00571e33_construct( d, *f );
	return d;
}

// MATCH-ONLY: the library's uninitialized fill, inlined by the original
template<class T> inline void fn_00571e33_uninit_fill( T* f, unsigned int n, const T& x )
{
	for( ; n > 0; --n, ++f )
		fn_00571e33_construct( f, x );
}

// MATCH-ONLY: the library's fill, inlined by the original
template<class T> inline void fn_00571e33_assign_fill( T* f, T* l, const T& x )
{
	for( ; f != l; ++f )
		fn_00571e33_assign( f, x );
}

// MATCH-ONLY: the library's destroy loop, inlined by the original
template<class T> inline void fn_00571e33_destroy_range( T* f, T* l )
{
	for( ; f != l; ++f )
		f->~T();
}

// MATCH-ONLY: the library's copy_backward, inlined by the original
template<class T> inline void fn_00571e33_assign_backward( T* f, T* l, T* d )
{
	while( f != l )
		fn_00571e33_assign( --d, *--l );
}

// MATCH-ONLY: a macro, so that each copy is a member of its own class.
#define FN_00571E33_INSERT_BODY( T, FIRST, LAST, LIMIT, SIZE, POS, M, X ) \
	T* oldLast = LAST; \
	if( (unsigned int)( LIMIT - oldLast ) < M ) \
	{ \
		unsigned int grow = ( FIRST != 0 && M < SIZE ) ? SIZE : M; \
		unsigned int cnt = grow + SIZE; \
		T* s = fn_00571e33_new( cnt, (T*)0 ); \
		T* q = fn_00571e33_uninit_copy( FIRST, POS, s ); \
		fn_00571e33_uninit_fill( q, M, X ); \
		fn_00571e33_uninit_copy( POS, LAST, q + M ); \
		fn_00571e33_destroy_range( FIRST, LAST ); \
		::operator delete( FIRST ); \
		LIMIT = s + cnt; \
		LAST = s + SIZE + M; \
		FIRST = s; \
	} \
	else if( (unsigned int)( LAST - POS ) < M ) \
	{ \
		fn_00571e33_uninit_copy( POS, LAST, POS + M ); \
		fn_00571e33_uninit_fill( LAST, M - ( LAST - POS ), X ); \
		fn_00571e33_assign_fill( POS, LAST, X ); \
		LAST = LAST + M; \
	} \
	else if( 0 < M ) \
	{ \
		fn_00571e33_uninit_copy( LAST - M, LAST, LAST ); \
		fn_00571e33_assign_backward( POS, LAST - M, LAST ); \
		fn_00571e33_assign_fill( POS, POS + M, X ); \
		LAST = LAST + M; \
	}

#endif

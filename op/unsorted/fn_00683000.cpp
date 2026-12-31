// Unit:      unsorted/fn_00683000.cpp
// Functions: 0x00683120 to 0x00683ef0, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006353f0_tree.h"
#include "unsorted/fn_00684500_Tree.h"
#include "Tiger/tStream.h"
#include "unsorted/c_00678500_assign.h"

void fn_00676a00( unsigned short* p );

// MATCH-ONLY: the library tree's members that the original calls out of line, by the names their
// addresses have; declared as specializations, so that VC6 calls them and emits no copy of them.
typedef std::map< char, long >::_Imp fn_00613b70_tree;
template<> void fn_00613b70_tree::_Lrotate( _Nodeptr _X );	// 0x00613b70
template<> void fn_00613b70_tree::_Rrotate( _Nodeptr _X );	// 0x006d3d60
template<> void fn_00684120_tree::iterator::_Dec();	// 0x006847e0
template<> fn_006373b0_tree::_Nodeptr fn_006373b0_tree::_Buynode( _Nodeptr _Parg, char _Carg );	// 0x006373b0
template<> fn_006373b0_tree::iterator fn_006373b0_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );	// 0x00682ed0
template<> fn_006373b0_tree::iterator fn_006373b0_tree::insert( iterator _P, const value_type& _V );	// 0x00683590
template<> fn_006373b0_tree::_Nodeptr fn_006373b0_tree::_Lbound( const tString& _Kv ) const;	// 0x00684790

class fn_00683e20_tree;
extern fn_00683e20_tree* g_00c69304;

class tVisObject;
typedef tVisObject *(*fn_00683b30_factory)();

// HYPOTHESIS: the object at 0x00c69304 is the map of the control factories by name.
typedef std::map< tString, fn_00683b30_factory, less_ss > fn_00683b30_map;
// MATCH-ONLY: the same map by the name of the _Buynode (0x006373b0) and the _Lbound (0x00684790)
// that the original shares between its maps.
typedef std::map< tString, int, less_ss > fn_00683b30_shared;

// MATCH-ONLY: declared as specializations, so that VC6 calls them and emits no copy of them.
template<> fn_00683b30_map::_Imp::_Pairib fn_00683b30_map::_Imp::insert( const value_type& _V );	// 0x00683ef0
template<> fn_00683b30_map::_Imp::iterator fn_00683b30_map::_Imp::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );	// 0x00684540
namespace std
{
template<> void _Construct( std::pair< const tString, fn_00683b30_factory >* _P, const std::pair< const tString, fn_00683b30_factory >& _V );	// 0x00684890
}

// Files a control factory under a name; false when the name is taken.
// MATCH-ONLY: defined here, not in address order: as the first function of the file VC6 writes its
// epilogue out twice, as in the original, and further down it shares one. The tree is made without
// the map around it, so that its _Init is expanded.
// HYPOTHESIS: 99.96%; every byte agrees and only the name of the insert at 0x00683ef0 differs. The
// symbol table names it as the insert of the map of ints, the name 0x00627750 calls 0x00627a80 by.
// FUNCTION: STARFLEETOP 0x00683b30
bool fn_00683b30( const char *name, fn_00683b30_factory factory )
{
	if ( !g_00c69304 )
		g_00c69304 = (fn_00683e20_tree*)new fn_006373b0_tree( less_ss() );
	fn_00683b30_shared::iterator it;
	{
		tString key( name );
		it = ( (fn_00683b30_shared*)g_00c69304 )->find( key );
	}
	if ( it != ( (fn_00683b30_shared*)g_00c69304 )->end() )
		return false;
	tString key( name );
	( *(fn_00683b30_map*)g_00c69304 )[ key ] = factory;
	return true;
}

// HYPOTHESIS: the original expands a 2-byte and a 4-byte swap here, the latter the body of
// 0x00676a00; their names are not known.
inline unsigned short fn_00683120_swap2( unsigned short v )
{
	return (unsigned short)( ( v >> 8 ) | ( v << 8 ) );
}

inline void fn_00683120_swap4( unsigned short* p )
{
	unsigned short hi = fn_00683120_swap2( p[1] );
	unsigned short lo = fn_00683120_swap2( p[0] );
	p[0] = hi;
	p[1] = lo;
}

// HYPOTHESIS: the writer of the count, which swaps a copy of the value.
inline tStream& fn_00683120_writeCount( tStream& s, unsigned long count )
{
	unsigned long out = count;
	if ( s.fSwap )
		fn_00683120_swap4( (unsigned short*)&out );
	return s.fn_slot3( &out, 4 );
}

// HYPOTHESIS: the writer of a 4-byte value; its name is not known.
inline tStream& fn_00683120_write( tStream& s, int value )
{
	if ( s.fSwap )
		fn_00683120_swap4( (unsigned short*)&value );
	return s.fn_slot3( &value, 4 );
}

// Writes the map at +0x10 of c_00678500: the count, then each name and its value.
// FUNCTION: STARFLEETOP 0x00683120
tStream& fn_00683120( tStream& s, c_00678500_members::tree& map )
{
	fn_00683120_writeCount( s, map.m_size );
	for ( fn_00678ea0_tree::iterator it = map.begin(); it != map.end(); it.fn_00684840() )
	{
		tString name( it.m_node->value.first );
		fn_00683120_write( s << name, it.m_node->value.second );
	}
	return s;
}

// HYPOTHESIS: the original expands the read of a 4-byte value here; its name is not known.
inline tStream& fn_00683230_read( tStream& s, int& value )
{
	s.fn_slot2( &value, 4 );
	if ( s.fSwap )
		fn_00683120_swap4( (unsigned short*)&value );
	return s;
}

// HYPOTHESIS: the reader of an entry's value, which calls the swap that the count's read expands.
inline tStream& fn_00683230_readValue( tStream& s, int& value )
{
	s.fn_slot2( &value, 4 );
	if ( s.fSwap )
		fn_00676a00( (unsigned short*)&value );
	return s;
}

// HYPOTHESIS: the 0x30-byte entry of c_00678500's vector: a name and two numbers, both 0 at first.
struct fn_00683230_entry
{
	fn_00683230_entry() { m_28 = 0; m_2c = 0; }

	tString	m_name;
	int	m_28;
	int	m_2c;
};

// MATCH-ONLY: the library vector's members, written out so that the calls the original makes out of
// line name their targets.
struct fn_00683230_vector
{
	typedef fn_00683230_entry* iterator;

	iterator begin() { return m_first; }
	iterator end() { return m_last; }
	unsigned int capacity() const { return m_first == 0 ? 0 : m_end - m_first; }
	unsigned int size() { return ( (fn_00679140_vector*)this )->fn_00679170(); }
	// MATCH-ONLY: the same size(), for 0x00683800, which expands it.
	unsigned int sizeInline() const { return m_first == 0 ? 0 : m_last - m_first; }
	// MATCH-ONLY: __forceinline, since VC6 calls one of these two here where the original expands both.
	static __forceinline iterator copy( iterator first, iterator last, iterator dest )
	{
		for( ; first != last; ++dest, ++first )
			( (fn_0067c580_Record*)dest )->fn_0067c580( *(const fn_0067c580_Record*)first );
		return dest;
	}
	static __forceinline void destroyRange( iterator first, iterator last )
	{
		for( ; first != last; ++first )
			fn_006848e0_destroy3( (fn_00684120_tree::value_type*)first );
	}
	// MATCH-ONLY: the level that puts this loop as deep as the one in erase, so that both call the
	// entry's deleting destructor (0x006848e0; see c_00678500_assign.h).
	__forceinline void destroyAll() { destroyRange( m_first, m_last ); }
	iterator erase( iterator first, iterator last )
	{
		iterator s = copy( last, end(), first );
		destroyRange( s, end() );
		m_last = s;
		return first;
	}
	void clear() { erase( begin(), end() ); }
	static iterator allocate( int n )
	{
		if( n < 0 )
			n = 0;
		return (iterator)operator new( n * sizeof( fn_00683230_entry ) );
	}
	// The library allocator's form, whose unused count reserve needs for its registers.
	static void deallocate( iterator p, unsigned int ) { operator delete( p ); }
	void reserve( unsigned int n )
	{
		if( capacity() < n )
		{
			iterator s = allocate( n );
			( (fn_006791d0_vector*)this )->fn_006791d0( (fn_006791d0_vector::entry*)m_first,
				(fn_006791d0_vector::entry*)m_last, (fn_006791d0_vector::entry*)s );
			destroyAll();
			deallocate( m_first, m_end - m_first );
			m_end = s + n;
			m_last = s + size();
			m_first = s;
		}
	}
	// HYPOTHESIS: the library's insert( where, count, value ).
	void fn_00683800( iterator where, unsigned int n, const fn_00683230_entry& x );
	void push_back( const fn_00683230_entry& x ) { fn_00683800( end(), 1, x ); }

	char	m_allocator;
	iterator	m_first;
	iterator	m_last;
	iterator	m_end;
};

// Reads the vector at the start of c_00678500: the count, then each name and its value.
// FUNCTION: STARFLEETOP 0x00683230
tStream& fn_00683230( tStream& s, c_00678500_members::vector& entries )
{
	fn_00683230_vector& v = (fn_00683230_vector&)entries;
	int count;
	fn_00683230_read( s, count );
	v.clear();
	v.reserve( count );
	fn_00683230_entry entry;
	for ( int i = 0; i < count; i++ )
	{
		fn_00683230_readValue( s >> entry.m_name, entry.m_28 );
		v.push_back( entry );
	}
	return s;
}

// Reads the map at +0x10 of c_00678500: the count, then each name and its value, each entry
// inserted next to the one before it.
// FUNCTION: STARFLEETOP 0x00683400
tStream& fn_00683400( tStream& s, c_00678500_members::tree& map )
{
	unsigned int count;
	fn_00683230_read( s, (int&)count );
	map.erase( map.begin(), map.end() );
	// MATCH-ONLY: the map by the library's type, whose insert is 0x00683590.
	typedef std::map< tString, int, less_ss > named_map;
	named_map& named = (named_map&)map;
	named_map::iterator it = named.begin();
	for ( unsigned int i = 0; i < count; i++ )
	{
		tString name;
		int value;
		fn_00683230_read( s >> name, value );
		it = named.insert( it, named_map::value_type( name, value ) );
	}
	return s;
}

// MATCH-ONLY: reaches the protected rotations that the original shares between its trees.
struct fn_00683590_rotate : public fn_00613b70_tree
{
	void	left( void* node ) { _Lrotate( (_Nodeptr)node ); }
	void	right( void* node ) { _Rrotate( (_Nodeptr)node ); }
};

// MATCH-ONLY: the library's _Insert, which the original expands once in 0x00683590 and calls
// (0x00682ed0) elsewhere in it.
struct fn_00683590_access : public fn_006373b0_tree
{
	void	rotateLeft( _Nodeptr _X ) { ( (fn_00683590_rotate*)this )->left( _X ); }
	void	rotateRight( _Nodeptr _X ) { ( (fn_00683590_rotate*)this )->right( _X ); }
	// The last argument only gives the pair whose _Construct the map has a copy of.
	template<class _Pair> iterator	insertNode( _Nodeptr _X, _Nodeptr _Y, const value_type& _V, const _Pair* )
	{
		_Nodeptr _Z = _Buynode( _Y, _Red );
		_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
		std::_Construct( (_Pair*)&_Value( _Z ), *(const _Pair*)&_V );
		++_Size;
		if ( _Y == _Head || _X != _Nil || key_compare( _V.first, _Key( _Y ) ) )
		{
			_Left( _Y ) = _Z;
			if ( _Y == _Head )
			{
				_Root() = _Z;
				_Rmost() = _Z;
			}
			else if ( _Y == _Lmost() )
				_Lmost() = _Z;
		}
		else
		{
			_Right( _Y ) = _Z;
			if ( _Y == _Rmost() )
				_Rmost() = _Z;
		}
		for ( _X = _Z; _X != _Root() && _Color( _Parent( _X ) ) == _Red; )
			if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
			{
				_Y = _Right( _Parent( _Parent( _X ) ) );
				if ( _Color( _Y ) == _Red )
				{
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Y ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					_X = _Parent( _Parent( _X ) );
				}
				else
				{
					if ( _X == _Right( _Parent( _X ) ) )
					{
						_X = _Parent( _X );
						rotateLeft( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					rotateRight( _Parent( _Parent( _X ) ) );
				}
			}
			else
			{
				_Y = _Left( _Parent( _Parent( _X ) ) );
				if ( _Color( _Y ) == _Red )
				{
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Y ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					_X = _Parent( _Parent( _X ) );
				}
				else
				{
					if ( _X == _Left( _Parent( _X ) ) )
					{
						_X = _Parent( _X );
						rotateRight( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					rotateLeft( _Parent( _Parent( _X ) ) );
				}
			}
		_Color( _Root() ) = _Black;
		return ( iterator( _Z ) );
	}
};

// MATCH-ONLY: the plain insert that 0x00683590 calls, by its address.
struct fn_00683590_insert : public fn_006373b0_tree
{
	_Pairib	fn_00682c10( const value_type& _V );
};

// The library's insert next to a given place, for the map of names and values.
// HYPOTHESIS: 99.98%; every byte agrees and only the name of the insert at 0x00682c10 differs. The
// symbol table names it as the insert of the map of ints, the name 0x00627750 calls 0x00627a80 by.
// MATCH-ONLY: written as a specialization: it hands _Insert the head where op/xtree has other nodes,
// and leaves the empty tree to the plain insert.
// FUNCTION: STARFLEETOP 0x00683590
template<> fn_006373b0_tree::iterator fn_006373b0_tree::insert( iterator _P, const value_type& _V )
{
	if ( size() == 0 )
		;
	else if ( _P == begin() )
	{
		if ( key_compare( _Kfn()( _V ), _Key( _P._Mynode() ) ) )
			return ( ( (fn_00683590_access*)this )->insertNode( _Head, _P._Mynode(), _V, (const value_type*)0 ) );
	}
	else if ( _P == end() )
	{
		if ( key_compare( _Key( _Rmost() ), _Kfn()( _V ) ) )
			return ( _Insert( _Nil, _Rmost(), _V ) );
	}
	else
	{
		iterator _S = _P;
		( (fn_00684120_tree::iterator&)_S )._Dec();
		if ( key_compare( _Key( _S._Mynode() ), _Kfn()( _V ) )
			&& key_compare( _Kfn()( _V ), _Key( _P._Mynode() ) ) )
		{
			if ( _Right( _S._Mynode() ) == _Nil )
				return ( _Insert( _Nil, _S._Mynode(), _V ) );
			else
				return ( _Insert( _Head, _P._Mynode(), _V ) );
		}
	}
	return ( ( (fn_00683590_insert*)this )->fn_00682c10( _V ).first );
}

// The library's _Construct of the vector's entry.
void fn_0067c460( fn_006791d0_vector::entry* dest, fn_006791d0_vector::entry* src );

// MATCH-ONLY: the library's _Ucopy, _Ufill, _Destroy, fill and copy_backward, which the original
// expands in 0x00683800, written out so that the calls it makes out of line name their targets.
static inline fn_00683230_entry* fn_00683800_ucopy( const fn_00683230_entry* first, const fn_00683230_entry* last, fn_00683230_entry* dest )
{
	for ( ; first != last; ++dest, ++first )
		fn_0067c460( (fn_006791d0_vector::entry*)dest, (fn_006791d0_vector::entry*)first );
	return dest;
}

static inline void fn_00683800_ufill( fn_00683230_entry* first, unsigned int n, const fn_00683230_entry& x )
{
	for ( ; 0 < n; --n, ++first )
		fn_0067c460( (fn_006791d0_vector::entry*)first, (fn_006791d0_vector::entry*)&x );
}

static inline void fn_00683800_destroy( fn_00683230_entry* first, fn_00683230_entry* last )
{
	// The entry's destructor is folded with this pair's (0x006358d0).
	for ( ; first != last; ++first )
		( (std::pair< const tString, int >*)first )->~pair();
}

static inline void fn_00683800_fill( fn_00683230_entry* first, fn_00683230_entry* last, const fn_00683230_entry& x )
{
	for ( ; first != last; ++first )
		*first = x;
}

static inline void fn_00683800_copy_backward( fn_00683230_entry* first, fn_00683230_entry* last, fn_00683230_entry* dest )
{
	while ( first != last )
		*--dest = *--last;
}

// The library's insert of a count of entries (<vector>).
// FUNCTION: STARFLEETOP 0x00683800
void fn_00683230_vector::fn_00683800( iterator where, unsigned int n, const fn_00683230_entry& x )
{
	if ( m_end - m_last < n )
	{
		unsigned int count = sizeInline() + ( n < sizeInline() ? sizeInline() : n );
		iterator s = allocate( count );
		iterator q = fn_00683800_ucopy( m_first, where, s );
		fn_00683800_ufill( q, n, x );
		fn_00683800_ucopy( where, m_last, q + n );
		fn_00683800_destroy( m_first, m_last );
		deallocate( m_first, m_end - m_first );
		m_end = s + count;
		m_last = s + sizeInline() + n;
		m_first = s;
	}
	else if ( m_last - where < n )
	{
		fn_00683800_ucopy( where, m_last, where + n );
		fn_00683800_ufill( m_last, n - ( m_last - where ), x );
		fn_00683800_fill( where, m_last, x );
		m_last += n;
	}
	else if ( 0 < n )
	{
		fn_00683800_ucopy( m_last - n, m_last, m_last );
		fn_00683800_copy_backward( where, m_last - n, m_last );
		fn_00683800_fill( where, where + n, x );
		m_last += n;
	}
}

// HYPOTHESIS: a library tree with the erase and _Inc of the map of request queues; its _Erase is
// 0x00684500, and its value's deleting destructor the one that map's values fold with.
class fn_00683e20_tree : public fn_00684120_tree
{
public:
	void	fn_00683e20();

	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			((fn_00684500_Tree *)this)->fn_00684500( (fn_00684500_Node *)_Right( next ) );
			next = _Left( next );
			std::_Destroy( &_Value( root ) );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase, which ends in the begin() the original shares
	// between its trees (0x006dc5c0).
	fn_006dc5c0_tree::iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				erase( first++ );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	// MATCH-ONLY: the library's ~_Tree.
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

extern fn_00683e20_tree* g_00c69304;

extern "C" int atexit( void (*func)( void ) );
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global that is not identified; its initializer and its
// destructor are empty, both folded into 0x004bd431.
// FUNCTION: STARFLEETOP 0x00683b20
void fn_00683b20()
{
	atexit( fn_004bd431 );
}

// The control factory filed under a name, or 0.
// FUNCTION: STARFLEETOP 0x00683d00
fn_00683b30_factory fn_00683d00( const char *name )
{
	if ( !g_00c69304 )
		return 0;
	fn_00683b30_shared::iterator it;
	{
		tString key( name );
		it = ( (fn_00683b30_shared*)g_00c69304 )->find( key );
	}
	if ( it == ( (fn_00683b30_shared*)g_00c69304 )->end() )
		return 0;
	return (fn_00683b30_factory)(*it).second;
}

// Makes the object of a class name through its factory, or 0.
// FUNCTION: STARFLEETOP 0x00683dd0
tVisObject *fn_00683dd0( const char *name )
{
	fn_00683b30_factory factory = fn_00683d00( name );
	if ( factory )
		return factory();
	return 0;
}

// FUNCTION: STARFLEETOP 0x00683df0
void fn_00683df0()
{
	fn_00683e20_tree* tree = g_00c69304;
	if ( tree )
	{
		tree->fn_00683e20();
		operator delete( tree );
		g_00c69304 = 0;
	}
}

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x00683e20
void fn_00683e20_tree::fn_00683e20()
{
	destroy();
}

// The library's insert of the control factories' map, with the first _Insert expanded.
// MATCH-ONLY: written as a specialization, so that the members the original shares between its trees
// are called by the names their addresses have; its own _Insert is 0x00684540.
// FUNCTION: STARFLEETOP 0x00683ef0
template<> fn_00683b30_map::_Imp::_Pairib fn_00683b30_map::_Imp::insert( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( _Multi )
		return ( _Pairib( *(iterator*)&( (fn_00683590_access*)this )->insertNode( (fn_00683590_access::_Nodeptr)_X, (fn_00683590_access::_Nodeptr)_Y, *(const fn_00683590_access::value_type*)&_V, (const value_type*)0 ), true ) );
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	else
		( (fn_00684120_tree::iterator&)_P )._Dec();
	if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

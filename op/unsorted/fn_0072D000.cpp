// Unit:      unsorted/fn_0072D000.cpp
// Functions: 0x0072d010 to 0x0072d730, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include <set>

#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_00725570_owner.h"
#include "unsorted/fn_0072bba0_Tree.h"
#include "unsorted/tLanguageTag.h"
#include "Common/SmartPtr.h"
#include "unsorted/fn_0072a810_tree.h"
#include "unsorted/fn_0072c2d0_elem.h"
#include "unsorted/fn_0072c5a0_elem.h"
#include "unsorted/nSwitch__tUniqueName.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the library's _Construct( pointer, value ) for the map of addresses.
// FUNCTION: STARFLEETOP 0x0072d010
void fn_0072d010( void* _P, const fn_0072a810_tree::iAddresses::value_type& _V )
{
	new ( _P ) fn_0072a810_tree::iAddresses::value_type( _V );
}

class fn_00727a40_owner;
typedef std::pair< const nSwitch::tUniqueName, fn_00727a40_owner* > fn_0072d060_pair;

// HYPOTHESIS: the library's _Construct for the pair of the directory's map of names.
namespace std
{
// FUNCTION: STARFLEETOP 0x0072d060
template<> void _Construct( fn_0072d060_pair* _P, const fn_0072d060_pair& _V )
{
	new ( _P ) fn_0072d060_pair( _V );
}

// MATCH-ONLY: built as the base, whose copy constructor SmartPtr.h defines inline; tSmartPtr's own
// is claimed at 0x0054ad3e.
// FUNCTION: STARFLEETOP 0x0072d0b0
template<> void _Construct( tSmartPtr<nSwitch::tAddress>* _P, const tSmartPtr<nSwitch::tAddress>& _V )
{
	new ( _P ) tConstSmartPtr<nSwitch::tAddress>( _V );
}
}

// HYPOTHESIS: the library's red-black tree with a nil node per tree, as fn_0072a3d0_tree in
// fn_0072A000.cpp; its key and value types are not known. fn_0072d270 is its destructor and
// fn_0072d150 the deleting one.
struct fn_0072d150_type : public fn_0072bba0_Tree
{
	class iterator : public fn_00725570_owner
	{
	public:
		iterator( fn_0072bba0_Node *n ) { _Ptr = (fn_00725570_node *)n; }
		iterator &operator++() { fn_00725570(); return *this; }
		iterator operator++( int ) { iterator tmp = *this; ++*this; return tmp; }
		bool operator==( const iterator &other ) const { return _Ptr == other._Ptr; }
		bool operator!=( const iterator &other ) const { return !( *this == other ); }
	};

	iterator fn_0072b7c0( iterator where );

	// MATCH-ONLY: the library's accessors, _Erase, range erase and ~_Tree, which the original
	// expanded in 0x0072d270. The range erase ends in the begin() the original shares between its
	// trees (0x006dc5c0); without the library's nesting of inline calls (_Freenode's and the
	// iterator operators' among them) VC6 expands that one too.
	static fn_0072bba0_Node *&_Left( fn_0072bba0_Node *n ) { return n->left; }
	static fn_0072bba0_Node *&_Parent( fn_0072bba0_Node *n ) { return n->parent; }
	static fn_0072bba0_Node *&_Right( fn_0072bba0_Node *n ) { return n->right; }
	fn_0072bba0_Node *&_Root() { return _Parent( field_4 ); }
	fn_0072bba0_Node *&_Lmost() { return _Left( field_4 ); }
	fn_0072bba0_Node *&_Rmost() { return _Right( field_4 ); }
	iterator begin() { return iterator( _Lmost() ); }
	iterator end() { return iterator( field_4 ); }
	int size() const { return field_10; }
	// The library's allocator is the tree's first member.
	void _Freenode( fn_0072bba0_Node *n ) { ( (std::allocator<fn_0072bba0_Node> *)&field_0 )->deallocate( n, 1 ); }
	void eraseNodes( fn_0072bba0_Node *root );
	fn_006dc5c0_tree::iterator eraseRange( iterator first, iterator last )
	{
		if( size() == 0 || first != begin() || last != end() )
		{
			while( first != last )
				fn_0072b7c0( first++ );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = field_8;
			field_10 = 0;
			_Lmost() = field_4;
			_Rmost() = field_4;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	void destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( field_4 );
		field_4 = 0;
		field_10 = 0;
		_Freenode( field_8 );
		field_8 = 0;
	}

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

// MATCH-ONLY: declared only, so that it is called (0x00729470), not expanded.
template<> tSmartPtr<tLanguageTag>::~tSmartPtr();

// HYPOTHESIS: the deleting destructor of a vector whose elements 0x00722c10 destroys.
struct fn_0072d170_type : public std::vector< fn_0072c2d0_elem >
{
	fn_0072d170_type *fn_0072d170( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0072d170
fn_0072d170_type *fn_0072d170_type::fn_0072d170( unsigned char flags )
{
	typedef std::vector< fn_0072c2d0_elem > iVector;
	( (iVector*)this )->~iVector();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the deleting destructor of a vector of smart pointers, destroyed by 0x00729470.
struct fn_0072d1c0_type : public std::vector< tSmartPtr<tLanguageTag> >
{
	fn_0072d1c0_type *fn_0072d1c0( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0072d1c0
fn_0072d1c0_type *fn_0072d1c0_type::fn_0072d1c0( unsigned char flags )
{
	typedef std::vector< tSmartPtr<tLanguageTag> > iVector;
	( (iVector*)this )->~iVector();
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

#include "unsorted/fn_0072d250_type.h"






// FUNCTION: STARFLEETOP 0x0072d250
fn_0072d250_type *fn_0072d250_type::fn_0072d250( unsigned char flags )
{
	fn_0072a340();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

inline void fn_0072d150_type::eraseNodes( fn_0072bba0_Node *root )
{
	for( fn_0072bba0_Node *y = root; y != field_8; root = y )
	{
		fn_0072bba0( _Right( y ) );
		y = _Left( y );
		( (fn_0072d250_type *)&root->value )->fn_0072d250( 0 );
		_Freenode( root );
	}
}

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x0072d270
void fn_0072d150_type::fn_0072d270()
{
	destroy();
}

// The library's _Destroy of the vector of fn_0072c5a0_elem.
// FUNCTION: STARFLEETOP 0x0072d340
template<> void std::vector< fn_0072c5a0_elem >::_Destroy( fn_0072c5a0_elem* _F, fn_0072c5a0_elem* _L )
{
	for( ; _F != _L; ++_F )
		allocator.destroy( _F );
}

// MATCH-ONLY: the member is defined in its class, so VC6 treats the specialization as inline;
// taking its address makes the unit emit it.
struct fn_0072d340_emit : public std::vector< fn_0072c5a0_elem >
{
	static void* fn_0072d340_address()
	{
		static void (std::vector< fn_0072c5a0_elem >::*address)( fn_0072c5a0_elem*, fn_0072c5a0_elem* ) = &fn_0072d340_emit::_Destroy;
		return &address;
	}
};

void* fn_0072d340_use()
{
	return fn_0072d340_emit::fn_0072d340_address();
}

// HYPOTHESIS: the assignment of a smart pointer whose object has its count 0xc bytes in; neither
// class is known.
struct fn_0072d370_count : public tRefCount
{
};

struct fn_0072d370_object
{
	char field_0[0xc];
	fn_0072d370_count field_c;
};

struct fn_0072d370_type
{
	fn_0072d370_object* field_0;

	fn_0072d370_type& fn_0072d370( const fn_0072d370_type& copy );
};

// FUNCTION: STARFLEETOP 0x0072d370
fn_0072d370_type& fn_0072d370_type::fn_0072d370( const fn_0072d370_type& copy )
{
	fn_0072d370_object* pObject = copy.field_0;
	if( field_0 != pObject )
	{
		if( field_0 )
			field_0->field_c.Release();
		if( pObject )
		{
			field_0 = pObject;
			pObject->field_c.AddRef();
		}
		else
			field_0 = 0;
	}
	return *this;
}

#include "unsorted/fn_0072d3b0_elem.h"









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

// HYPOTHESIS: tLanguageTag.h declares no base; the calls show a tRefCount at offset 0.
// FUNCTION: STARFLEETOP 0x0072d490
template<> tLanguageTag* tConstSmartPtr<tLanguageTag>::operator=( const tLanguageTag* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject )
			( (tRefCount*)fObject )->Release();
		if( pPtr )
		{
			fObject = const_cast<tLanguageTag*>( pPtr );
			( (tRefCount*)fObject )->AddRef();
		}
		else
			fObject = NULL;
	}
	return fObject;
}

// MATCH-ONLY: the entry's bytes are its buffer here, so the constructor below builds it.
#define FN_0072DD20_ENTRY_BUFFER
#define FN_0072DD20_ENTRY_CONSTRUCTOR
#include "unsorted/fn_00727170_assign.h"
#include "Common/DataStore/DataStoreBuffer.h"
#include "unsorted/nSwitch__tMessageCache.h"

// The SDK's inline constructor of the buffer, expanded as in the original.
inline nDataStore::tBuffer::tBuffer( iBufferSize initSize )
{
	fBuffer.reserve( initSize );
}

// MATCH-ONLY: the destructor stays declared only, so that the unit emits no copy of 0x0053b281.



// The entry's constructor; the symbol table names it for the buffer it expands.
// FUNCTION: STARFLEETOP 0x0072d4e0
fn_0072dd20_entry::fn_0072dd20_entry( int32 param_1, const nDataStore::tBuffer* buffer )
	: field_00( false ), field_04( param_1 )
{
	if( buffer != NULL )
	{
		field_08 = *buffer;
		field_00 = true;
	}
}

// MATCH-ONLY: the SDK's wrapper constructor, defined here because its header only declares it; the
// original inlines it.
template< typename tPtrType >
inline tSingleAccessWrapper<tPtrType>::tSingleAccessWrapper( tPtrType* pointer ) :
	fpPointer( pointer ),
	fPointerOptex( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
{
}

// FUNCTION: STARFLEETOP 0x0072d730
nSwitch::tMessageCache::tMessageCache() :
	fc8( new std::vector< fn_0072dd20_entry > ),
	fe0( 0 )
{
}

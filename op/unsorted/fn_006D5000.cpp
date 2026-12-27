// Unit:      unsorted/fn_006D5000.cpp
// Functions: 0x006d5090 to 0x006d5fe0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_ERASE	// MATCH-ONLY: 0x006d5920 calls the game's std::wstring::erase (0x0055d0ee)
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: and its std::wstring::_Grow (0x0046eb99)
#define WONAPI_COMPLETIONBASE_EXPANDED
#include "unsorted/WONAPI__ParamCompletion.h"
#include "unsorted/fn_006d3b10_tree.h"
#include "unsorted/fn_006d4b60_owner.h"
#include "unsorted/fn_006dbc40_Value.h"
#include "unsorted/tObject_006e3000_shared.h"

// HYPOTHESIS: the counted pointer to the owner that the completion is made from; its release is a
// call (0x006dbc40).
class fn_006d4b60_argument
{
public:
	fn_006d4b60_argument( fn_006d4b60_owner* object )
	{
		::InterlockedIncrement( reinterpret_cast< LONG* >( object ) + 1 );
		m_00 = object;
	}
	~fn_006d4b60_argument() { reinterpret_cast< fn_006dbc40_Value* >( this )->fn_006dbc40(); }

	fn_006d4b60_owner* m_00;
};

// HYPOTHESIS: called when the first operation ends; the arguments follow from the completion.
void fn_006d4ad0( WONAPI::SmartPtr< WONAPI::AsyncOp > op, WONAPI::SmartPtr< WONAPI::RefCount > owner );

// MATCH-ONLY: the completion's memory, on which its constructor is called as a statement of its
// own, so that the argument's reference ends inside the constructor, as in the original.
class fn_006d5090_completion
{
public:
	typedef WONAPI::ParamCompletion< WONAPI::SmartPtr< WONAPI::AsyncOp >, WONAPI::SmartPtr< WONAPI::RefCount > > iCompletion;

	fn_006d5090_completion( iCompletion::iHandler handler, fn_006d4b60_owner* owner )
	{
		reinterpret_cast< iCompletion* >( this )->iCompletion::ParamCompletion( handler, reinterpret_cast< const WONAPI::SmartPtr< WONAPI::RefCount >& >(
			static_cast< const fn_006d4b60_argument& >( fn_006d4b60_argument( owner ) ) ) );
	}

	char m_00[ sizeof( iCompletion ) ];
};

// Adds an operation to those that wait for the connection, and starts to connect unless that is
// already going on.
// FUNCTION: STARFLEETOP 0x006d5090
void fn_006d4b60_owner::fn_006d5090( int a1, int a2 )
{
	fn_006e0530_lock lock( &field_08 );
	fn_006d4e50();
	tObject_006e3000_shared* waiter = reinterpret_cast< tObject_006e3000_shared* >( a1 );
	if( waiter )
	{
		reinterpret_cast< fn_006d3b10_tree& >( field_20 ).fn_006d2bf0( reinterpret_cast< const unsigned long& >(
			static_cast< const WONAPI::SmartPtr< WONAPI::RefCount >& >(
				WONAPI::SmartPtr< WONAPI::RefCount >( reinterpret_cast< WONAPI::RefCount* >( waiter ) ) ) ) );
		waiter->fn_006e08f0( a2 );
	}
	if( !field_34.m_00 )
	{
		field_34.assign( new fn_006d4b60_operation( this ) );
		reinterpret_cast< fn_006d4b60_ref< fn_0046de63_Object >& >( field_34.m_00->m20 ).assign(
			reinterpret_cast< fn_0046de63_Object* >( new fn_006d5090_completion( fn_006d4ad0, this ) ) );
		field_3c = field_34.m_00->fn_006e07f0( 1, 60000 );
	}
}

// Connects and waits for the result.
// FUNCTION: STARFLEETOP 0x006d5240
int fn_006d4b60_owner::fn_006d5240( int a1 )
{
	fn_006d4b60_ref< fn_006e0520_owner > op;
	op.assign( new fn_006d4b60_operation( this ) );
	field_3c = op.m_00->fn_006e07f0( 2, a1 );
	if( !field_3c )
		fn_006d4ee0();
	return field_3c;
}

#include <list>
#include <set>
#include <time.h>

#include "unsorted/fn_006dbd80_Value.h"
#include "unsorted/fn_006dce00_owner.h"
#include "unsorted/tLanguageTag.h"
#include "unsorted/tObject_006e3640.h"

// HYPOTHESIS: the tree 0x006dc870 erases one element of; the key's compare is not known.
typedef std::set<fn_006dbd80_Value>::_Imp fn_006dc870_tree;
template<> fn_006dc870_tree::iterator fn_006dc870_tree::erase( iterator _P );

// HYPOTHESIS: a counted object that notes at +0x10c8 when it was last used.
class fn_006d5300_item : public fn_0046de63_Object
{
public:
	int used() const { return field_10c8; }

	char m_08[ 0x10c8 - 0x8 ];
	int field_10c8;
};

// MATCH-ONLY: the template's instance for 0x006d54d0, which calls the constructor from a plain
// pointer (0x006dc760) and tests an element for null only when it takes it out of the list: the
// copy and the release come after the object was read, without a test.
namespace WONAPI { template<> class SmartPtr< fn_006d5300_item >
	{
	public:
		SmartPtr() : m_value( 0 ) {}
		SmartPtr( fn_006d5300_item* value );	// 0x006dc760
		SmartPtr( const SmartPtr& other )
		{
			::InterlockedIncrement( reinterpret_cast< LONG* >( other.m_value ) + 1 );
			m_value = other.m_value;
		}
		SmartPtr( const tSmartPtr<tLanguageTag>& element )
		{
			fn_006d5300_item* value = *reinterpret_cast< fn_006d5300_item* const* >( &element );
			m_value = value ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( value ) + 1 ), value ) : 0;
		}
		~SmartPtr() { reinterpret_cast< fn_0046de63_Object* >( m_value )->fn_0046de63(); }
		fn_006d5300_item* get() const { return m_value; }

	private:
		fn_006d5300_item* m_value;
	};
}

// The list of those pointers; the original shares its elements' destructor (0x006de310).
// MATCH-ONLY: the library's constructor and insert, by the copies the original calls.
class fn_006dc700_list : public std::list< tSmartPtr<tLanguageTag> >
{
public:
	void fn_006dc6d0( const std::allocator< tSmartPtr<tLanguageTag> >& _Al );
	iterator fn_006dc700( iterator _P, const tSmartPtr<tLanguageTag>& _X );
	void push_back( const tSmartPtr<tLanguageTag>& _X ) { fn_006dc700( end(), _X ); }
};

// HYPOTHESIS: the key is known by its size only.
struct fn_006d5300_key
{
	char m_00[ 0x14 ];
};

// HYPOTHESIS: the objects kept for one key, and when they were last asked for.
// MATCH-ONLY: the list is raw memory, so that its constructor and destructor stay the calls.
class fn_006d5300_entry
{
public:
	fn_006d5300_entry()
	{
		items().fn_006dc6d0( std::allocator< tSmartPtr<tLanguageTag> >() );
	}
	~fn_006d5300_entry() { ( (tObject_006e3640 *)m_04 )->tObject_006e3640::~tObject_006e3640(); }
	fn_006dc700_list& items() { return *(fn_006dc700_list *)m_04; }

	int field_00;
	char m_04[ sizeof( fn_006dc700_list ) ];
};

// HYPOTHESIS: the tree's value, a pair of the two.
class fn_006d5300_value
{
public:
	fn_006d5300_value( const fn_006d5300_key& key, const fn_006d5300_entry& entry );	// 0x006dcd00

	fn_006d5300_key first;
	fn_006d5300_entry second;
};

// MATCH-ONLY: the map's insert and find, by the copies the original calls.
class fn_006d5300_tree : public fn_006dc870_tree
{
public:
	_Pairib fn_006dc790( const fn_006d5300_value& _V );
	iterator fn_006dfb90( const fn_006d5300_key& _Kv );
	fn_006d5300_entry& operator[]( const fn_006d5300_key& _Kv )
	{
		iterator _P = fn_006dc790( fn_006d5300_value( _Kv, fn_006d5300_entry() ) ).first;
		return ( (fn_006d5300_value&)*_P ).second;
	}
};

// MATCH-ONLY: the library's iterator, whose step the original calls in the postfix form
// (0x006dce00) and expands in the prefix form.
class fn_006d5300_iterator : public fn_006dce00_owner
{
public:
	fn_006dc870_tree::iterator& base() { return *(fn_006dc870_tree::iterator *)this; }
	fn_006dc870_tree::iterator postfix()
	{
		fn_006dc870_tree::iterator _Tmp = base();
		fn_006dce00();
		return _Tmp;
	}
	void prefix()
	{
		if ( !_Ptr->_Right->_Isnil )
		{
			fn_006dce00_node* x = _Ptr->_Right;
			while ( !x->_Left->_Isnil )
				x = x->_Left;
			_Ptr = x;
		}
		else
		{
			fn_006dce00_node* y;
			while ( _Ptr == ( y = _Ptr->_Parent )->_Right )
				_Ptr = y;
			if ( _Ptr->_Right != y )
				_Ptr = y;
		}
	}
};

// HYPOTHESIS: a store of objects by key, with the place where the next clean-up goes on. Whether
// it is the class of the functions above is not known; only the lock at +8 is the same.
class fn_006d5300_owner
{
public:
	void fn_006d5300( const fn_006d5300_key& key, fn_006d5300_item* item );
	WONAPI::SmartPtr< fn_006d5300_item > fn_006d54d0( const fn_006d5300_key& key );

	char m_00[ 0x8 ];
	CRITICAL_SECTION field_08;
	char m_20[ 0x44 - 0x20 ];
	fn_006d5300_tree field_44;
	fn_006d5300_iterator field_58;
};

// Keeps an object under its key, and drops up to five keys not used for five minutes.
// FUNCTION: STARFLEETOP 0x006d5300
void fn_006d5300_owner::fn_006d5300( const fn_006d5300_key& key, fn_006d5300_item* item )
{
	fn_006e0530_lock lock( &field_08 );
	if( !item )
		return;
	fn_006d5300_entry& entry = field_44[ key ];
	int now = time( 0 );
	entry.field_00 = now;
	entry.items().push_back( reinterpret_cast< const tSmartPtr<tLanguageTag>& >(
		static_cast< const WONAPI::SmartPtr< fn_0046de63_Object >& >( WONAPI::SmartPtr< fn_0046de63_Object >( item ) ) ) );
	for( int i = 0; i < 5; i++ )
	{
		if( field_58.base() == field_44.end() )
		{
			field_58.base() = field_44.begin();
			break;
		}
		if( now - ( (fn_006d5300_value&)*field_58.base() ).second.field_00 > 300 )
			field_44.erase( field_58.postfix() );
		else
			field_58.prefix();
	}
}

// Takes an object used within the last five minutes from those kept under a key; the older ones
// before it are dropped.
// FUNCTION: STARFLEETOP 0x006d54d0
WONAPI::SmartPtr< fn_006d5300_item > fn_006d5300_owner::fn_006d54d0( const fn_006d5300_key& key )
{
	fn_006e0530_lock lock( &field_08 );
	fn_006dc870_tree::iterator where = field_44.fn_006dfb90( key );
	if( where == field_44.end() )
		return WONAPI::SmartPtr< fn_006d5300_item >();
	int now = time( 0 );
	fn_006d5300_entry& entry = ( (fn_006d5300_value&)*where ).second;
	entry.field_00 = now;
	fn_006dc700_list::iterator i = entry.items().begin();
	while( i != entry.items().end() )
	{
		WONAPI::SmartPtr< fn_006d5300_item > item( *i );
		entry.items().erase( i++ );
		if( now - item.get()->used() < 300 )
			return item;
	}
	return 0;
}

// HYPOTHESIS: a global at 0x00c7ed90 of an unnamed 0x1c0-byte class, built by 0x006eed00 from
// the 0x331-byte block of DER-encoded data at 0x00888b10 and a zero, and destroyed by 0x006d56b0.
class fn_006eed00_Object
{
public:
	// MATCH-ONLY: the size and the flag are default arguments so that the global below can be
	// written without a parameter list, the form tools/manifest.py reads; the call is the same.
	fn_006eed00_Object( const unsigned char * data, int size = 0x331, int flag = 0 );
	~fn_006eed00_Object();

	char	pad00[0x1c0];
};

extern const unsigned char g_00888b10[];

// The function that registers the destructor with _atexit follows, outside this claim.
// FUNCTION: STARFLEETOP 0x006d5660
fn_006eed00_Object g_00c7ed90 = g_00888b10;

#include "unsorted/tElement_006d56b0.h"

// MATCH-ONLY: the library's _Tidy, stepping a pointer of its own back to the count byte: the original
// keeps that pointer in the register it read the buffer into, which the header's form does not (nor,
// for the local strings of 0x006d5a60, a read without the copy of this).
template<> inline void std::basic_string<unsigned char>::_Tidy( bool _Built )
{
	basic_string* self = this;
	unsigned char* p = self->_Ptr;
	if( _Built && p != 0 )
	{
		--p;
		if( *p == 0 || *p == _FROZEN )
			allocator.deallocate( p, _Res + 2 );
		else
			--*p;
	}
	_Ptr = 0, _Len = 0, _Res = 0;
}

// FUNCTION: STARFLEETOP 0x006d56b0
tElement_006d56b0::~tElement_006d56b0()
{
}

// FUNCTION: STARFLEETOP 0x006d57d0
inline tObject_006d57d0::~tObject_006d57d0()
{
}

// HYPOTHESIS: a counted pointer at +0xd8, read under the lock at +8; the class is not known.
class fn_006d58c0_owner
{
public:
	fn_006d4b60_ref< fn_0046de63_Object > fn_006d58c0();

	char m_00[ 0x8 ];
	CRITICAL_SECTION field_08;
	char m_20[ 0xd8 - 0x20 ];
	fn_006d4b60_ref< fn_0046de63_Object > field_d8;
};

// FUNCTION: STARFLEETOP 0x006d58c0
fn_006d4b60_ref< fn_0046de63_Object > fn_006d58c0_owner::fn_006d58c0()
{
	fn_006e0530_lock lock( &field_08 );
	return field_d8;
}

// MATCH-ONLY: the value of npos, known to the compiler here: the exe has the literal -1 where VC6 reads
// the header's npos from memory. selectany, as the header's own definition is.
template<> __declspec( selectany ) const std::wstring::size_type std::wstring::npos = (std::wstring::size_type)-1;

// MATCH-ONLY: the library's _Tidy with a direct call of operator delete; with the header's form the
// lock's section is not read again after the copy in 0x006d5920, as the original does.
template<> inline void std::wstring::_Tidy( bool _Built )
{
	if( _Built && _Ptr != 0 )
	{
		if( _Refcnt( _Ptr ) != 0 )
			--_Refcnt( _Ptr );
		else
			::operator delete( _Ptr - 1 );
	}
	_Ptr = 0, _Len = 0, _Res = 0;
}

// HYPOTHESIS: a class with a lock and a wide string. Whether it is the class of the functions
// above is not known; only the lock at +8 is the same.
class fn_006d5920_owner
{
public:
	void fn_006d5920( const std::wstring& value );

	char m_00[ 0x8 ];
	CRITICAL_SECTION field_08;
	char m_20[ 0x70 - 0x20 ];
	std::wstring field_70;
};

// Sets the string under the lock.
// HYPOTHESIS: not exact: the same instructions, but where the old buffer is let go the original has
// the buffer in eax, its count in dl and the zero in ecx, and this has ecx, al and edx.
// FUNCTION: STARFLEETOP 0x006d5920
void fn_006d5920_owner::fn_006d5920( const std::wstring& value )
{
	CRITICAL_SECTION* section = &field_08;	// MATCH-ONLY: keeps the section in a register
	fn_006e0530_lock lock( section );
	field_70 = value;
}

#include "unsorted/tObject_006e3240.h"

// HYPOTHESIS: a running digest: made empty, fed byte strings, and asked for its value, a byte
// string, at the end. Only the string it begins with is known, by its destructor.
class fn_006f0760_object
{
public:
	fn_006f0760_object();	// 0x006f0760
	std::basic_string<unsigned char> fn_006f07e0();
	void fn_006f0bd0( const std::basic_string<unsigned char>& data );

	std::basic_string<unsigned char> field_00;
	char m_10[ 0xa8 - 0x10 ];
};

// HYPOTHESIS: the node of a map from a name to an entry with two byte strings; the entry's first
// members are not known.
struct fn_006d5a60_node
{
	fn_006d5a60_node* _Left;
	fn_006d5a60_node* _Parent;
	fn_006d5a60_node* _Right;
	std::wstring name;
	char m_1c[ 0x34 - 0x1c ];
	std::basic_string<unsigned char> field_34;
	std::basic_string<unsigned char> field_44;
	char _Color;
	bool _Isnil;
};

// MATCH-ONLY: the library's iterator, whose step tests for a right child first, as in
// fn_006d5300_iterator.
class fn_006d5a60_iterator
{
public:
	fn_006d5a60_iterator( fn_006d5a60_node* node ) : _Ptr( node ) {}
	fn_006d5a60_node* operator->() const { return _Ptr; }
	bool operator!=( const fn_006d5a60_iterator& other ) const { return _Ptr != other._Ptr; }
	void operator++()
	{
		if ( !_Ptr->_Right->_Isnil )
		{
			fn_006d5a60_node* x = _Ptr->_Right;
			while ( !x->_Left->_Isnil )
				x = x->_Left;
			_Ptr = x;
		}
		else
		{
			fn_006d5a60_node* y;
			while ( _Ptr == ( y = _Ptr->_Parent )->_Right )
				_Ptr = y;
			if ( _Ptr->_Right != y )
				_Ptr = y;
		}
	}

	fn_006d5a60_node* _Ptr;
};

// HYPOTHESIS: a class with a lock and that map. Whether it is the class of the functions above is
// not known; only the lock at +8 is the same.
class fn_006d5a60_owner
{
public:
	void fn_006d5a60( tObject_006e3240& buffer, const std::basic_string<unsigned char>& seed );
	fn_006d5a60_iterator begin() const { return field_94->_Left; }
	fn_006d5a60_iterator end() const { return field_94; }

	char m_00[ 0x8 ];
	CRITICAL_SECTION field_08;
	char m_20[ 0x94 - 0x20 ];
	fn_006d5a60_node* field_94;	// the map's head node
};

// Writes, for each entry that has its first byte string, the name, that string and the digest of
// the seed and the second string; the number of entries goes in front.
// HYPOTHESIS: not exact by one reference only: the instructions are the original's, but the scorer
// knows the callee 0x006e33f0 under a library's name as well as under the claimed one used here.
// FUNCTION: STARFLEETOP 0x006d5a60
void fn_006d5a60_owner::fn_006d5a60( tObject_006e3240& buffer, const std::basic_string<unsigned char>& seed )
{
	fn_006e0530_lock lock( &field_08 );
	int count = 0;
	int where = buffer.m0c;
	buffer.FUN_006e3390( 1 );
	for( fn_006d5a60_iterator i = begin(); i != end(); ++i )
	{
		if( i->field_34.size() != 0 )
		{
			fn_006f0760_object digest;
			digest.fn_006f0bd0( seed );
			digest.fn_006f0bd0( i->field_44 );
			std::basic_string<unsigned char> value = digest.fn_006f07e0();
			buffer.FUN_006e33f0( 1 );
			buffer.FUN_006e34c0( i->name, 2 );
			buffer.FUN_006e33b0( i->field_34.c_str(), i->field_34.size() );
			buffer.FUN_006e33b0( value.c_str(), value.size() );
			count++;
		}
	}
	buffer.FUN_006e3530( where, count );
}

#include "unsorted/fn_006d5c50_owner.h"
#include "unsorted/fn_006dce50_owner.h"

// HYPOTHESIS: what the first map's node holds: a name, a counted byte block and whether the block
// is to be written. The members between are not known.
struct fn_006d5c50_value1
{
	std::wstring name;
	char m_10[ 0x20 - 0x10 ];
	WONAPI::SmartPtr< fn_0046de63_Object > field_20;
	bool field_24;
};

// MATCH-ONLY: the shared tree's iterator, read as the first map's.
inline fn_006d5c50_value1& fn_006d5c50_at( const fn_006dc5c0_tree::iterator& where )
{
	return *reinterpret_cast< fn_006d5c50_value1* >( reinterpret_cast< fn_006dce50_node* >( where._Mynode() )->value );
}

// HYPOTHESIS: the same for the second map.
struct fn_006d5c50_value2
{
	std::wstring name;
	char m_10[ 0x20 - 0x10 ];
	fn_006d4b60_ref< fn_0046de63_Object > field_20;
};

// HYPOTHESIS: the node of the third map, from a name to a second string.
struct fn_006d5c50_node
{
	fn_006d5c50_node* _Left;
	fn_006d5c50_node* _Parent;
	fn_006d5c50_node* _Right;
	std::wstring name;
	std::wstring field_1c;
	char _Color;
	bool _Isnil;
};

// MATCH-ONLY: the library's iterator, whose step tests for a right child first, as in
// fn_006d5300_iterator.
class fn_006d5c50_iterator
{
public:
	fn_006d5c50_iterator( fn_006d5c50_node* node ) : _Ptr( node ) {}
	fn_006d5c50_node* operator->() const { return _Ptr; }
	bool operator!=( const fn_006d5c50_iterator& other ) const { return _Ptr != other._Ptr; }
	void operator++()
	{
		if ( !_Ptr->_Right->_Isnil )
		{
			fn_006d5c50_node* x = _Ptr->_Right;
			while ( !x->_Left->_Isnil )
				x = x->_Left;
			_Ptr = x;
		}
		else
		{
			fn_006d5c50_node* y;
			while ( _Ptr == ( y = _Ptr->_Parent )->_Right )
				_Ptr = y;
			if ( _Ptr->_Right != y )
				_Ptr = y;
		}
	}

	fn_006d5c50_node* _Ptr;
};

// MATCH-ONLY: calls that begin() through a pointer to the member, or VC6 expands it; the place for the
// iterator it returns is written as the argument it is in the code, or VC6 adds a copy.
inline void fn_006d5c50_begin( fn_006d5c50_map& map, fn_006dc5c0_tree::iterator* result )
{
	typedef fn_006dc5c0_tree::iterator (fn_006dc5c0_tree::*iBegin)();
	typedef fn_006dc5c0_tree::iterator* (fn_006dc5c0_tree::*iBeginAt)( fn_006dc5c0_tree::iterator* );
	iBeginAt begin = reinterpret_cast< iBeginAt >( static_cast< iBegin >( &fn_006dc5c0_tree::begin ) );
	( reinterpret_cast< fn_006dc5c0_tree& >( map ).*begin )( result );
}

// Writes the number and the names of the first map, then a counted sequence of tagged records: the
// blocks of the first two maps, the list, and the strings of the third map.
// HYPOTHESIS: not exact by one reference only, as 0x006d5a60: the instructions are the original's, but
// the scorer knows the callee 0x006e33f0 under a library's name as well as under the claimed one.
// FUNCTION: STARFLEETOP 0x006d5c50
void fn_006d5c50_owner::fn_006d5c50( tObject_006e3240& buffer )
{
	fn_006e0530_lock lock( &field_08 );
	buffer.FUN_006e33f0( 0 );
	buffer.FUN_006e33f0( field_90.size() );
	fn_006dc5c0_tree::iterator i;
	fn_006d5c50_begin( field_90, &i );
	for( ; i != field_90.end(); reinterpret_cast< fn_006dce50_owner& >( i ).fn_006dce50() )
		buffer.FUN_006e34c0( fn_006d5c50_at( i ).name, 2 );

	int where = buffer.m0c;
	buffer.FUN_006e3390( 2 );
	int count = 0;
	fn_006dc5c0_tree::iterator first;
	fn_006d5c50_begin( field_90, &first );
	for( i = first; i != field_90.end(); reinterpret_cast< fn_006dce50_owner& >( i ).fn_006dce50() )
	{
		if( fn_006d5c50_at( i ).field_24 )
		{
			WONAPI::SmartPtr< fn_0046de63_Object > held( fn_006d5c50_at( i ).field_20.get() );
			tObject_006e15b0* block = reinterpret_cast< tObject_006e15b0* >( held.get() );
			if( block )
			{
				buffer.FUN_006e33f0( 1 );
				buffer.FUN_006e3420( fn_006d5c50_at( i ).name.size() * 2 + 2 + block->m0c );
				buffer.FUN_006e34c0( fn_006d5c50_at( i ).name, 2 );
				buffer.FUN_006e33b0( block->m08, block->m0c );
				count++;
			}
		}
	}

	fn_006dced0_owner j;
	j._Ptr = field_b4->_Left;
	while( j._Ptr != field_b4 )
	{
		fn_006d4b60_ref< fn_0046de63_Object > held( reinterpret_cast< fn_006d5c50_value2* >( j._Ptr->value )->field_20 );
		tObject_006e15b0* block = reinterpret_cast< tObject_006e15b0* >( held.get() );
		if( block )
		{
			buffer.FUN_006e33f0( 7 );
			buffer.FUN_006e3420( reinterpret_cast< fn_006d5c50_value2* >( j._Ptr->value )->name.size() * 2 + 6 + block->m0c );
			buffer.FUN_006e34c0( reinterpret_cast< fn_006d5c50_value2* >( j._Ptr->value )->name, 2 );
			buffer.FUN_006e3430( 0 );
			buffer.FUN_006e33b0( block->m08, block->m0c );
			count++;
		}
		j.fn_006dced0();
	}

	if( field_ac > 0 )
	{
		buffer.FUN_006e33f0( 6 );
		int start = buffer.m0c;
		buffer.FUN_006e3390( 2 );
		fn_006d6320( buffer );
		buffer.FUN_006e3550( start, buffer.m0c - start - 2 );
		count++;
	}

	for( fn_006d5c50_iterator k = field_c8->_Left; k._Ptr != field_c8; ++k )
	{
		const std::wstring& name = k->name;
		const std::wstring& value = k->field_1c;
		buffer.FUN_006e33f0( 4 );
		int start = buffer.m0c;
		buffer.FUN_006e3390( 2 );
		buffer.FUN_006e34c0( name, 2 );
		buffer.FUN_006e3550( start, buffer.m0c - start - 2 );
		count++;
		if( value.size() != 0 )
		{
			buffer.FUN_006e33f0( 3 );
			int start = buffer.m0c;
			buffer.FUN_006e3390( 2 );
			buffer.FUN_006e34c0( name, 2 );
			buffer.FUN_006e34c0( value, 2 );
			buffer.FUN_006e3550( start, buffer.m0c - start - 2 );
			count++;
		}
	}
	buffer.FUN_006e3550( where, count );
}

#include <stdio.h>

#include "unsorted/fn_006d3290_tree.h"

void fn_00736af0( void* stream );

class tThread;

// MATCH-ONLY: the list iterator's step the original shares (0x006e3ce0), by list<tThread*>'s name;
// declared as a specialization, so that VC6 calls it.
typedef std::list< tThread* > fn_006e3ce0_list;
template<> fn_006e3ce0_list::iterator fn_006e3ce0_list::iterator::operator++( int );

// HYPOTHESIS: the list's element as the reader makes it: the number and the counted block.
class fn_006d5fe0_value
{
public:
	fn_006d5fe0_value( unsigned long id, tObject_006e15b0* block ) :
		field_0( id ),
		field_4( reinterpret_cast< const fn_006d4b60_ref< fn_0046de63_Object >& >( block ) )
	{
	}

	unsigned long field_0;
	fn_006d4b60_ref< fn_0046de63_Object > field_4;
};

// MATCH-ONLY: the library's clear and push_back, by the copies the original calls: the erase
// (0x006dbc70), _Buynode (0x006dcea0) and the element's copy (0x006de0c0).
class fn_006d5fe0_list : public std::list< tElement_006d6200 >
{
public:
	_Nodeptr fn_006dcea0( _Nodeptr next, _Nodeptr previous );

	void clear() { eraseRange( begin(), end() ); }
	iterator eraseRange( iterator _F, iterator _L )
	{
		while( _F != _L )
			reinterpret_cast< tObject_006dbc70* >( this )->fn_006dbc70( reinterpret_cast< const iterator& >(
				static_cast< const fn_006e3ce0_list::iterator& >( reinterpret_cast< fn_006e3ce0_list::iterator& >( _F )++ ) ) );
		return _F;
	}
	void push_back( const fn_006d5fe0_value& _X ) { insert( end(), _X ); }
	iterator insert( iterator _P, const fn_006d5fe0_value& _X )
	{
		_Nodeptr _S = _P._Mynode();
		_Acc::_Prev( _S ) = fn_006dcea0( _S, _Acc::_Prev( _S ) );
		_S = _Acc::_Prev( _S );
		_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
		fn_006de0c0( reinterpret_cast< fn_006d3290_tree::value_type* >( &_Acc::_Value( _S ) ),
			reinterpret_cast< const fn_006d3290_tree::value_type& >( _X ) );
		++_Size;
		return iterator( _S );
	}
};

// Reads the list from its file: the number of entries in a byte, then for each its number and the
// eight bytes of its block.
// FUNCTION: STARFLEETOP 0x006d5fe0
bool fn_006d5c50_owner::fn_006d5fe0()
{
	fn_006e0530_lock lock( &field_08 );
	fn_006d5fe0_list& list = reinterpret_cast< fn_006d5fe0_list& >( blocks() );
	list.clear();
	FILE* file = fopen( field_80.c_str(), "rb" );
	if( !file )
		return false;
	// MATCH-ONLY: the callee is declared without its result elsewhere; it returns the byte read.
	unsigned char count = reinterpret_cast< int (*)( void* ) >( fn_00736af0 )( file );
	for( int i = 0; !feof( file ) && i < count; i++ )
	{
		unsigned long id = 0;
		fread( &id, 4, 1, file );
		char* data = new char[ 8 ];
		fread( data, 1, 8, file );
		list.push_back( fn_006d5fe0_value( id, new tObject_006e15b0( data, 8, true ) ) );
	}
	fclose( file );
	return true;
}

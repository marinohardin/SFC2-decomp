// Unit:      unsorted/fn_006E8000.cpp
// Functions: 0x006e8090 to 0x006e8fb0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define WONAPI_REFCOUNT_VFTABLE_BY_ADDRESS	// MATCH-ONLY: see WONAPI__RefCount.h
#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#define FN_006CF290_TEXT_MEMBERS
#include <string>
// MATCH-ONLY: the library's default constructor, with the call of _Tidy( false ) that 0x006e8820 keeps.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string( const std::allocator<char>& _Al ) : allocator( _Al )
{
	_Tidy( false );
}

// MATCH-ONLY: the library's _Tidy( true ), expanded in the destructor and stepping back to the count
// byte in each branch: the original has one such step before its test.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::~basic_string()
{
	char *_P = _Ptr;
	if( _P != 0 )
	{
		if( _P[-1] != 0 )
		{
			--_P;
			--*_P;
		}
		else
		{
			--_P;
			operator delete( _P );
		}
	}
	_Ptr = 0, _Len = 0, _Res = 0;
}

// MATCH-ONLY: the same for the wide string, whose destructor 0x006e8670 expands three times.
inline std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string()
{
	if( _Ptr == 0 )
		;
	else if( _Refcnt( _Ptr ) != 0 )
		--_Refcnt( _Ptr );
	else
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	_Ptr = 0, _Len = 0, _Res = 0;
}

#include "unsorted/fn_006e4ef0_tree.h"
#include "unsorted/fn_006e87b0_object.h"
#define fn_006e19b0_object_ALL_MEMBERS	// MATCH-ONLY: see the header
#include "unsorted/fn_006e19b0_object.h"
#define TREF_006E15B0_EXPANDED
#define tRef_006e15b0_CONSTRUCTOR	// MATCH-ONLY: see the header
#include "unsorted/tObject_006e3240.h"
#include "unsorted/fn_006dbaf0_Value.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006e87b0_block.h"
#define WONAPI_REFCOUNT_COUNT	// MATCH-ONLY: see the header
#include "unsorted/WONAPI__RefCount.h"

// The library's erase of one node, for the tree of 0x006e4ef0.
// FUNCTION: STARFLEETOP 0x006e8090
fn_006e4ef0_tree::iterator fn_006e4ef0_tree::fn_006e8090( iterator where )
{
	node *x;
	node *y = (node *)( where++ )._Ptr;
	node *z = y;
	if( _Left( y ) == mNil )
		x = _Right( y );
	else if( _Right( y ) == mNil )
		x = _Left( y );
	else
		y = _Min( _Right( y ) ), x = _Right( y );
	if( y != z )
	{
		_Parent( _Left( z ) ) = y;
		_Left( y ) = _Left( z );
		if( y == _Right( z ) )
			_Parent( x ) = y;
		else
		{
			_Parent( x ) = _Parent( y );
			_Left( _Parent( y ) ) = x;
			_Right( y ) = _Right( z );
			_Parent( _Right( z ) ) = y;
		}
		if( _Root() == z )
			_Root() = y;
		else if( _Left( _Parent( z ) ) == z )
			_Left( _Parent( z ) ) = y;
		else
			_Right( _Parent( z ) ) = y;
		_Parent( y ) = _Parent( z );
		std::swap( _Color( y ), _Color( z ) );
		y = z;
	}
	else
	{
		_Parent( x ) = _Parent( y );
		if( _Root() == z )
			_Root() = x;
		else if( _Left( _Parent( z ) ) == z )
			_Left( _Parent( z ) ) = x;
		else
			_Right( _Parent( z ) ) = x;
		if( _Lmost() != z )
			;
		else if( _Right( z ) == mNil )
			_Lmost() = _Parent( z );
		else
			_Lmost() = _Min( x );
		if( _Rmost() != z )
			;
		else if( _Left( z ) == mNil )
			_Rmost() = _Parent( z );
		else
			_Rmost() = _Max( x );
	}
	if( _Color( y ) == _Black )
	{
		while( x != _Root() && _Color( x ) == _Black )
			if( x == _Left( _Parent( x ) ) )
			{
				node *w = _Right( _Parent( x ) );
				if( _Color( w ) == _Red )
				{
					_Color( w ) = _Black;
					_Color( _Parent( x ) ) = _Red;
					_Lrotate( _Parent( x ) );
					w = _Right( _Parent( x ) );
				}
				if( _Color( _Left( w ) ) == _Black && _Color( _Right( w ) ) == _Black )
				{
					_Color( w ) = _Red;
					x = _Parent( x );
				}
				else
				{
					if( _Color( _Right( w ) ) == _Black )
					{
						_Color( _Left( w ) ) = _Black;
						_Color( w ) = _Red;
						_Rrotate( w );
						w = _Right( _Parent( x ) );
					}
					_Color( w ) = _Color( _Parent( x ) );
					_Color( _Parent( x ) ) = _Black;
					_Color( _Right( w ) ) = _Black;
					_Lrotate( _Parent( x ) );
					break;
				}
			}
			else
			{
				node *w = _Left( _Parent( x ) );
				if( _Color( w ) == _Red )
				{
					_Color( w ) = _Black;
					_Color( _Parent( x ) ) = _Red;
					_Rrotate( _Parent( x ) );
					w = _Left( _Parent( x ) );
				}
				if( _Color( _Right( w ) ) == _Black && _Color( _Left( w ) ) == _Black )
				{
					_Color( w ) = _Red;
					x = _Parent( x );
				}
				else
				{
					if( _Color( _Left( w ) ) == _Black )
					{
						_Color( _Right( w ) ) = _Black;
						_Color( w ) = _Red;
						_Lrotate( w );
						w = _Left( _Parent( x ) );
					}
					_Color( w ) = _Color( _Parent( x ) );
					_Color( _Parent( x ) ) = _Black;
					_Color( _Left( w ) ) = _Black;
					_Rrotate( _Parent( x ) );
					break;
				}
			}
		_Color( x ) = _Black;
	}
	_Destval( (std::string *)( y + 1 ) );
	_Freenode( y );
	--mSize;
	return where;
}

// Frees a subtree without rebalancing: the library's _Erase for the tree of 0x006e4ef0.
// FUNCTION: STARFLEETOP 0x006e8490
void fn_006e4ef0_tree::fn_006e8490( node *root )
{
	for( node *y = root; y != mNil; root = y )
	{
		fn_006e8490( _Right( y ) );
		y = _Left( y );
		std::_Destroy( (std::string *)( root + 1 ) );
		_Freenode( root );
	}
}

// HYPOTHESIS: the library's _Buynode for the same tree: only the node's layout ties it to it.
// FUNCTION: STARFLEETOP 0x006e8500
fn_006e8520_node *fn_006e4ef0_tree::fn_006e8500( fn_006e8520_node *parent, char color )
{
	fn_006e8520_node *n = (fn_006e8520_node *)operator new( sizeof( fn_006e8520_node ) );
	n->_Parent = parent;
	n->_Color = color;
	n->_Isnil = 0;
	return n;
}

// FUNCTION: STARFLEETOP 0x006e8520
void fn_006e8520_owner::fn_006e8520()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006e8520_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006e8520_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of std::ctype<unsigned short>::id, written out: the compiler
// gives its own copy a stray library line, so it cannot be claimed by symbol. The destructor is the
// empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006e8590
void fn_006e8590()
{
	atexit( fn_004bd431 );
}

// MATCH-ONLY: the list iterator's step the original shares (0x006e3ce0), by list<tThread*>'s name;
// declared as a specialization, so that VC6 calls it, and the range erase of an entry's list, which
// its destructor expands, steps with it.
class tThread;
typedef std::list< tThread* > fn_006e3ce0_list;
template<> fn_006e3ce0_list::iterator fn_006e3ce0_list::iterator::operator++( int );

template<> inline std::list<fn_005d913f_object>::iterator std::list<fn_005d913f_object>::erase( iterator _F, iterator _L )
{
	while( _F != _L )
		erase( *(iterator *)&( *(fn_006e3ce0_list::iterator *)&_F )++ );
	return _F;
}

// An entry of a directory reply, a directory or a service. Name from the exe's RTTI.
// HYPOTHESIS: the members' names and meaning; fn_006e87b0_object is the same object.
namespace WONAPI { struct DirEntity : public RefCount
	{
		DirEntity();	// 0x006e85a0
		virtual ~DirEntity();

		char m_08;	// 'D' for a directory, 'S' for a service
		std::wstring m_0c;
		std::wstring m_1c;
		std::wstring m_2c;
		unsigned long m_3c;
		unsigned long m_40;
		unsigned long m_44;
		unsigned long m_48;
		char m_4c;
		tRef_006e15b0 m_50;
		std::list<fn_005d913f_object> m_54;
	};
}

// FUNCTION: STARFLEETOP 0x006e85a0
WONAPI::DirEntity::DirEntity()
{
	m_08 = 0;
	m_3c = 0;
	m_40 = 0;
	m_44 = 0;
	m_48 = 0;
	m_4c = 0;
}

// FUNCTION: STARFLEETOP 0x006e8650
// FUNCTION: STARFLEETOP 0x006e8670
WONAPI::DirEntity::~DirEntity()
{
}

// HYPOTHESIS: the entry's address: empty, or made from the first six bytes of its block.
// FUNCTION: STARFLEETOP 0x006e87b0
fn_006cf2d0_object fn_006e87b0_object::fn_006e87b0() const
{
	fn_006cf2d0_object address;
	const fn_006e87b0_block& block = *(const fn_006e87b0_block *)&m_44[0xc];
	if( block.size() >= 6 )
		address.fn_006cf5a0( block.bytes() );
	return address;
}

// FUNCTION: STARFLEETOP 0x006e8800
int fn_006e8800( unsigned long flags )
{
	return (~flags >> 1) & 1;
}

// FUNCTION: STARFLEETOP 0x006e8810
int fn_006e8810( unsigned long flags )
{
	return (flags & 5) == 0;
}

// The counted pointer to an entry.
// MATCH-ONLY: a specialization, because the original expands the release here.
namespace WONAPI { template<> class SmartPtr< DirEntity >
	{
	public:
		SmartPtr( DirEntity* value ) :
			m_value( value ? ( ::InterlockedIncrement( &value->m_count ), value ) : 0 )
		{
		}
		~SmartPtr()
		{
			if( m_value )
				fn_release( m_value );
		}
		DirEntity* operator->() const { return m_value; }

	private:
		static void fn_release( DirEntity* object )
		{
			if( ::InterlockedDecrement( &object->m_count ) <= 0 )
				delete object;
		}

		DirEntity* m_value;
	};
}

// HYPOTHESIS: a named block of data, fn_005d913f_object, with its destructor expanded.
// MATCH-ONLY: the string on a class of its own, whose destructor the unwinding calls: with std::string
// itself this unit emits a copy of the claimed destructor (0x005f762d).
class fn_006e8820_text : public std::string
{
};

class fn_006e8820_data
{
public:
	fn_006e8820_text m00;
	tRef_006e15b0 m10;
};

// Takes a directory reply apart and appends its entries to the list. Returns the status of the
// reply, 0x186d4 for a message of another kind, and 0x186d6 while more replies follow.
// FUNCTION: STARFLEETOP 0x006e8820
int fn_006e8820( const void* data, long size, std::list< WONAPI::SmartPtr< fn_006dbaf0_Value > >& entries )
{
	WONAPI::fn_006e16c0_object buffer( data, size );
	fn_006e19b0_object& reader = reinterpret_cast<fn_006e19b0_object&>( buffer );
	unsigned char kind = reader.fn_006e19b0();
	short service = reader.fn_006e19c0();
	short type = reader.fn_006e19c0();
	if( kind != 5 || service != 2 || type != 3 )
		return 0x186d4;

	short status = reader.fn_006e19c0();
	if( status < 0 )
		return status;

	bool more = ( reader.fn_006e19b0() & 0x80 ) == 0;
	unsigned long flags = reader.fn_006e19d0();
	char directories = (char)fn_006e8800( flags );
	char services = (char)fn_006e8810( flags );
	unsigned short count = reader.fn_006e19c0();
	for( int i = 0; i < count; i++ )
	{
		WONAPI::SmartPtr< WONAPI::DirEntity > entity( new WONAPI::DirEntity );
		if( flags & 0x10 )
			entity->m_08 = reader.fn_006e19b0();
		bool isService = entity->m_08 == 'S' || services;
		bool isDirectory = entity->m_08 == 'D' || directories;
		if( isService )
		{
			if( flags & 0x1000000 )
				reader.fn_006e1c40( entity->m_0c, 2 );
			if( flags & 0x2000000 )
				reader.fn_006e1c40( entity->m_1c, 2 );
			if( flags & 0x4000000 )
			{
				unsigned char length = reader.fn_006e19b0();
				entity->m_50 = new tObject_006e15b0( reader.fn_006e1700( length ), length, false );
			}
		}
		else if( isDirectory )
		{
			if( flags & 0x10000 )
				reader.fn_006e1c40( entity->m_0c, 2 );
			if( flags & 0x20000 )
				reader.fn_006e1c40( entity->m_1c, 2 );
			if( flags & 0x40000 )
				entity->m_4c = (char)reader.fn_006e19a0();
		}
		if( flags & 0x20 )
			reader.fn_006e1c40( entity->m_2c, 2 );
		if( flags & 0x100 )
			entity->m_3c = reader.fn_006e19d0();
		if( flags & 0x40 )
			entity->m_40 = reader.fn_006e19d0();
		if( flags & 0x80 )
			entity->m_44 = reader.fn_006e19d0();
		if( flags & 0x2000 )
			entity->m_48 = reader.fn_006e19d0();
		if( flags & 0x800 )
		{
			unsigned short blocks = reader.fn_006e19c0();
			for( int j = 0; j < blocks; j++ )
			{
				fn_006e8820_data block;
				if( flags & 0x200 )
					reader.fn_006e1b40( block.m00, 1 );
				if( flags & 0x400 )
					block.m10 = reader.fn_006e1c60( 2 );
				// MATCH-ONLY: insert, not push_back: this build then expands the node's construction too.
				std::list<fn_005d913f_object>& list = entity->m_54;
				list.insert( list.end(), (const fn_005d913f_object&)block );
			}
		}
		entries.push_back( (const WONAPI::SmartPtr< fn_006dbaf0_Value >&)entity );
	}
	return more ? 0x186d6 : 0;
}

// HYPOTHESIS: the class is not known; only the two members written here.
class fn_006e8e00_object
{
public:
	void fn_006e8e00();

	char m00[0x8c];
	unsigned char m8c;
	char m8d[0x4f];
	unsigned long mdc;
};

// FUNCTION: STARFLEETOP 0x006e8e00
void fn_006e8e00_object::fn_006e8e00()
{
	m8c = 4;
	mdc = 0x6020837;
}

#define WONAPI_GETDIROP_MEMBERS	// MATCH-ONLY: see the header
#include "unsorted/WONAPI__GetDirOp.h"

// MATCH-ONLY: the library's _Init of the first tree, over its _Buynode (0x006e8500), and the destructors
// of both trees, over their range erases (0x006e7e90, 0x006e9590), by the names they are claimed with;
// one more inline level around _Buynode moves the registers.
typedef std::set< std::string >::_Imp fn_006e8e20_names;
typedef std::set< fn_006e96a0_elem >::_Imp fn_006e8e20_values;
template<> inline void fn_006e8e20_names::_Init()
{
	_Nil = (_Nodeptr)( (fn_006e4ef0_tree *)this )->fn_006e8500( 0, _Black );
	_Isnil( _Nil ) = true;
	_Left( _Nil ) = 0, _Right( _Nil ) = 0;
	_Head = (_Nodeptr)( (fn_006e4ef0_tree *)this )->fn_006e8500( (fn_006e8520_node *)_Nil, _Red );
	_Lmost() = _Head, _Rmost() = _Head;
	_Size = 0;
}
template<> inline fn_006e8e20_names::~_Tree()
{
	fn_006e4ef0_tree* tree = (fn_006e4ef0_tree *)this;
	tree->fn_006e7e90( tree->begin(), tree->end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}
template<> inline fn_006e8e20_values::~_Tree()
{
	( (fn_006e9590_Tree *)this )->fn_006e9590( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

// MATCH-ONLY: the library's destructor of the list of entries, over its erase (0x006e9640) and the
// step the original shares (0x006e3ce0), and of the request's list, over the begin() (0x006dc5c0) and
// the range erase (0x00450bff) it shares, each by the name it is claimed with. The shared ones are
// called through pointers to the members, or VC6 expands them.
typedef std::list< fn_006e87b0_object* > fn_006e8fb0_entries;
template<> inline fn_006e8fb0_entries::~list()
{
	fn_006e3ce0_list::iterator (fn_006e3ce0_list::iterator::*step)( int ) = &fn_006e3ce0_list::iterator::operator++;
	iterator _F = begin(), _L = end();
	while( _F != _L )
		( (fn_006e9640_list *)this )->fn_006e9640(
			*(fn_006e9640_list::iterator *)&( ( *(fn_006e3ce0_list::iterator *)&_F ).*step )( 0 ) );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}
#include "unsorted/fn_00450bff_list.h"
typedef std::list< int > fn_00450bff_list;
template<> inline std::list< unsigned long >::~list()
{
	fn_006dc5c0_tree::iterator (fn_006dc5c0_tree::*first)() = &fn_006dc5c0_tree::begin;
	fn_00450bff_list::iterator (fn_00450bff_list::*eraseRange)( fn_00450bff_list::iterator, fn_00450bff_list::iterator ) = &fn_00450bff_list::erase;
	fn_00450bff_list* shared = (fn_00450bff_list *)this;
	( shared->*eraseRange )( *(fn_00450bff_list::iterator *)&( ( (fn_006dc5c0_tree *)this )->*first )(), shared->end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

// HYPOTHESIS: the parameter is the list of servers to ask for the directory.
// FUNCTION: STARFLEETOP 0x006e8e20
WONAPI::GetDirOp::GetDirOp( fn_0046de63_object* servers ) :
	WONAPI::ServerRequestOp( reinterpret_cast< fn_0046de63_Object* >( servers ) )
{
	reinterpret_cast< fn_006e8e00_object* >( this )->fn_006e8e00();
}

// The implicit destructor, and the deleting one that calls it.
// FUNCTION: STARFLEETOP 0x006e8f90 ??_GGetDirOp@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006e8fb0 ??1GetDirOp@WONAPI@@UAE@XZ

// MATCH-ONLY: the library's step of the tree's iterator with its _Min, which 0x006e9330 expands.
template<> inline void fn_006e8e20_names::iterator::_Inc()
{
	if( !_Isnil( _Right( _Ptr ) ) )
	{
		_Nodeptr least = _Right( _Ptr );
		while( !_Isnil( _Left( least ) ) )
			least = _Left( least );
		_Ptr = least;
	}
	else
	{
		_Nodeptr parent;
		while( _Ptr == _Right( parent = _Parent( _Ptr ) ) )
			_Ptr = parent;
		if( _Right( _Ptr ) != parent )
			_Ptr = parent;
	}
}

// Writes the request: the message's header, the flags, the path and the names of the tree, and keeps
// it for sending. Returns 0x186d6, the status of an operation that is not complete.
// It is in this file, not in fn_006E9000.cpp, because the original keeps the flags in ecx over the
// calls of 0x006e8800 and 0x006e8810, which the compiler does only when it has seen their bodies.
// HYPOTHESIS: WONAPI::WriteBuffer and tObject_006e3240 are one class under two names; so are the
// counted pointer to the request and tRef_006e15b0.
// FUNCTION: STARFLEETOP 0x006e9330
int WONAPI::GetDirOp::fn_006e9330()
{
	WONAPI::WriteBuffer buffer( reinterpret_cast< fn_006e8e00_object* >( this )->m8c );
	tObject_006e3240& request = reinterpret_cast< tObject_006e3240& >( buffer );
	request.FUN_006e33f0( 5 );
	request.FUN_006e3420( 2 );
	request.FUN_006e3420( 0x67 );

	unsigned long flags = field_dc;
	if( !(char)fn_006e8800( flags ) && !(char)fn_006e8810( flags ) )
		flags |= 0x10;
	request.FUN_006e3430( flags );
	request.FUN_006e3420( 0 );
	request.FUN_006e34c0( field_e0, 2 );

	request.FUN_006e3420( field_f0.size() );
	for( std::set< std::string >::iterator i = field_f0.begin(); i != field_f0.end(); ++i )
		request.FUN_006e3480( *i, 1 );

	reinterpret_cast< tRef_006e15b0& >( field_d4 ) = request.FUN_006e3570();
	return 0x186d6;
}

#include "unsorted/tEntity.h"

// The tree of unsorted/fn_005EA000.cpp, whose iterator this tree shares, is in unsorted/tTree_005ea14b.h; empty lines keep the line numbers.
#include "unsorted/tTree_005ea14b.h"

#include <list>
#include <memory>
#include <typeinfo>
#include "Common/BaseTypes.h"
#include "unsorted/fn_005717f7_vector.h"

// MATCH-ONLY: the original's linker folded the vector destructors into 0x00571a7a, which is claimed
// as fn_005717f7_vector's. tBuffer's byte vector is this type here, so that 0x005d6617 destroys it
// under that name; everything else is the library's vector.
class fn_005d6617_bytes : public fn_005717f7_vector
{
public:
	std::vector<byte>& bytes() { return *(std::vector<byte>*)this; }
	const std::vector<byte>& bytes() const { return *(const std::vector<byte>*)this; }
	byte* end() { return bytes().end(); }
	void insert( byte* where, const byte* first, const byte* last ) { bytes().insert( where, first, last ); }
	void push_back( byte data ) { bytes().push_back( data ); }
	int32u size() const { return bytes().size(); }
};
#define DATASTORE_BUFFER_VECTOR fn_005d6617_bytes
#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_READ
#include "Common/Thread/Optex.h"
#include "Common/Thread/Thread.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_0045e63a_record.h"
#include "unsorted/fn_005d70c1_element.h"
#include "unsorted/fn_005d913f_object.h"
#include "unsorted/fn_0046de63_Object.h"
#include "unsorted/fn_005e9771_object.h"
#include "unsorted/fn_005d4ee3_class.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tObject_005da4a0.h"
#include "unsorted/fn_005d6a72_list.h"

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// Inline in the SDK; the headers declare them only.
inline nDataStore::tBuffer::~tBuffer()
{
}

inline void nDataStore::tInput::AddFlags( iInputFlags newFlags, bool replaceNewFlags )
{
	fInputFlags = replaceNewFlags ? newFlags : ( fInputFlags | newFlags );
}

// HYPOTHESIS: an entry of a directory reply: its kind ('S' for a service), a time, the named data
// blocks it carries, and its address, which 0x006e87b0 returns.
class fn_006e87b0_object
{
public:
	fn_006cf2d0_object fn_006e87b0() const;

	char m_00[0x8];
	char m_08;
	char m_09[0x37];
	long m_40;
	char m_44[0x10];
	std::list<fn_005d913f_object> m_54;
};

// HYPOTHESIS: the finished directory request: a counted object with its status and its entries.
class fn_005d6617_request : public fn_0046de63_Object
{
public:
	char m_08[0x28];
	long m_30;
	char m_34[0xd0];
	std::list<fn_006e87b0_object*> m_104;
};

// HYPOTHESIS: the counted pointer the request is passed in.
class fn_005d6617_pointer
{
public:
	~fn_005d6617_pointer() { if( m_00 ) m_00->fn_0046de63(); }
	fn_005d6617_request* operator->() const { return m_00; }

	fn_005d6617_request* m_00;
};

// HYPOTHESIS: a status several threads read; 0x005d6ef7 stores a new value in it.
class fn_005d6ef7_object : public tInterlockedType< long >
{
public:
	long fn_005d6ef7( long value );
};

// HYPOTHESIS: the library's vector of the campaign records; 0x005d6bd4 inserts one before a position.
class fn_005d6bd4_vector
{
public:
	fn_0045e63a_record* fn_005d6bd4( fn_0045e63a_record* where, const fn_0045e63a_record& value );
	fn_0045e63a_record* begin() { return m_first; }
	fn_0045e63a_record* end() { return m_last; }
	void push_back( const fn_0045e63a_record& value ) { fn_005d6bd4( end(), value ); }

	char m_allocator;
	fn_0045e63a_record* m_first;
	fn_0045e63a_record* m_last;
	fn_0045e63a_record* m_end;
};

// HYPOTHESIS: the order the campaign records are sorted in.
bool fn_005d6852( const fn_005d70c1_element& a, const fn_005d70c1_element& b );

// HYPOTHESIS: the logon object of WonLogon.cpp, a tOptex first; its members are placed by their
// offsets.
class fn_005d6617_owner : public tOptex
{
public:
	void fn_005d6617( fn_005d6617_pointer request );
	void fn_005d60f0();
	void fn_005d6353( const std::string& param_1 );
	void fn_005d64f4();
	void fn_005d5870();
	void fn_005d6999( int );

	char m_pad[0x4c - sizeof( tOptex )];
	fn_005d6bd4_vector m_4c;
	char m_5c[0x8];
	fn_005d6ef7_object m_64;
	char m_84[0x60];
	fn_005d6ef7_object m_e4;
	char m_104[0x60];
	bool m_164;
	bool m_165;
	char m_166[0x1a];
	tObject_005da4a0* m_180;
};

// HYPOTHESIS: ends and frees the object at +0x180, after 0x005d5870; the name is not known.
// FUNCTION: STARFLEETOP 0x005d64f4
void fn_005d6617_owner::fn_005d64f4()
{
	tGuard guard( this );
	fn_005d5870();
	tObject_005da4a0*& object = m_180;
	tObject_005da4a0* value = object;
	if( value )
	{
		value->fn_005da3d9();
		operator delete( value );
	}
	object = 0;
	guard.Leave();
}

// HYPOTHESIS: the directory's answer: reads the campaign each listed server published, keeps it with
// the server's address and time, and sorts the list. The symbol table's name for it, tBuffer's
// destructor, is wrong: it takes an argument and locks its object as a tOptex.
// FUNCTION: STARFLEETOP 0x005d6617
void fn_005d6617_owner::fn_005d6617( fn_005d6617_pointer request )
{
	tGuard guard( this );
	m_e4.fn_005d6ef7( request->m_30 );
	if( request->m_30 == 0 )
	{
		std::string name( typeid( tCampaignInfo ).name() );
		for( std::list<fn_006e87b0_object*>::iterator it = request->m_104.begin(); it != request->m_104.end(); ++it )
		{
			fn_006e87b0_object* entry = *it;
			if( entry->m_08 != 'S' )
				continue;

			fn_0045e63a_record record;
			record.m_178 = entry->fn_006e87b0();
			record.m_168 = entry->m_40;
			for( std::list<fn_005d913f_object>::iterator data = entry->m_54.begin(); data != entry->m_54.end(); ++data )
			{
				if( (*data).m00 == name )
				{
					{
						nDataStore::tBuffer buffer( 0 );
						fn_0046de63_object* block = (*data).m10;
						buffer.Write( (const byte*)( block ? block->m08 : 0 ), block ? block->m0c : 0 );
						nDataStore::tInput input( &buffer );
						input.AddFlags( nDataStore::tInput::kReadCRC | nDataStore::tInput::kValidateCRC | nDataStore::tInput::kReadVersion, true );
						input >> record;
					}
					m_4c.push_back( record );
					break;
				}
			}
		}
		std::sort( (fn_005d70c1_element*)m_4c.begin(), (fn_005d70c1_element*)m_4c.end(), fn_005d6852 );
		fn_005d60f0();
	}
	else
	{
		m_64.fn_005d6ef7( request->m_30 );
	}
	guard.Leave();
}

// HYPOTHESIS: two calls of 0x006e5790 that differ in its flag; neither class nor result is known.
class fn_006e5790_result
{
public:
	~fn_006e5790_result();

	char m_00[4];
};

class fn_005d6967_object
{
public:
	fn_006e5790_result fn_006e5790( int flag );
	fn_006e5790_result fn_005d6967();
	fn_006e5790_result fn_005d6980();
};

// FUNCTION: STARFLEETOP 0x005d6967
fn_006e5790_result fn_005d6967_object::fn_005d6967()
{
	return fn_006e5790( 0 );
}

// FUNCTION: STARFLEETOP 0x005d6980
fn_006e5790_result fn_005d6967_object::fn_005d6980()
{
	return fn_006e5790( 1 );
}

// HYPOTHESIS: the text at 0x008743a8, passed to 0x005d6353 as a string.
extern const char g_008743a8[];
unsigned char __fastcall fn_005da4a4( unsigned char* param_1 );

// HYPOTHESIS: a method of the same object as 0x005d6617, from the tOptex it locks at its start. The
// one stack argument the original pops is unused; its type is not known. The object at +0x180 has
// three byte getters, which the original's linker shares with other classes: they are called by the
// names they are claimed or declared with.
// FUNCTION: STARFLEETOP 0x005d6999
void fn_005d6617_owner::fn_005d6999( int )
{
	tGuard guard( this );
	if( m_180 && ( (fn_004d77ec_type*)m_180 )->fn_005da49d() == 1 )
	{
		if( m_180->fn_005da4a0() && fn_005da4a4( (unsigned char*)m_180 ) )
			m_165 = true;
		else
			m_165 = false;
		m_164 = false;
		fn_005d6353( g_008743a8 );
		fn_005d64f4();
	}
	guard.Leave();
}

// HYPOTHESIS: a reduced declaration of a tree: a node's three links.
struct fn_005d6b60_node
{
	fn_005d6b60_node* left;
	fn_005d6b60_node* parent;
	fn_005d6b60_node* right;
};

// HYPOTHESIS: the range erase of the tree whose single-node erase is 0x005d6c06.
class fn_005d6b60_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_005d6b60_node* n) : m_node(n) {}
		iterator operator++(int)
			{iterator tmp = *this; ((tTree_005ea14b::iterator*)this)->fn_005ea7c6(); return tmp; }
		bool operator!=(const iterator& other) const { return m_node != other.m_node; }
		fn_005d6b60_node* m_node;
	};

	~fn_005d6b60_tree();
	iterator fn_005d6b60(iterator first, iterator last);
	iterator fn_005d6c06(iterator where);
	void fn_005d6e66(fn_005d6b60_node* n);
	// HYPOTHESIS: 0x00556fd0 and 0x00558526 are the tree's left and right rotations.
	void fn_00556fd0(fn_005d6b60_node* n);
	void fn_00558526(fn_005d6b60_node* n);
	iterator begin() { return iterator(m_head->left); }

	char m_00[4];
	fn_005d6b60_node* m_head;
	fn_005d6b60_node* m_nil;
	char m_0c[4];
	long m_size;
};

// Defined in unsorted/fn_0045092A.cpp (0x00450bff).
template<> std::list<int>::iterator std::list<int>::erase( iterator _F, iterator _L );

// The library's list destructor over the layout of std::list<int>.
// FUNCTION: STARFLEETOP 0x005d6a72
fn_005d6a72_list::~fn_005d6a72_list()
{
	std::list<int>* list = (std::list<int>*)this;
	list->erase( list->begin(), list->end() );
	operator delete( (void*)m04 );
	m04 = 0, m08 = 0;
}

// FUNCTION: STARFLEETOP 0x005d6a9d
fn_005d6b60_tree::~fn_005d6b60_tree()
{
	fn_005d6b60(begin(), iterator(m_head));
	operator delete(m_head);
	m_head = 0, m_size = 0;
	operator delete(m_nil);
	m_nil = 0;
}

// The destructor 0x005d5482 is named for this instance of the template by the exe's RTTI.
#include "Common/Thread/Thread.h"

namespace WONAPI { enum WONStatus {}; }

// HYPOTHESIS: an owning pointer behind a flag, as 0x005d978b's object.
class fn_005d6b1f_object
{
public:
	~fn_005d6b1f_object();

	char m_flag;
	tInterlockedType< WONAPI::WONStatus >* m_value;
};

// HYPOTHESIS: the pointee's destructor is the body 0x005d5482, which the symbol table names for
// this tInterlockedType instance.
// MATCH-ONLY: written as a specialization so the assignment's body sits in this unit, with the
// destructor called by that name.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x005d6ad5
template<> std::auto_ptr<fn_005d4ee3_class>& std::auto_ptr<fn_005d4ee3_class>::operator=(
	const std::auto_ptr<fn_005d4ee3_class>& _Y ) throw()
{
	fn_005d4ee3_class* value = _Ptr;
	if( value != _Y._Ptr )
	{
		if( _Owns )
		{
			if( value )
			{
				reinterpret_cast< tInterlockedType< WONAPI::WONStatus >* >( value )->tInterlockedType< WONAPI::WONStatus >::~tInterlockedType();
				operator delete( value );
			}
		}
		_Owns = _Y._Owns;
		fn_005d4ee3_class* released = _Y._Ptr;
		const_cast< std::auto_ptr<fn_005d4ee3_class>& >( _Y )._Owns = false;
		_Ptr = released;
	}
	else if( _Y._Owns )
	{
		_Owns = true;
		const_cast< std::auto_ptr<fn_005d4ee3_class>& >( _Y )._Owns = false;
	}

	return *this;
}
#pragma inline_depth()

// MATCH-ONLY: exists only to make this unit emit the assignment above; not a function of the
// original.
#pragma inline_depth(0)
void fn_emit_005d6ad5( std::auto_ptr<fn_005d4ee3_class>* p, const std::auto_ptr<fn_005d4ee3_class>& q )
{
	*p = q;
}
#pragma inline_depth()

// MATCH-ONLY: with inlining off the template's inline destructor is called, not expanded.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x005d6b1f
fn_005d6b1f_object::~fn_005d6b1f_object()
{
	if( m_flag )
	{
		tInterlockedType< WONAPI::WONStatus >* value = m_value;
		if( value )
		{
			// MATCH-ONLY: a direct call, then the delete; `delete` would go through the vtable.
			value->tInterlockedType< WONAPI::WONStatus >::~tInterlockedType();
			operator delete( value );
		}
	}
}
#pragma inline_depth()

// HYPOTHESIS: a list's _Buynode, for a node of 0x1c bytes: the two links, then the value.
// FUNCTION: STARFLEETOP 0x005d6b3c
int* __stdcall fn_005d6b3c(int* a, int* b)
{
	int* node = (int*)operator new(0x1c);
	node[0] = (int)(a != 0 ? a : node);
	node[1] = (int)(b != 0 ? b : node);
	return node;
}

// FUNCTION: STARFLEETOP 0x005d6b60
fn_005d6b60_tree::iterator fn_005d6b60_tree::fn_005d6b60(iterator first, iterator last)
{
	if (m_size == 0 || first.m_node != m_head->left || last.m_node != m_head)
	{
		while (first != last)
			fn_005d6c06(first++);
		return first;
	}
	else
	{
		fn_005d6e66(m_head->parent);
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return begin();
	}
}

#include "unsorted/fn_00460b73_class.h"

// HYPOTHESIS: the vector's single-element insert, over the count insert at 0x00460ede.
// FUNCTION: STARFLEETOP 0x005d6bd4
fn_0045e63a_record* fn_005d6bd4_vector::fn_005d6bd4( fn_0045e63a_record* where, const fn_0045e63a_record& value )
{
	unsigned int offset = where - begin();
	((fn_00460b73_class*)this)->insert( where, 1, value );
	return begin() + offset;
}

#include "unsorted/fn_0055dd78_erase.h"

// HYPOTHESIS: the library's single-element tree erase, as 0x0055dd78; the node's colour is at +0x24.
// FUNCTION: STARFLEETOP 0x005d6c06
fn_005d6b60_tree::iterator fn_005d6b60_tree::fn_005d6c06(iterator where)
{
	FN_0055DD78_ERASE_BODY( fn_005d6b60_node, where, m_node, m_head, m_nil, m_size, 0x24, (void) 0 )
}

// FUNCTION: STARFLEETOP 0x005d6e66
void fn_005d6b60_tree::fn_005d6e66(fn_005d6b60_node* n)
{
	for (fn_005d6b60_node* p = n; p != m_nil; n = p)
	{
		fn_005d6e66(p->right);
		p = p->left;
		operator delete(n);
	}
}

// HYPOTHESIS: the view of the tree object that 0x005d6e96 initializes (the library's _Init, with a
// nil node per tree): a node of 0x28 bytes, the colour at +0x24 and the nil flag at +0x25.
struct fn_005d6e96_tree
{
	struct node
	{
		node* _Left;
		node* _Parent;
		node* _Right;
		char _Value[0x18];
		char _Color;
		char _Isnil;
	};

	char m00[0x4];
	node* _Head;
	node* _Nil;
	char m0c[0x4];
	unsigned int _Size;

	node*& _Lmost() { return _Head->_Left; }
	node*& _Rmost() { return _Head->_Right; }
	node* _Buynode( node* _Parg, char _Carg )
		{node* _S = (node*)operator new( sizeof( node ) );
		_S->_Parent = _Parg;
		_S->_Color = _Carg;
		_S->_Isnil = 0;
		return _S; }
};

// FUNCTION: STARFLEETOP 0x005d6e96
void fn_005e9771_object::fn_005d6e96()
{
	fn_005d6e96_tree* tree = (fn_005d6e96_tree*)this;
	tree->_Nil = tree->_Buynode( 0, 1 );
	tree->_Nil->_Isnil = 1;
	tree->_Nil->_Left = 0, tree->_Nil->_Right = 0;
	tree->_Head = tree->_Buynode( tree->_Nil, 0 );
	tree->_Lmost() = tree->_Head, tree->_Rmost() = tree->_Head;
	tree->_Size = 0;
}

// MATCH-ONLY: serves the tInterlockedScalar<WONAPI::WONStatus> deleting destructor and the
// destructor it calls; the explicit specialization gives the claims a definition in this unit.
// FUNCTION: STARFLEETOP 0x005d6fab
// FUNCTION: STARFLEETOP 0x005d6ee6
template<>
inline tInterlockedScalar< WONAPI::WONStatus >::~tInterlockedScalar()
{
}

template class tInterlockedScalar< WONAPI::WONStatus >;

// Names from the exe's RTTI; the members are not recovered.
class tWONInterSwitchConnection;
// HYPOTHESIS: the logon object the callback calls; only that its class is complete matters here.
class tWonLogon {};

namespace WONAPI { class RefCount
	{
	public:
		RefCount() {}
		virtual ~RefCount() {}
	};
}

// HYPOTHESIS: the callback adds nothing its destructor must end; its base is RefCount.
template< class tnObject, class tnArgument >
class tWONMemberCallback : public WONAPI::RefCount
{
public:
	tWONMemberCallback() {}
	~tWONMemberCallback();
	void fn_005d6f55( tnArgument argument );

	// HYPOTHESIS: the reference count of RefCount, the object, and the member called on it.
	long m_count;
	tnObject* m_object;
	void (tnObject::*m_method)( tnArgument );
};

// MATCH-ONLY: as above, for the callback's deleting destructor.
// FUNCTION: STARFLEETOP 0x005d6fc7
// FUNCTION: STARFLEETOP 0x005d6fe3
template<>
inline tWONMemberCallback< tWONInterSwitchConnection, WONAPI::SmartPtr< WONAPI::AsyncOp > >::~tWONMemberCallback()
{
}

template class tWONMemberCallback< tWONInterSwitchConnection, WONAPI::SmartPtr< WONAPI::AsyncOp > >;

// FUNCTION: STARFLEETOP 0x005d6ef4
void tEntity::vfunction22(unsigned aIndex, void *aRecord)
{
}

// HYPOTHESIS: the status's setter under its guard, over the SDK's tInterlockedType::SetVal; the
// name is not known.
// FUNCTION: STARFLEETOP 0x005d6ef7
long fn_005d6ef7_object::fn_005d6ef7( long value )
{
	tResourceGuard::tGuard guard( fResourceGuard );
	return SetVal( value );
}

// HYPOTHESIS: the callback's call of its member; the name is not known.
// FUNCTION: STARFLEETOP 0x005d6f55
template<> void tWONMemberCallback< tWonLogon, WONAPI::SmartPtr< WONAPI::AsyncOp > >::fn_005d6f55( WONAPI::SmartPtr< WONAPI::AsyncOp > argument )
{
	( m_object->*m_method )( argument );
}

// HYPOTHESIS: a string class laid out as the library's basic_string (pointer at +4, length at +8),
// with its own empty string; its compare(const string&), which calls the four-argument compare.
extern const char g_007b1d14;

class fn_005d6fea_String
{
public:
	const char* c_str() const { return m_ptr == 0 ? &g_007b1d14 : m_ptr; }
	unsigned int size() const { return m_len; }
	int fn_005d700c(unsigned int pos, unsigned int n, const char* s, unsigned int count) const;
	int fn_005d6fea(const fn_005d6fea_String& other) const;
	char m_00[4];
	const char* m_ptr;
	unsigned int m_len;
};

// FUNCTION: STARFLEETOP 0x005d6fea
int fn_005d6fea_String::fn_005d6fea(const fn_005d6fea_String& other) const
{
	return fn_005d700c(0, m_len, other.c_str(), other.size());
}

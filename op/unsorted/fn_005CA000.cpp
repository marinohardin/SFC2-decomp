// Unit:      unsorted/fn_005CA000.cpp
// Functions: 0x005ca06f to 0x005cadd3, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <functional>
#include <map>
#include <new>
#include <ostream>
#include <stdlib.h>
#include <string.h>
#include <vector>

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tChatChannel.h"
#include "unsorted/fn_005717f7_vector.h"
#include "Common/Crypto/CRC32.h"
#include "Common/Log/LogStream.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_00402b73_Src.h"
#include "unsorted/fn_00591764_owner.h"
#include "unsorted/fn_005c954a_owner.h"
#include "unsorted/fn_005c9767_owner.h"
#include "unsorted/fn_005c97f4_owner.h"
#include "unsorted/fn_005c98fa_owner.h"
#include "unsorted/fn_0052aad3_Iterator.h"
#include "unsorted/fn_0055e1fd_elem.h"

#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/nChat__tChannelSeed.h"
#include "unsorted/tChatCtlrS.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tMetaMapControl.h"
#include "unsorted/tSpecEntry.h"
#include "unsorted/fn_0041a7d6_use_facet.h"
extern "C" int atexit(void (*func)(void));

// Defined below, at 0x005cacee.
namespace std
{
bool __cdecl operator==(const char* _L, const string& _R);
}

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8).
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/fn_005BD000.cpp).
// HYPOTHESIS: it belongs in Common/Thread/Optex.h, shared by the units, once they can move.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave)
		fOptex->Leave();
}

// MATCH-ONLY: inline in the SDK, as in unsorted/fn_005C9000.cpp; the throw() keeps no unwind state
// for the guard's release.
inline void tOptex::Leave() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections)
			::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
		else if (--fpSharedInfo->fRecurseCount > 0)
			::InterlockedDecrement(&fpSharedInfo->fLockCount);
		else {
			fpSharedInfo->fThreadId = 0;
			if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
				::SetEvent(fEvent);
		}
	}
}

int fn_006c2840(int a1);
void fn_005ca57f(void* chat, int success, const char* channel, void* param);
// HYPOTHESIS: a C library call that enters a chat channel; parameter types are inferred from the pushes.
extern "C" void fn_006c2890(int a1, const char* channel, int a3, void* a4,
	void (*callback)(void*, int, const char*, void*), void* param, int a7);

// FUNCTION: STARFLEETOP 0x005ca06f
void fn_005c9767_owner::fn_005ca06f(int a1, nChat::tChannelSeed & seed)
{
	tOptex::tGuard guard(&m_14c);
	fn_006c2890(a1, seed.fn_005c8ab2().c_str(), 0, &m_4c, fn_005ca57f, this, 1);
}

// HYPOTHESIS: the callbacks handed to 0x006c2710, with the object they are handed in the last word;
// the one that is set is an empty function, folded at 0x005d80e0. Their parameters are not known.
struct fn_005ca0ea_callbacks
{
	void	(*m_00)( void* );
	void	(*m_04)( void* );
	void	(*m_08)( void* );
	void	(*m_0c)( void* );
	void*	m_10;
};

void fn_005d80e0( void* );
long __fastcall fn_005c7fb7( tCurrentTime* param_1 );
// HYPOTHESIS: two callbacks, handed over by address; the first one's parameter names are inferred.
void fn_005ca457( const void* chat, int success );
void fn_005ca48e( int chat, int a2, const char* nick, void* param );
// HYPOTHESIS: a C library call that connects to the chat server; parameter types are inferred
// from the pushes.
extern "C" long fn_006c2710( const char* server, long port, const char* a3, const char* a4,
	const char* a5, fn_005ca0ea_callbacks* callbacks,
	void (*a7)( int, int, const char*, void* ), void (*a8)( const void*, int ), void* param, int a10 );

// Reads the nChat::tServerInfo at +0x7c, whose getters are folded with other classes' and are
// called by the names they are claimed with.
// FUNCTION: STARFLEETOP 0x005ca0ea
long fn_005c954a_owner::fn_005ca0ea()
{
	fn_005ca0ea_callbacks callbacks;
	memset( &callbacks, 0, sizeof( callbacks ) );
	callbacks.m_08 = fn_005d80e0;
	callbacks.m_10 = this;
	return fn_006c2710( ( (const std::string*)( (c_00427db2*)m_7c )->fn_0055e60f() )->c_str(),
		fn_005c7fb7( (tCurrentTime*)m_7c ),
		( (tSpecEntry*)m_7c )->fn_0055d2b3().c_str(),
		( (const std::string*)( (fn_00591764_owner*)m_7c )->fn_00591764() )->c_str(),
		( (const std::string&)( (tMovementArrow*)m_7c )->fn_005eae6e() ).c_str(),
		&callbacks, fn_005ca48e, fn_005ca457, this, 1 );
}

// HYPOTHESIS: the object's class is unknown; 0x005ca342 takes five dword arguments, of which the
// second, third and fourth are used as strings.
class fn_005ca342_owner
{
public:
	void fn_005ca193(bool a1, const std::string& a2);
	void fn_005ca342(int a1, int a2, int a3, int a4, int a5);

	char	pad00[0xf0];
	std::string	m_f0;
	std::string	m_100;
	std::string	m_110;
	fn_0055e1fd_elem	m_120;
};

// HYPOTHESIS: the string is handed to 0x0055e1fd by address, as the int its other caller's
// declaration takes.
// FUNCTION: STARFLEETOP 0x005ca193
void fn_005ca342_owner::fn_005ca193(bool a1, const std::string& a2)
{
	*m_120.fn_0055e1fd((int)&a2) = a1;
}

// FUNCTION: STARFLEETOP 0x005ca1ab
unsigned long tChatCtlrS::fn_005ca1ab( const std::string& name )
{
	char* buffer = new char[name.size()];
	strncpy( buffer, name.c_str(), name.size() );
	tCRC32 crc;
	unsigned long result = crc.UpdateCRC( tCRC32::kDefaultSeed, buffer, name.size() );
	delete[] buffer;
	return result;
}

// FUNCTION: STARFLEETOP 0x005ca22f
void fn_005c9767_owner::fn_005ca22f(int a1)
{
	tOptex::tGuard guard(&m_14c);
	fn_0052aad3_Iterator it;
	for (it.ptr = m_c->left; it.ptr != m_c; it.fn_0052aad3())
		fn_006c2840(*(int*)((char*)it.ptr + 0xc));
}

// HYPOTHESIS: a C library call that sends a chat channel a message; parameter types are inferred
// from the pushes.
extern "C" void fn_006c2950( int32 chat, const char* channel, const char* message, int a4 );

// FUNCTION: STARFLEETOP 0x005ca294
void tChatCtlrS::fn_005ca294( int32u context )
{
	tOptex::tGuard guard( &m_14c );
	int count = 0;
	fn_0052aad3_Iterator it;
	for ( it.ptr = (fn_0052aad3_Node*)m_008.m_head->left; it.ptr != (fn_0052aad3_Node*)m_008.m_head; it.fn_0052aad3() )
	{
		// The node's value: the chat connection and the vector of its channel seeds.
		std::vector<nChat::tChannelSeed*>::iterator seed = ( (std::vector<nChat::tChannelSeed*>*)( (char*)it.ptr + 0x10 ) )->begin();
		for ( ; seed != ( (std::vector<nChat::tChannelSeed*>*)( (char*)it.ptr + 0x10 ) )->end(); ++seed )
		{
			fn_006c2950( *(int32*)( (char*)it.ptr + 0xc ), (*seed)->fn_005c8ab2().c_str(), "SystemServerWaveFormInterval", 2 );
			++count;
		}
	}
}

// FUNCTION: STARFLEETOP 0x005ca342
void fn_005ca342_owner::fn_005ca342(int a1, int a2, int a3, int a4, int a5)
{
	switch (a5)
	{
	case 2:
		if ((const char*)a2 == ((fn_005c97f4_owner*)this)->fn_005c97f4(m_f0))
		{
			if ((const char*)a4 == m_100)
				fn_005ca193(1, std::string((const char*)a3));
			else if ((const char*)a4 == m_110)
				fn_005ca193(0, std::string((const char*)a3));
		}
		break;
	}
}

// HYPOTHESIS: a C library call that changes a chat connection's nick (it formats "NICK :%s").
extern "C" void fn_006c2750( int chat, const char* nick );

// MATCH-ONLY: declares the specialization defined at 0x005ca5da ahead of its first use.
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<(const void *_X);

// HYPOTHESIS: reports how the connection to the chat server went.
// FUNCTION: STARFLEETOP 0x005ca457
void fn_005ca457( const void* chat, int success )
{
	if( success )
		nLog::info << "Chat relay CONNECTED to IRC Server with object: " << chat << nLog::report;
	else
		nLog::error << "Chat relay FAILED TO CONNECT to IRC Server with object: " << chat << nLog::report;
}

// HYPOTHESIS: the chat library's callback for a nick it could not use: tries it again with a number
// behind it.
// FUNCTION: STARFLEETOP 0x005ca48e
void fn_005ca48e( int chat, int a2, const char* nick, void* param )
{
	std::string name( nick );
	char buffer[128];
	name += std::string( _itoa( (*( (fn_005c98fa_owner*)param )->fn_005c98fa())++, buffer, 10 ) );
	fn_006c2750( chat, name.c_str() );
}

// FUNCTION: STARFLEETOP 0x005ca563
void fn_005ca563(int a1, int a2, int a3, int a4, int a5, fn_005ca342_owner* object)
{
	object->fn_005ca342(a1, a2, a3, a4, a5);
}

// FUNCTION: STARFLEETOP 0x005ca57f
void fn_005ca57f(void* chat, int success, const char* channel, void* param)
{
	if (success) {
		nLog::info << "Created chat channel: " << channel << nLog::report;
		((fn_005c9767_owner*)param)->fn_005c95e7(channel);
	} else {
		nLog::error << "FAILED to create chat channel: " << channel << nLog::report;
	}
}



// std::ostream::operator<<(const void*), out of line, as the library header writes it (the call goes
// through num_put's vtable +0x4, do_put for const void*).
// MATCH-ONLY: getloc and use_facet are called by the names they are claimed under, as in 0x0053baaf.
// FUNCTION: STARFLEETOP 0x005ca5da
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<(const void *_X)
{
	iostate _St = goodbit;
	const sentry _Ok(*this);
	if (_Ok)
		{const _Nput& _Fac = fn_0041a7d6(((const fn_00402b73_Src *)((const char *)this + (*(const int **)this)[1]))->fn_00402b73(), (_Nput *)0, true);
		_TRY_IO_BEGIN
		if (_Fac.put(_Iter(rdbuf()), *this, fill(), _X).failed())
			_St |= badbit;
		_CATCH_IO_END}
	setstate(_St);
	return (*this);
}

// MATCH-ONLY: never called; it makes the compiler emit the operator above out of line.
void fn_005ca5da_use( std::ostream& stream, const void* value )
{
	stream << value;
}

#include "unsorted/fn_005ca6ed_map.h"













// FUNCTION: STARFLEETOP 0x005ca6ed
fn_005717f7_vector& fn_005ca6ed_map::fn_005ca6ed(const long& key)
{
	iterator it = insert(value_type(key, std::vector<fn_005ca6ed_object*>())).first;
	// MATCH-ONLY: the cast, as in 0x005719df.
	return *(fn_005717f7_vector*)&(*it).second;
}

#include "unsorted/fn_005ca79e_tree.h"


































// HYPOTHESIS: that tree's destructor.
// FUNCTION: STARFLEETOP 0x005ca766
fn_005ca79e_tree::~fn_005ca79e_tree()
{
	fn_005ca79e(begin(), iterator(m_head));
	::operator delete(m_head);
	m_head = 0, m_size = 0;
	::operator delete(m_nil);
	m_nil = 0;
}

// FUNCTION: STARFLEETOP 0x005ca79e
fn_005ca79e_tree::iterator fn_005ca79e_tree::fn_005ca79e(iterator first, iterator last)
{
	if (m_size == 0 || first.m_node != m_head->left || last.m_node != m_head)
	{
		while (first != last)
			fn_005ca8ad(first++);
		return first;
	}
	else
	{
		fn_005cab18(m_head->parent);
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return begin();
	}
}

// The game's out-of-line copy of the library's tree insert, for the map of 0x005ca6ed.
// HYPOTHESIS: the key is compared unsigned, so the original's key type is an unsigned one; 0x0042dcfb is
// the iterator's decrement and 0x005cab50 the insert step, both on the reduced tree above.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; the nil node and _Multi
// are read from the object (+0x8, +0xc), where the original's library kept them.
// FUNCTION: STARFLEETOP 0x005ca812
template<> std::_Tree<long, std::pair<const long, std::vector<fn_005ca6ed_object*> >, std::map<long, std::vector<fn_005ca6ed_object*>, fn_005ca6ed_less>::_Kfn, fn_005ca6ed_less, std::allocator<std::vector<fn_005ca6ed_object*> > >::_Pairib std::_Tree<long, std::pair<const long, std::vector<fn_005ca6ed_object*> >, std::map<long, std::vector<fn_005ca6ed_object*>, fn_005ca6ed_less>::_Kfn, fn_005ca6ed_less, std::allocator<std::vector<fn_005ca6ed_object*> > >::insert( const value_type& _V )
{
	fn_005ca79e_tree* tree = (fn_005ca79e_tree*)this;
	const unsigned long& v = (const unsigned long&)_V;
	fn_005ca79e_node* x = tree->m_head->parent;
	fn_005ca79e_node* y = tree->m_head;
	bool less = true;
	while ( x != tree->m_nil )
	{
		y = x;
		less = v < x->key;
		x = less ? x->left : x->right;
	}
	if ( tree->m_0c[0] )
		return ( _Pairib( iterator( (_Nodeptr)tree->fn_005cab50( x, y, v ).m_node ), true ) );
	fn_005ca79e_tree::iterator p = fn_005ca79e_tree::iterator( y );
	if ( !less )
		;
	else if ( p.m_node == tree->m_head->left )
		return ( _Pairib( iterator( (_Nodeptr)tree->fn_005cab50( x, y, v ).m_node ), true ) );
	else
		p.fn_0042dcfb();
	if ( p.m_node->key < v )
		return ( _Pairib( iterator( (_Nodeptr)tree->fn_005cab50( x, y, v ).m_node ), true ) );
	return ( _Pairib( iterator( (_Nodeptr)p.m_node ), false ) );
}

// MATCH-ONLY: the original's library's _Min and _Max, which stop at a node's nil flag (+0x21);
// the toolchain's compare with a static nil node instead. Left is at +0x0, right at +0x8.
template<class _Np> inline _Np fn_TreeMin( _Np _P )
{
	while ( !*( (char*)*(_Np*)_P + 0x21 ) )
		_P = *(_Np*)_P;
	return ( _P );
}

template<class _Np> inline _Np fn_TreeMax( _Np _P )
{
	while ( !*( (char*)*( (_Np*)_P + 2 ) + 0x21 ) )
		_P = *( (_Np*)_P + 2 );
	return ( _P );
}

// HYPOTHESIS: the value the destructor at 0x00571ade belongs to (long key, vector at +4), declared
// in unsorted/fn_00571ade_pair.h; the key and compare of its tree are not shown by the erase.
#include "unsorted/fn_00571ade_pair.h"





struct fn_005ca8ad_kfn
{
	const long& operator()(const fn_00571ade_pair& _X) const
		{return (_X.first); }
};

// HYPOTHESIS: the library's single-element tree erase, for the tree of that value.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005ca8ad
template<> std::_Tree<long, fn_00571ade_pair, fn_005ca8ad_kfn, std::less<long>, std::allocator<fn_00571ade_pair> >::iterator std::_Tree<long, fn_00571ade_pair, fn_005ca8ad_kfn, std::less<long>, std::allocator<fn_00571ade_pair> >::erase( iterator _P )
{
	// MATCH-ONLY: the nil node is read from the object (+0x8) and a node's nil flag from +0x21,
	// where the original's library kept them; the toolchain's xtree has neither.
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == *(_Nodeptr*)( (char*)this + 8 ) )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == *(_Nodeptr*)( (char*)this + 8 ) )
		_X = _Left( _Y );
	else
		_Y = fn_TreeMin( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( *( (char*)_Y + 0x20 ), *( (char*)_Z + 0x20 ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == *(_Nodeptr*)( (char*)this + 8 ) )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = fn_TreeMin( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == *(_Nodeptr*)( (char*)this + 8 ) )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = fn_TreeMax( _X );
	}
	// MATCH-ONLY: the colour is a byte at +0x20 (red 0, black 1) and the size sits at +0x10 in the
	// original's library.
	if ( *( (char*)_Y + 0x20 ) == 1 )
	{
		for ( ; _X != _Root() && *( (char*)_X + 0x20 ) == 1; _X = _Parent( _X ) )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( *( (char*)_W + 0x20 ) == 0 )
				{
					*( (char*)_W + 0x20 ) = 1;
					*( (char*)_Parent( _X ) + 0x20 ) = 0;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( *( (char*)_Left( _W ) + 0x20 ) == 1 && *( (char*)_Right( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_W + 0x20 ) = 0;
					continue;
				}
				else if ( *( (char*)_Right( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_Left( _W ) + 0x20 ) = 1;
					*( (char*)_W + 0x20 ) = 0;
					_Rrotate( _W );
					_W = _Right( _Parent( _X ) );
				}
				*( (char*)_W + 0x20 ) = *( (char*)_Parent( _X ) + 0x20 );
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Right( _W ) + 0x20 ) = 1;
				_Lrotate( _Parent( _X ) );
				break;
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( *( (char*)_W + 0x20 ) == 0 )
				{
					*( (char*)_W + 0x20 ) = 1;
					*( (char*)_Parent( _X ) + 0x20 ) = 0;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( *( (char*)_Right( _W ) + 0x20 ) == 1 && *( (char*)_Left( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_W + 0x20 ) = 0;
					continue;
				}
				else if ( *( (char*)_Left( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_Right( _W ) + 0x20 ) = 1;
					*( (char*)_W + 0x20 ) = 0;
					_Lrotate( _W );
					_W = _Left( _Parent( _X ) );
				}
				*( (char*)_W + 0x20 ) = *( (char*)_Parent( _X ) + 0x20 );
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Left( _W ) + 0x20 ) = 1;
				_Rrotate( _Parent( _X ) );
				break;
			}
		*( (char*)_X + 0x20 ) = 1;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--*(size_type*)( (char*)this + 0x10 );
	return ( _P );
}

// The subtree erase of that tree; a node's value sits at +0xc.
// FUNCTION: STARFLEETOP 0x005cab18
void fn_005ca79e_tree::fn_005cab18(fn_005ca79e_node* node)
{
	for (fn_005ca79e_node* next = node; next != m_nil; node = next)
	{
		fn_005cab18(next->right);
		next = next->left;
		((fn_00571ade_pair*)((char*)node + 0xc))->~fn_00571ade_pair();
		::operator delete(node);
	}
}

struct fn_005cad11_value;
void fn_005cad11(fn_005cad11_value* dest, const fn_005cad11_value& src);

// HYPOTHESIS: the library's tree insert step (link and rebalance), as 0x004c6f38. The last argument
// is the whole value, declared here by the key it starts with.
// FUNCTION: STARFLEETOP 0x005cab50
fn_005ca79e_tree::iterator fn_005ca79e_tree::fn_005cab50(fn_005ca79e_node* x, fn_005ca79e_node* y, const unsigned long& v)
{
	fn_005ca79e_node* z = (fn_005ca79e_node*)::operator new(sizeof(fn_005ca79e_node));
	z->parent = y;
	z->color = 0;
	z->isnil = 0;
	z->left = m_nil;
	z->right = m_nil;
	fn_005cad11((fn_005cad11_value*)&z->key, (const fn_005cad11_value&)v);
	++m_size;
	if (y == m_head || x != m_nil || v < y->key)
	{
		y->left = z;
		if (y == m_head)
		{
			m_head->parent = z;
			m_head->right = z;
		}
		else if (y == m_head->left)
			m_head->left = z;
	}
	else
	{
		y->right = z;
		if (y == m_head->right)
			m_head->right = z;
	}
	for (x = z; x != m_head->parent && x->parent->color == 0; )
		if (x->parent == x->parent->parent->left)
		{
			y = x->parent->parent->right;
			if (y->color == 0)
			{
				x->parent->color = 1;
				y->color = 1;
				x->parent->parent->color = 0;
				x = x->parent->parent;
			}
			else
			{
				if (x == x->parent->right)
				{
					x = x->parent;
					fn_00556fd0(x);
				}
				x->parent->color = 1;
				x->parent->parent->color = 0;
				fn_00558526(x->parent->parent);
			}
		}
		else
		{
			y = x->parent->parent->left;
			if (y->color == 0)
			{
				x->parent->color = 1;
				y->color = 1;
				x->parent->parent->color = 0;
				x = x->parent->parent;
			}
			else
			{
				if (x == x->parent->left)
				{
					x = x->parent;
					fn_00558526(x);
				}
				x->parent->color = 1;
				x->parent->parent->color = 0;
				fn_00556fd0(x->parent->parent);
			}
		}
	m_head->parent->color = 1;
	return iterator(z);
}

// HYPOTHESIS: another instantiation of the SDK's tSingleAccessWrapper destructor, whose Delete is
// shared with the one at 0x005bd28c through identical code folding; the instantiation written
// here is arbitrary.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// MATCH-ONLY: the cast names the folded Delete by its one symbol.
// FUNCTION: STARFLEETOP 0x005cac94
template<> tSingleAccessWrapper<int>::~tSingleAccessWrapper()
{
	reinterpret_cast<tSingleAccessWrapper<std::vector<tChatChannel> >*>(this)->Delete();
}

// HYPOTHESIS: another instantiation of the SDK's tAccessPointer destructor (it calls the folded Done
// and destroys a tOptex at +0x0); the instantiation written here is arbitrary.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; the cast names the
// folded Done by its one symbol.
// FUNCTION: STARFLEETOP 0x005cacc3
template<> tAccessPointer<int, tSingleAccessWrapper<int> >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// The game's out-of-line copy of the library's std::operator==( const char*, const std::string& ); its
// compare is the copy 0x004067db.
// MATCH-ONLY: written as a plain overload, which VC6 gives the instance's symbol, so the copy's body
// sits in this unit (VC6 cannot resolve the specialization).
namespace std
{
// FUNCTION: STARFLEETOP 0x005cacee
bool __cdecl operator==(const char* _L, const string& _R)
{
	return ( _R.compare(_L) == 0 );
}
}

#include "unsorted/fn_00571b81_vector.h"

// HYPOTHESIS: a 4-byte key and that vector, as a tree's value.
struct fn_005cad11_value
{
	long m_00;
	fn_00571b81_vector m_04;
};

// HYPOTHESIS: the library's construct helper held out of line for this value, as 0x005a2162.
// FUNCTION: STARFLEETOP 0x005cad11
void fn_005cad11(fn_005cad11_value* dest, const fn_005cad11_value& src)
{
	new ((void*)dest) fn_005cad11_value(src);
}

// The SDK's tAccessPointer constructor, held out of line for the vector wrapper.
// HYPOTHESIS: the instantiation is the one the symbol table gives.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit. The lock's use is
// passed here, where Optex.h gives its constructor another default.
// FUNCTION: STARFLEETOP 0x005cad49
template<> tAccessPointer<std::vector<int>, tSingleAccessWrapper<std::vector<int> > >::tAccessPointer( std::vector<int>* pointer, const tSingleAccessWrapper<std::vector<int> >* pointerGuard )
	: fAccess( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() ),
	  fPointer( pointer ),
	  fPointerGuard( pointerGuard )
{
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005cadbb
void fn_005cadbb()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005cadc7
void fn_005cadc7()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005cadd3
void fn_005cadd3()
{
	atexit(fn_004bd431);
}

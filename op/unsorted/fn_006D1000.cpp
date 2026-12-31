// Unit:      unsorted/fn_006D1000.cpp
// Functions: 0x006d1030 to 0x006d1fa0, 33 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: these members of basic_string are called, never emitted here
#define XSTRING_OUT_OF_LINE_TIDY
#define WONAPI_SOCKETOP_DTOR_DECLARED
#define WONAPI_RECVMSGOP_MEMBERS
#define TREF_006E15B0_EXPANDED
#define WONAPI_SOCKETOP_SMALL_MEMBERS
#define fn_006e19b0_object_ALL_MEMBERS
#include "unsorted/fn_0041a2f0_ostream.h"
#include <string>

// MATCH-ONLY: the library's constructor from text, with the call of _Tidy( false ) that 0x006d1ad0 keeps
// where the header's _Tidy() is expanded.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string( const char* _S, const std::allocator<char>& _Al )
	: allocator( _Al )
{
	_Tidy( false ), assign( _S );
}

#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/tObject_006e3240.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_006d3ad0_Tree.h"
#include "unsorted/fn_006e3730_object.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006e7f40_object.h"
#include "unsorted/fn_006cf2d0_object.h"
#include "unsorted/tAsset.h"
#include "unsorted/fn_006e19b0_object.h"

#include "unsorted/WONAPI__AsyncSocket.h"
#include "unsorted/fn_006cdd40_owner.h"
#include "unsorted/fn_006cdf80_owner.h"














// Keeps the received bytes as the message and passes it to the socket.
// FUNCTION: STARFLEETOP 0x006d1030
int WONAPI::RecvMsgOp::fn_006d1030()
{
	field_9c = fn_006ced70();
	return reinterpret_cast< WONAPI::AsyncSocket* >( field_4c.get() )->fn_006cde10( field_9c );
}

// HYPOTHESIS: an operation derived from the class of 0x006e0520, with two more slots and a flag.
class fn_006d1500_operation : public fn_006e0520_owner
{
public:
	virtual int fn_vfunction3();
	virtual int fn_vfunction4();

	bool field_3c;
};

// Goes on with the receive; the message's length is read first.
// FUNCTION: STARFLEETOP 0x006d10f0
int WONAPI::RecvMsgOp::fn_006d10f0()
{
	int result = fn_006d0880();
	if( result == 0 )
	{
		if( field_a0 == 1 )
			return fn_006d0ed0();
		return fn_006d1030();
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x006d1120
int WONAPI::SendBytesOp::fn_006d1120()
{
	reinterpret_cast< fn_006e19b0_object& >( field_54 ).fn_006e1d10();
	return reinterpret_cast< fn_006d1500_operation* >( this )->fn_vfunction4();
}

// Sends the bytes that are left. Ends with an error, or with 100001 (the socket would block) when the
// operation has no time left.
// FUNCTION: STARFLEETOP 0x006d1140
int WONAPI::SendBytesOp::fn_006d1140()
{
	// MATCH-ONLY: the member as the reader it is, without a reference: the original reads the data and
	// the size through this.
#define reader reinterpret_cast< fn_006e19b0_object& >( field_54 )
	while( reader.m00 < reader.m08 )
	{
		reinterpret_cast< fn_006cdf80_owner* >( field_4c.get() )->fn_006ce5f0(
			reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e0920() );
		int sent = 0;
		unsigned long size = reader.m08;
		const char* data = reader.m04;
		int result = reinterpret_cast< fn_006cdf80_owner* >( field_4c.get() )->fn_006ce750(
			data + reader.m00, size - reader.m00, &sent );
		if( sent > 0 )
			reader.fn_006e1700( sent );
		if( result != 100001 )
			return result;
		if( reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e0920() == 0 )
			return 100001;
	}
	return 0;
#undef reader
}

// Starts from the message as it was given, lets the socket's entries work on it and sends what they leave.
// FUNCTION: STARFLEETOP 0x006d11e0
int WONAPI::SendMsgOp::fn_006d11e0()
{
	tRef_006e15b0& message = reinterpret_cast< tRef_006e15b0& >( field_60 );
	message = reinterpret_cast< tRef_006e15b0& >( field_64 );
	int result = reinterpret_cast< fn_006cdd40_owner* >( field_4c.get() )->fn_006cdeb0( reinterpret_cast< int >( &message ) );
	if( result != 0 )
		return result;
	reinterpret_cast< fn_006e19b0_object& >( field_54 ).fn_006e16e0(
		message.get() ? message.get()->m08 : 0, message.get() ? message.get()->m0c : 0 );
	return reinterpret_cast< fn_006d1500_operation* >( this )->fn_vfunction4();
}

void fn_006d14e0( fn_006e0520_owner* op );

void fn_006d14c0( fn_006e0520_owner* op );

// Runs the operation; one that stays pending is handed to the thread or waited for.
// FUNCTION: STARFLEETOP 0x006d1270
void WONAPI::SocketOp::fn_006d1270()
{
	fn_006d1500_operation* self = reinterpret_cast< fn_006d1500_operation* >( this );
	if( !field_4c.get() )
		self->fn_006e0530( 0x186b1 );
	int result = self->fn_vfunction3();
	if( result != 0x186a1 )
		self->fn_006e0530( result );
	else if( self->m2c == 1 )
		fn_006d14c0( reinterpret_cast< fn_006e0520_owner* >( this ) );
	else
		self->fn_006e0530( self->fn_vfunction4() );
}

// FUNCTION: STARFLEETOP 0x006d12c0
void WONAPI::SocketOp::fn_006d12c0()
{
	if( field_3c )
		fn_006d14e0( reinterpret_cast< fn_006e0520_owner* >( this ) );
}

// HYPOTHESIS: an object that runs a thread of its own; the slots' meaning follows from their
// callers here. The second slot is called with 1 and no test for null.
class fn_006d1450_object
{
public:
	virtual void fn_vfunction0();
	virtual void fn_vfunction1( int flag );
	virtual void fn_vfunction2();
	virtual void fn_vfunction3( fn_006e0520_owner* op );
	virtual void fn_vfunction4( fn_006e0520_owner* op );	// HYPOTHESIS: the parameter's type
	virtual void fn_vfunction5( unsigned long milliseconds );

	long field_04;
	long field_08;
	HANDLE field_0c;
	DWORD field_10;
	bool field_14;
};

extern fn_006d1450_object* g_00c7ed84;

unsigned long fn_0073a7ea( void (*entry)( void* ), unsigned stack, void* argument );
void fn_006d1310( void* object );

// Sets the current object and starts its thread when asked to.
// FUNCTION: STARFLEETOP 0x006d12d0
void fn_006d12d0( bool start, fn_006d1450_object* object )
{
	g_00c7ed84 = object;
	if( start && object->field_14 )
	{
		object->field_14 = false;
		object->field_0c = reinterpret_cast< HANDLE >( fn_0073a7ea( fn_006d1310, 0, object ) );
	}
}

#include "Common/Log/LogStream.h"

// The call stack recorded with the last exception (Common/FunctionWrapper.cpp).
namespace nFunctionWrapper
{
	std::string GetExceptionCallstack();
}
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Clear)();	// MATCH-ONLY: the SDK's empty nFunctionWrapper::ClearExceptionCallstack, folded with LogThreadEvent (0x006c9980)

// MATCH-ONLY: the string inserter as the original's library writes it (the out-of-line copy is
// 0x00404e8a), inlined below; as in Common/Thread/Thread.cpp.
inline std::ostream& operator<<( std::ostream& stream, const std::string& text )
{
	for( size_t i = 0; i < text.size(); ++i )
	{
		if( std::char_traits<char>::eq_int_type( std::char_traits<char>::eof(), stream.rdbuf()->sputc( text[i] ) ) )
			break;
	}
	return stream;
}

// MATCH-ONLY: the library's string with its destructor written out, which 0x006d1310 expands; 0x006d1ad0
// calls _Tidy instead, and with its body in sight VC6 emits a copy of it (0x005da20a is built for size).
class fn_006d1310_text
{
public:
	// MATCH-ONLY: the function that returns the string takes its address by hand; as its own return type
	// VC6 copies this class.
	typedef void (*iCallstack)( fn_006d1310_text* );
	fn_006d1310_text( iCallstack callstack ) { callstack( this ); }
	~fn_006d1310_text()
	{
		if( m_ptr == 0 )
			;
		else if( refcnt( m_ptr ) == 0 || refcnt( m_ptr ) == iFrozen )
			::operator delete( m_ptr - 1 );
		else
			--refcnt( m_ptr );
		m_ptr = 0, m_len = 0, m_res = 0;
	}
	const std::string& get() const { return *reinterpret_cast< const std::string* >( this ); }

private:
	enum { iFrozen = 0 };	// the library's _FROZEN (<xstring>)
	static unsigned char& refcnt( const char* p ) { return ( (unsigned char*)p )[ -1 ]; }

	char m_allocator;
	char* m_ptr;
	unsigned int m_len;
	unsigned int m_res;
};

// The thread's entry: runs the object; an exception that leaves it is logged and ends the process.
// FUNCTION: STARFLEETOP 0x006d1310
void fn_006d1310( void* param )
{
	fn_006d1450_object* object = static_cast< fn_006d1450_object* >( param );
	object->field_10 = ::GetCurrentThreadId();
	try
	{
		object->fn_vfunction0();
	}
	catch( ... )
	{
		nLog::error << "WONAPI::ThreadFunc unhandled exception, closing down" << nLog::report;
		const fn_006d1310_text callStack( (fn_006d1310_text::iCallstack)nFunctionWrapper::GetExceptionCallstack );
		::operator<<( nLog::error, callStack.get() ) << nLog::report;
		( (fn_006c9980_Clear)LogThreadEvent )();
		HANDLE process = ::GetCurrentProcess();
		::TerminateProcess( process, 1 );
	}
}

// Stops the current object's thread and ends the object.
// FUNCTION: STARFLEETOP 0x006d1450
void fn_006d1450()
{
	fn_006d1450_object* object = g_00c7ed84;
	g_00c7ed84 = 0;
	if( !object->field_14 )
	{
		object->field_14 = true;
		object->fn_vfunction2();
		if( ::GetCurrentThreadId() != object->field_10 )
			::WaitForSingleObject( object->field_0c, INFINITE );
	}
	object->fn_vfunction1( 1 );
}

// FUNCTION: STARFLEETOP 0x006d14a0
void fn_006d14a0( unsigned long milliseconds )
{
	g_00c7ed84->fn_vfunction5( milliseconds );
}

// FUNCTION: STARFLEETOP 0x006d14c0
void fn_006d14c0( fn_006e0520_owner* op )
{
	if( g_00c7ed84 )
		g_00c7ed84->fn_vfunction3( op );
	else
		op->fn_006e0520();
}

// FUNCTION: STARFLEETOP 0x006d14e0
void fn_006d14e0( fn_006e0520_owner* op )
{
	if( g_00c7ed84 )
		g_00c7ed84->fn_vfunction4( op );
}

// Ends the operation's wait; false while it is still pending.
// FUNCTION: STARFLEETOP 0x006d1500
bool fn_006d1500( fn_006d1500_operation* op )
{
	if( op->m30 == 0x186a0 )
	{
		int result = op->fn_vfunction4();
		if( result != 0x186a1 )
		{
			op->field_3c = false;
			op->fn_006e0530( result );
		}
	}
	if( op->m30 != 0x186a0 )
	{
		op->field_3c = false;
		return true;
	}
	return false;
}

// HYPOTHESIS: WONAPI::Thread is the object 0x006d12d0 starts and 0x006d1450 stops.
#define WONAPI_THREAD_DESTRUCTOR_BODIES
#include "unsorted/WONAPI__Thread.h"

#include "unsorted/fn_006d31e0_Tree.h"
#include "unsorted/fn_006d3b10_tree.h"
#include "unsorted/fn_006d4160_tree.h"
#define FN_006DD3B0_TREE_DECLARED
#include "unsorted/fn_006dd3b0_tree.h"
#include "unsorted/fn_00672780_tree.h"
#include "unsorted/fn_006e0530_lock.h"

// MATCH-ONLY: the library's ~_Tree with the range erase the original calls (0x006d31e0).
template<> inline fn_006dc680_tree::~_Tree()
{
	fn_006d31e0_Tree* tree = (fn_006d31e0_Tree *)this;
	tree->fn_006d31e0( tree->begin(), tree->end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

#define WONAPI_SOCKETTHREAD_IMPLICIT_DESTRUCTOR
#include "unsorted/WONAPI__SocketThreadEx.h"
#include "unsorted/WONAPI__SocketThreadSimple.h"
#include "unsorted/fn_006d3880_Tree.h"
#include "unsorted/fn_006d3dc0_Tree.h"
#include "unsorted/fn_006de350_type.h"

// MATCH-ONLY: the release (0x0046de63) expanded, as 0x006d1fa0 has it.
inline void fn_006d1fa0_release( WONAPI::AsyncSocket* object )
{
	if( ::InterlockedDecrement( reinterpret_cast< LONG* >( object ) + 1 ) <= 0 )
		delete object;
}

template<> inline WONAPI::SmartPtr< WONAPI::AsyncSocket >::~SmartPtr()
{
	if( m_value )
		fn_006d1fa0_release( m_value );
}

// MATCH-ONLY: the library's _Inc, expanded, for the trees whose iterators call the shared copy.
template< class T > class fn_006d19a0_tree : public T
{
public:
	typedef typename T::_Nodeptr _Nodeptr;

	static void next( typename T::iterator& it )
	{
		_Nodeptr& _Ptr = reinterpret_cast< _Nodeptr& >( it );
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
};

// HYPOTHESIS: the two halves of the reference count and the smart pointer that uses them; inline.
inline fn_006e0520_owner* fn_006d1540_addref( fn_006e0520_owner* object )
{
	::InterlockedIncrement( &object->mRefCount );
	return object;
}

inline void fn_006d1540_release( fn_006e0520_owner* object )
{
	if( ::InterlockedDecrement( &object->mRefCount ) <= 0 )
		delete object;
}

class fn_006d1540_ref
{
public:
	fn_006d1540_ref( fn_006e0520_owner* object ) { mPtr = object ? fn_006d1540_addref( object ) : 0; }
	~fn_006d1540_ref()
	{
		if( mPtr )
			fn_006d1540_release( mPtr );
	}
	fn_006e0520_owner* operator->() const { return mPtr; }

	fn_006e0520_owner* mPtr;
};

// MATCH-ONLY: the set's iterator with the library's _Inc written in its operator, which VC6 otherwise
// calls in the destructor below.
class fn_006d1540_iterator
{
public:
	typedef fn_006d3b10_tree::node* _Nodeptr;

	void operator++()
	{
		if( !_Ptr->_Right->_Isnil )
		{
			_Ptr = _Ptr->_Right;
			while( !_Ptr->_Left->_Isnil )
				_Ptr = _Ptr->_Left;
		}
		else
		{
			_Nodeptr parent;
			while( _Ptr == ( parent = _Ptr->_Parent )->_Right )
				_Ptr = parent;
			if( _Ptr->_Right != parent )
				_Ptr = parent;
		}
	}

	_Nodeptr _Ptr;
};

// Runs the operations that are left to their end.
// FUNCTION: STARFLEETOP 0x006d16b0
// FUNCTION: STARFLEETOP 0x006d1540
WONAPI::SocketThreadSimple::~SocketThreadSimple()
{
	fn_006d4160_tree::iterator it = reinterpret_cast< fn_006d4160_tree& >( field_30 ).begin();
	while( it != reinterpret_cast< fn_006d4160_tree& >( field_30 ).end() )
	{
		fn_006d1540_ref op( reinterpret_cast< fn_006e0520_owner* >( (*it).m_0 ) );
		op->fn_006e0520();
		++reinterpret_cast< fn_006d1540_iterator& >( it );
	}
}

// FUNCTION: STARFLEETOP 0x006d1670 ??_GEvent@WONAPI@@UAEPAXI@Z

// Sets the thread's event.
// FUNCTION: STARFLEETOP 0x006d16a0
void WONAPI::Thread::fn_006d16a0()
{
	::SetEvent( m_event.m_handle );
}

// HYPOTHESIS: a thread class with a lock of its own.
// MATCH-ONLY: novtable, as the original stores no vftable of this class in its destructor. The
// macro puts it into the class's header line, which tools/manifest.py reads without it.
#define fn_006d16d0_thread __declspec(novtable) fn_006d16d0_thread
class fn_006d16d0_thread : public WONAPI::Thread {
#undef fn_006d16d0_thread
public:
	~fn_006d16d0_thread();

	CRITICAL_SECTION m_section;
};

// FUNCTION: STARFLEETOP 0x006d16d0
fn_006d16d0_thread::~fn_006d16d0_thread()
{
	::DeleteCriticalSection( &m_section );
}

// HYPOTHESIS: a library tree with the erase 0x006d2e00; its _Erase is 0x006d3ad0.
class fn_006d1700_tree : public fn_006d2e00_tree
{
public:
	void	fn_006d1700();

	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			((fn_006d3ad0_Tree *)this)->fn_006d3ad0( (fn_006d3ad0_Node *)_Right( next ) );
			next = _Left( next );
			((fn_006e3730_object *)&_Value( root ))->fn_006e3730( 0 );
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
				((fn_006d2e00_Tree *)this)->fn_006d2e00( first++ );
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

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x006d1700
void fn_006d1700_tree::fn_006d1700()
{
	destroy();
}

// Adds an operation to those the thread works on.
// FUNCTION: STARFLEETOP 0x006d17d0
void WONAPI::SocketThreadSimple::fn_006d17d0( fn_006d1500_operation* op )
{
	fn_006e0530_lock lock( &field_18.m_section );
	reinterpret_cast< fn_006d3b10_tree& >( field_30 ).fn_006d2bf0( reinterpret_cast< const unsigned long& >(
		static_cast< const fn_006d1540_ref& >( fn_006d1540_ref( op ) ) ) );
	op->field_3c = true;
}

// MATCH-ONLY: the library's erase by key, whose parts the original shares with other trees.
class fn_006d1890_tree : public fn_006d2e00_tree
{
public:
	// The original pushes a fourth argument for _Distance, the iterators' category, which the claimed
	// declaration of 0x006d4160 does not have.
	typedef fn_006d4160_tree::iterator iSharedIterator;
	typedef void (*iSharedDistance)( iSharedIterator, iSharedIterator, unsigned int& );
	typedef void (*iTaggedDistance)( iSharedIterator, iSharedIterator, unsigned int&, std::bidirectional_iterator_tag );

	size_type	eraseKey( const fn_006d1540_ref& key )
	{
		_Pairii range = _Pairii( (const iterator &)((fn_006dd3b0_tree *)this)->lower_bound( (const unsigned int &)key ),
			iterator( (_Nodeptr)((fn_00672780_tree *)this)->fn_006727b0( (const unsigned long &)key ) ) );
		size_type count = 0;
		iSharedDistance distance = &std::_Distance;
		((iTaggedDistance)distance)( (iSharedIterator &)range.first, (iSharedIterator &)range.second, count, std::bidirectional_iterator_tag() );
		// The result is named so that it keeps a stack slot of its own, as in the original.
		iterator next = ((fn_006d31e0_Tree *)this)->fn_006d31e0( range.first, range.second );
		return count;
	}
};

// Takes an operation out of those the thread works on.
// FUNCTION: STARFLEETOP 0x006d1890
void WONAPI::SocketThreadSimple::fn_006d1890( fn_006d1500_operation* op )
{
	fn_006e0530_lock lock( &field_18.m_section );
	reinterpret_cast< fn_006d1890_tree& >( field_30 ).eraseKey( fn_006d1540_ref( op ) );
	op->field_3c = false;
}

// Goes on with the operations and drops those that have ended, then waits for the event, 20 ms at most.
// FUNCTION: STARFLEETOP 0x006d19a0
void WONAPI::SocketThreadSimple::fn_006d19a0( unsigned long milliseconds )
{
	fn_006e0530_lock lock( &field_18.m_section );
	fn_006d2e00_tree::iterator it = reinterpret_cast< fn_006d2e00_tree& >( field_30 ).begin();
	while( it != reinterpret_cast< fn_006d2e00_tree& >( field_30 ).end() )
	{
		fn_006d1500_operation* op = reinterpret_cast< fn_006d1500_operation*& >( *it );
		if( fn_006d1500( op ) )
			reinterpret_cast< fn_006d2e00_Tree& >( field_30 ).fn_006d2e00( it++ );
		else
			fn_006d19a0_tree< fn_006d2e00_tree >::next( it );
	}
	unsigned long wait = milliseconds < 20 ? milliseconds : 20;
	if( wait > 0 )
		::WaitForSingleObject( m_event.m_handle, wait );
}

// Waits in steps of 20 ms until the thread is told to stop.
// HYPOTHESIS: the slot called is the sixth, as 0x006d14a0 calls it on the current object.
// FUNCTION: STARFLEETOP 0x006d1ab0
void WONAPI::SocketThreadSimple::fn_006d1ab0()
{
	while( !m_stopped )
		reinterpret_cast< fn_006d1450_object* >( this )->fn_vfunction5( 20 );
}





















































































// Opens a socket connected to itself, the first one the thread waits for.
// HYPOTHESIS: not exact: every byte agrees, but the symbol table names the arrays' constructor
// (0x006d1e50) as a library match of its three zeros, tValueCountMap's iterator.
// FUNCTION: STARFLEETOP 0x006d1ad0
WONAPI::SocketThreadEx::SocketThreadEx()
{
	reinterpret_cast< fn_006e7f40_object& >( field_b4 ).fn_006e7f40( new WONAPI::AsyncSocket( true ) );
	field_b4.get()->fn_006ce1e0( 0, 0 );
	field_b4.get()->fn_006ce330( fn_006cf2d0_object( "127.0.0.1", field_b4.get()->fn_006cdf90() ) );
	for( int i = 0; i < 3; i++ )
	{
		field_6c[ i ].reserve( 0x40 );
		field_90[ i ].reserve( 0x40 );
	}
	field_6c[ 0 ].add( field_b4.get()->field_20 );
	field_90[ 0 ].add( 0 );
}

// The event starts unset and the thread stopped.
// FUNCTION: STARFLEETOP 0x006d1e00
WONAPI::Thread::Thread()
{
	m_stopped = true;
}

// Slot 2 of tAsset's vftable: nothing to assign. The linker shares this body.
// FUNCTION: STARFLEETOP 0x006d1e40
void tAsset::vfunction3( const c_00678500& x )
{
}

// FUNCTION: STARFLEETOP 0x006d1e50
template<> fn_006d1e50_array< unsigned int >::fn_006d1e50_array()
	: m_data( 0 ), m_count( 0 ), m_capacity( 0 )
{
}

// FUNCTION: STARFLEETOP 0x006d1e60
fn_006d1e60_array::~fn_006d1e60_array()
{
	delete[] m_data;
}

// HYPOTHESIS: the tree 0x006d34a0 erases one element of, as each of the thread's three maps.
class fn_006d1eb0_tree : public fn_006d34a0_tree
{
public:
	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			((fn_006d3dc0_Tree *)this)->fn_006d3dc0( (fn_006d3dc0_Node *)_Right( next ) );
			next = _Left( next );
			((fn_006de350_type *)&_Value( root ))->fn_006de350( 0 );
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
				((fn_006d34a0_Tree *)this)->fn_006d34a0( first++ );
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

// The map's destructor.
// FUNCTION: STARFLEETOP 0x006d1eb0
fn_006d1e90_object::~fn_006d1e90_object()
{
	reinterpret_cast< fn_006d1eb0_tree* >( this )->destroy();
}

// Runs the operations that are left to their end.
// FUNCTION: STARFLEETOP 0x006d1e70
// FUNCTION: STARFLEETOP 0x006d1fa0
WONAPI::SocketThreadEx::~SocketThreadEx()
{
	for( int i = 0; i < 3; i++ )
	{
		for( fn_006d1eb0_tree::iterator it = reinterpret_cast< fn_006d1eb0_tree& >( field_30[ i ] ).begin();
			it != reinterpret_cast< fn_006d1eb0_tree& >( field_30[ i ] ).end();
			fn_006d19a0_tree< fn_006d34a0_tree >::next( it ) )
		{
			fn_006d1500_operation* op = reinterpret_cast< fn_006d1500_operation* >( (*it).field_4 );
			if( op->field_3c )
			{
				op->field_3c = false;
				op->fn_006e0520();
			}
		}
		reinterpret_cast< fn_006d3880_Tree& >( field_30[ i ] ).fn_006d3880(
			reinterpret_cast< fn_006d1eb0_tree& >( field_30[ i ] ).begin(),
			reinterpret_cast< fn_006d1eb0_tree& >( field_30[ i ] ).end() );
	}
}

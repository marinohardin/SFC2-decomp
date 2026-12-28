// Unit:      unsorted/fn_006CF000.cpp
// Functions: 0x006cf0e0 to 0x006cff90, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#include <string.h>
#include <stdlib.h>
#include <winsock2.h>

// MATCH-ONLY: the original calls the game's copies of these members of basic_string; none is emitted here.
#define XSTRING_OUT_OF_LINE_DESTRUCTOR	// 0x005f762d
#define XSTRING_OUT_OF_LINE_FREEZE	// 0x00403d87
#define XSTRING_OUT_OF_LINE_GROW	// 0x00403dae
#define XSTRING_OUT_OF_LINE_SUBSTR	// 0x004029e8
#define XSTRING_OUT_OF_LINE_TIDY	// 0x005da20a
#include <string>

// MATCH-ONLY: a std::string whose destructor is expanded, for the two functions here that expand it
// (0x006cf310, 0x006cf490). On the library's own class VC6 also emits the destructor for the unwinding,
// a larger body than the game's (0x005f762d). It has _Tidy( true ) written out, stepping a pointer of
// its own back to the count byte: the original holds that pointer in eax and the count in cl; without
// the copy of this VC6 takes ecx and al.
struct fn_006cf310_string
{
	explicit fn_006cf310_string( const char *_S, const std::allocator<char>& _Al = std::allocator<char>() )
		: allocator( _Al ), _Ptr( 0 ), _Len( 0 ), _Res( 0 )
	{
		( (std::string *)this )->assign( _S );
	}
	~fn_006cf310_string()
	{
		fn_006cf310_string *_Self = this;
		unsigned char *_P = (unsigned char *)_Self->_Ptr;
		if( _P != 0 )
		{
			--_P;
			if( *_P == 0 || *_P == std::string::_FROZEN )
				allocator.deallocate( (char *)_P, _Res + 2 );
			else
				--*_P;
		}
		_Ptr = 0, _Len = 0, _Res = 0;
	}
	const std::string &text() const { return *(const std::string *)this; }

	std::allocator<char>	allocator;
	char *	_Ptr;
	std::string::size_type	_Len, _Res;
};
typedef char fn_006cf310_string_size_is_0x10[ sizeof( fn_006cf310_string ) == sizeof( std::string ) ? 1 : -1 ];
// The library's substr, giving that string.
typedef fn_006cf310_string ( std::string::*fn_006cf490_substr )( std::string::size_type, std::string::size_type ) const;

// MATCH-ONLY: the original holds npos as the constant -1; the compiler folds it once it is defined,
// and selectany lets the copies of other units link beside it.
template<> __declspec(selectany) const std::string::size_type std::string::npos = -1;

#include "unsorted/fn_006cf780_object.h"









#define FN_006CF290_TEXT_MEMBERS
#define FN_006CF2D0_TEXT_MEMBERS
#include "unsorted/fn_006cf2d0_object.h"
#include "unsorted/fn_00403d05_String.h"
// The class is in the header above; empty lines keep the line numbers.















#include "unsorted/fn_006cf770_owner.h"









// FUNCTION: STARFLEETOP 0x006cf290
fn_006cf290_object::fn_006cf290_object()
{
	m_00[0] = 0;
	m_00[1] = 0;
	m_00[2] = 0;
	m_00[3] = 0;
	m_10 = 0;
}

// FUNCTION: STARFLEETOP 0x006cf2b0
fn_006cf290_object::fn_006cf290_object(const void *data)
{
	fn_006cf5d0(data);
}

// FUNCTION: STARFLEETOP 0x006cf2f0
fn_006cf290_object::fn_006cf290_object(const std::string &text)
{
	fn_006cf490(text);
}

// The address of this machine, or an empty one when its name is not known.
// The result in a local gives the one epilogue: tested in the condition itself, VC6 writes out three.
// FUNCTION: STARFLEETOP 0x006cf310
fn_006cf2d0_object fn_006cf2d0_object::FUN_006cf310()
{
	char name[1024];
	int error = gethostname(name, sizeof(name));
	if (error == 0)
		return fn_006cf2d0_object(fn_006cf310_string(name).text(), 0);
	return fn_006cf2d0_object();
}

// Takes the host as a dotted address or a name; false when the name is not known.
// FUNCTION: STARFLEETOP 0x006cf410
bool fn_006cf290_object::fn_006cf410(const std::string &text, unsigned short port) throw()
{
	memset(m_00, 0, sizeof(m_00));
	sockaddr_in *in = (sockaddr_in *)m_00;
	m_10 = 0;
	unsigned long address = inet_addr(text.c_str());
	if (address == INADDR_NONE)
	{
		hostent *host = gethostbyname(text.c_str());
		if (host == 0)
			return false;
		address = *(unsigned long *)host->h_addr_list[0];
	}
	in->sin_family = AF_INET;
	in->sin_addr.s_addr = address;
	in->sin_port = htons(port);
	m_10 = 1;
	return true;
}

// Reads a text of the form "host:port".
// HYPOTHESIS: not exact: the original pushes the find's 1 before it copies this to ebx, here after,
// as at 0x006cf2f0. The same with this in a local after the find, and with the find in an inline helper.
// FUNCTION: STARFLEETOP 0x006cf490
bool fn_006cf290_object::fn_006cf490(const std::string &text)
{
	// HYPOTHESIS: std::string::find( ':' ), whose body is claimed on the stand-in class.
	// MATCH-ONLY: a long holds the character, as in 0x006cf600.
	long mark;
	*(char *)&mark = ':';
	std::string::size_type pos = ((const fn_00403d05_String *)&text)->fn_00403d05((const char *)&mark, 0, 1);
	if (pos == std::string::npos)
	{
		m_10 = 0;
		return false;
	}
	return fn_006cf410((text.*(fn_006cf490_substr)&std::string::substr)(0, pos).text(),
		atoi((text.*(fn_006cf490_substr)&std::string::substr)(pos + 1, std::string::npos).text().c_str()));
}

// The six bytes are the port and the address, as they stand in the socket address.
// FUNCTION: STARFLEETOP 0x006cf5a0
void fn_006cf290_object::fn_006cf5a0(const void *data)
{
	memset(m_00, 0, sizeof(m_00));
	sockaddr *address = (sockaddr *)m_00;
	address->sa_family = AF_INET;
	memcpy(address->sa_data, data, 6);
	m_10 = 1;
}

// FUNCTION: STARFLEETOP 0x006cf5d0
void fn_006cf290_object::fn_006cf5d0(const void *data)
{
	memcpy(m_00, data, sizeof(m_00));
	m_10 = 1;
}

// Reads a host whose port may follow a colon; port is used when none does.
// FUNCTION: STARFLEETOP 0x006cf600
bool fn_006cf290_object::fn_006cf600(const std::string &text, unsigned short port)
{
	// MATCH-ONLY: text.find( ':' ); the original keeps the character in the first byte of its stack
	// slot, where VC6 puts a char in the last one.
	long mark;
	*(char *)&mark = ':';
	if (text.find((const char *)&mark, 0, 1) == std::string::npos)
		return fn_006cf410(text, port);
	return fn_006cf490(text);
}

// MATCH-ONLY: for 0x006cf6a0, the library's constructor from a text with _Grow( _N, true ) expanded,
// where the one in 0x006cf310 calls it; written on the constructor from two iterators, which nothing
// here uses, so that both forms stand in one unit. The second iterator is not read.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string( const char* _F, const char* _L, const std::allocator<char>& _Al )
	: allocator( _Al )
{
	_Tidy();
	size_type _N = _Tr::length( _F );
	if( max_size() < _N )
		_Xlen();
	_Len = 0;
	if( _Ptr != 0 && _Refcnt( _Ptr ) != 0 && _Refcnt( _Ptr ) != _FROZEN )
	{
		if( _N == 0 )
		{
			_Tidy( true );
			return;
		}
		_Copy( _N );
	}
	else if( _N == 0 )
	{
		_Tidy( true );
		return;
	}
	else if( _MIN_SIZE < _Res || _Res < _N )
	{
		_Tidy( true );
		_Copy( _N );
	}
	_Tr::copy( _Ptr, _F, _N );
	_Eos( _N );
}

// The address as dotted text.
// HYPOTHESIS: not exact: before the call of _Copy the original loads ecx and then pushes the length,
// VC6 here the other way round. The same with one call of _Copy for both cases, through a local copy
// of this, and through an inline member.
// FUNCTION: STARFLEETOP 0x006cf6a0
std::string fn_006cf2d0_object::FUN_006cf6a0() const
{
	const char *text = inet_ntoa(((const sockaddr_in *)m_00)->sin_addr);
	return std::string(text, text);
}

// FUNCTION: STARFLEETOP 0x006cf770
char fn_006cf770_owner::fn_006cf770()
{
	return m_10;
}

// FUNCTION: STARFLEETOP 0x006cf780
bool fn_006cf780_object::fn_006cf780(const fn_006cf780_object &other) const
{
	return memcmp(m_02, other.m_02, sizeof(m_02)) < 0;
}

#define WONAPI__SocketOp_LIBRARY_CONSTRUCTORS	// MATCH-ONLY: see WONAPI__SocketOp.h
#include "unsorted/fn_006cee90_ref.h"
#include "unsorted/fn_006cefc0_ref.h"
#include "unsorted/fn_006cdde0_owner.h"
#include "unsorted/tObject_006e3000_shared.h"
#include "unsorted/tWONMemberCallback.h"
#include "unsorted/WONAPI__QueueSocket.h"
#define FN_006D0110_OWNER_MEMBERS
#include "unsorted/fn_006d0110_owner.h"
#include "unsorted/fn_006cdf80_owner.h"
#include "unsorted/fn_006e7f40_ref.h"
#include "unsorted/sfcstreams.h"

// HYPOTHESIS: the socket's critical section is at +0x08, in what the header keeps as the base's
// members.
// FUNCTION: STARFLEETOP 0x006cfaa0
void WONAPI::QueueSocket::fn_006cfaa0( fn_0046de63_object* completion )
{
	fn_006cdde0_owner lock(reinterpret_cast<CRITICAL_SECTION*>(&m08));
	reinterpret_cast<fn_006cee90_ref&>(field_54) = reinterpret_cast<fn_0046de63_Object*>(completion);
}

// FUNCTION: STARFLEETOP 0x006cfb50
void WONAPI::QueueSocket::fn_006cfb50( fn_0046de63_object* completion )
{
	fn_006cdde0_owner lock(reinterpret_cast<CRITICAL_SECTION*>(&m08));
	reinterpret_cast<fn_006cee90_ref&>(field_58) = reinterpret_cast<fn_0046de63_Object*>(completion);
}

// Names and bases from the exe's RTTI; the members are what 0x006cff90 stores.
// HYPOTHESIS: the count belongs to RefCount, whose shared declaration does not hold it.
namespace WONAPI { template< class T > class CompletionBase : public WONAPI::RefCount
	{
	public:
		CompletionBase() : m_count( 0 ) {}
		virtual ~CompletionBase();
		// HYPOTHESIS: slot 1 runs the completion; its name is not known.
		virtual void vfunction2( T argument ) = 0;

	private:
		long m_count;
	};
}

// Name and vftable (0x007b4bcc) from the exe's RTTI; 0x006cfc90 allocates 0x54 bytes.
// HYPOTHESIS: the base; the constructor calls SocketOp's.
namespace WONAPI { class CloseOp : public WONAPI::SocketOp
	{
	public:
		CloseOp( long socket ) : SocketOp( socket ) {}
		virtual ~CloseOp();
	};
}

// HYPOTHESIS: an operation that has run; slot 5 returns the operation that follows it.
class fn_006cfc90_operation
{
public:
	virtual ~fn_006cfc90_operation();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual fn_006e0520_owner* vfunction6();
};

// MATCH-ONLY: the inline getters the original's registers show: with the members read directly VC6
// keeps InterlockedDecrement in ebp, where the original has the operation.
class fn_006cfc90_ref : public fn_006e7f40_ref
{
public:
	fn_006e0520_owner* get() const { return mPtr; }
};

static inline long fn_006cfc90_result( WONAPI::AsyncOp* op )
{
	return op->field_30;
}

// Ends an operation of the socket: starts the next one of its kind, runs the completion, and closes
// the socket when the operation failed or the connection is gone.
// HYPOTHESIS: not exact: the original loads the vftable for the call of slot 5 into eax, here edx.
// The same with the call through a getter, an inline helper or a named pointer.
// FUNCTION: STARFLEETOP 0x006cfc90
void WONAPI::QueueSocket::fn_006cfc90( AsyncOp* op )
{
	fn_006cdde0_owner lock(reinterpret_cast<CRITICAL_SECTION*>(&m08));
	fn_006d0110_owner* self = reinterpret_cast<fn_006d0110_owner*>(this);
	bool done = op->field_30 == 0;
	bool closed = !done || !(char)reinterpret_cast<fn_006cdf80_owner*>(this)->fn_006cdf80();

	SmartPtr<fn_0046de63_Object> completion;
	if (op == self->field_60)
	{
		reinterpret_cast<fn_005d91cc_object&>(completion) = self->field_50.m00;
		self->field_50 = 0;
		reinterpret_cast<fn_006e7f40_ref&>(self->field_60).fn_006e7f40(0);
		if (done)
			self->fn_006d0270();
	}
	else if (reinterpret_cast<fn_006e0520_owner*>(op) == reinterpret_cast<fn_006cfc90_ref&>(field_5c).get())
	{
		reinterpret_cast<fn_005d91cc_object&>(completion) = reinterpret_cast<fn_005d91cc_object&>(field_54).get();
		if (done)
		{
			fn_006e0520_owner* next = reinterpret_cast<fn_006cfc90_operation*>(field_5c)->vfunction6();
			reinterpret_cast<fn_006e7f40_ref&>(field_5c).fn_006e7f40(next);
			fn_006cff90();
		}
		else
			reinterpret_cast<fn_006e7f40_ref&>(field_5c).fn_006e7f40(0);
	}

	SmartPtr<fn_0046de63_Object> closeCompletion;
	if (closed)
		reinterpret_cast<fn_005d91cc_object&>(closeCompletion) = field_58;
	lock.fn_unlock();

	// MATCH-ONLY: the smart pointer's access is folded with tSFCStream::mGetVersionNumber
	// (0x006d2800), the name the linked program's call has.
	if (completion.get())
		reinterpret_cast<CompletionBase< SmartPtr<AsyncOp> >*>(
			reinterpret_cast<tSFCStream&>(completion).mGetVersionNumber())->vfunction2(SmartPtr<AsyncOp>(*op));

	if (closed)
	{
		reinterpret_cast<fn_006d03e0_object*>(this)->vfunction2();
		if (closeCompletion.get())
		{
			SmartPtr<fn_0046de63_Object> closeOp(reinterpret_cast<fn_0046de63_Object*>(
				new CloseOp(reinterpret_cast<long>(this))));
			reinterpret_cast<AsyncOp*>(closeOp.get())->field_20 =
				reinterpret_cast<fn_0046de63_object*>(closeCompletion.get());
			reinterpret_cast<fn_006e0520_owner*>(closeOp.get())->fn_006e0530(fn_006cfc90_result(op));
		}
	}
}

// Sets the operation that receives and starts it.
// FUNCTION: STARFLEETOP 0x006cfee0
void WONAPI::QueueSocket::fn_006cfee0( SocketOp* op )
{
	fn_006cdde0_owner lock(reinterpret_cast<CRITICAL_SECTION*>(&m08));
	reinterpret_cast<fn_006cee90_ref&>(field_5c) = reinterpret_cast<fn_0046de63_Object*>(op);
	fn_006cff90();
}

// HYPOTHESIS: the copy constructor of SmartPtr< RefCount >, which the original calls here.
namespace WONAPI { class fn_006dbaf0_object
	{
	public:
		fn_006dbaf0_object( const SmartPtr< RefCount >& other );	// 0x006dbaf0

	private:
		RefCount* m_value;
	};
}

namespace WONAPI { template< class T, class P > class ParamCompletion : public WONAPI::CompletionBase< T >
	{
	public:
		ParamCompletion( void (*function)( T, P ), const P& param ) :
			m_function( function ),
			m_param( param )
		{
		}
		virtual ~ParamCompletion();
		virtual void vfunction2( T argument );

	private:
		void (*m_function)( T, P );
		fn_006dbaf0_object m_param;
	};
}

// HYPOTHESIS: what runs when a receive operation ends; the parameter is the socket.
void fn_006cfc00( WONAPI::SmartPtr< WONAPI::AsyncOp > op, WONAPI::SmartPtr< WONAPI::RefCount > socket );

// MATCH-ONLY: the original ends the temporary pointer inside the branch that new takes when it has
// memory, as for a parameter taken by value and expanded, which VC6 here never expands; this class,
// which stores no vftable of its own, gives the pointer that scope.
class __declspec(novtable) fn_006cff90_completion :
	public WONAPI::ParamCompletion< WONAPI::SmartPtr< WONAPI::AsyncOp >, WONAPI::SmartPtr< WONAPI::RefCount > >
{
public:
	fn_006cff90_completion( void (*function)( WONAPI::SmartPtr< WONAPI::AsyncOp >, WONAPI::SmartPtr< WONAPI::RefCount > ),
		WONAPI::RefCount& object ) :
		WONAPI::ParamCompletion< WONAPI::SmartPtr< WONAPI::AsyncOp >, WONAPI::SmartPtr< WONAPI::RefCount > >(
			function, WONAPI::SmartPtr< WONAPI::RefCount >( object ) )
	{
	}
};

// HYPOTHESIS: the operation's pointer to its socket, as fn_006cee90_ref but for an object that is
// there: the original takes the new reference with no test for null.
class fn_006cff90_ref
{
public:
	void set( fn_0046de63_Object& object )
	{
		if( mPtr != &object )
		{
			if( mPtr )
				WONAPI::SmartPtr< fn_0046de63_Object >::fn_release( mPtr );
			::InterlockedIncrement( reinterpret_cast< LONG* >( &object ) + 1 );
			mPtr = &object;
		}
	}

	fn_0046de63_Object* mPtr;
};

// Starts the receive operation, unless there is none or it is already pending.
// HYPOTHESIS: not exact: while the temporary pointer is released the original's unwind state is 1,
// the new's memory only; here it is 5, the finished completion, and is stored before the pointer's
// test, not after it. A constructor called on the memory from another class gives state 1, but
// then VC6 loads the pointer before it stores the vftable. The same two instructions, and nothing
// else, are left with the argument by value: a class with a destructor and no copy constructor,
// given a reference to the pointer in a class without a destructor, which VC6 expands in place.
// FUNCTION: STARFLEETOP 0x006cff90
void WONAPI::QueueSocket::fn_006cff90()
{
	fn_006cdde0_owner lock(reinterpret_cast<CRITICAL_SECTION*>(&m08));
	if (field_5c == 0 || field_5c->field_30 == 100000)
		return;

	reinterpret_cast<fn_006cefc0_ref&>(field_5c->field_20) = reinterpret_cast<fn_0046de63_Object*>(
		new fn_006cff90_completion(::fn_006cfc00, reinterpret_cast<RefCount&>(*this)));
	reinterpret_cast<fn_006cff90_ref&>(field_5c->field_4c).set(reinterpret_cast<fn_0046de63_Object&>(*this));
	reinterpret_cast<tObject_006e3000_shared*>(field_5c)->fn_006e08f0(-1);
}

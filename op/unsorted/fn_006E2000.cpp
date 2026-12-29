// Unit:      unsorted/fn_006E2000.cpp
// Functions: 0x006e2190 to 0x006e2e90, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: assign of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of std::string is called, never emitted here
#include <windows.h>
#include <string>

// MATCH-ONLY: the library's default constructor, with the call of _Tidy( false ) that 0x006e2520 keeps.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string( const std::allocator<char>& _Al )
	: allocator( _Al )
{
	_Tidy( false );
}

// MATCH-ONLY: the library's _Tidy( true ), which 0x006e2520 expands in the destructor.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::~basic_string()
{
	if ( _Ptr == 0 )
		;
	else if ( _Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN )
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// MATCH-ONLY: the library's _Tidy for the wide string, which 0x006e23c0 expands.
template<> inline void std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::_Tidy( bool _Built )
{
	if ( !_Built || _Ptr == 0 )
		;
	else if ( _Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN )
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// MATCH-ONLY: the library header's npos, given its value before 0x006e23c0 uses it: the original
// has the constant -1 there, and VC6 otherwise reads npos from memory. selectany keeps it the
// shared copy the template would give.
template<> __declspec( selectany ) const std::wstring::size_type std::wstring::npos = -1;

// MATCH-ONLY: the library's constructors of 0x006e23c0, with _Tidy( false ) written out: the switch above
// gives them a shorter _Tidy(), and VC6 then has room to expand wmemcpy and _Eos, which stay calls there.
inline std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string( const std::allocator<wchar_t>& _Al )
	: allocator( _Al )
{
	_Tidy( false );
}
inline std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string( const std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >& _X )
	: allocator( _X.allocator )
{
	_Tidy( false ), assign( _X, 0, npos );
}
inline std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string( const wchar_t* _S, const std::allocator<wchar_t>& _Al )
	: allocator( _Al )
{
	_Tidy( false ), assign( _S );
}

#include "unsorted/fn_006ee3d0_result.h"
#include "unsorted/fn_006e1db0_object.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_005d9200_object.h"
#include "unsorted/fn_0060ac82_tree.h"
#include "unsorted/tLock_006e3000.h"
#include "unsorted/tObject_006e36a0.h"
#include "unsorted/tObject_006e3000.h"
#include "unsorted/WONAPI__Thread.h"

// 0x006e24f0; the name is the SDK library's.
wchar_t* AsciiToWide( wchar_t* dest, const char* src, unsigned int length );

// HYPOTHESIS: the two halves of the reference count and the assignment; inline, 0x006e2190
// expands them.
inline fn_0046de63_object *fn_006e2190_addref(fn_0046de63_object *object)
{
    ::InterlockedIncrement(&object->m04);
    return object;
}

inline void fn_006e2190_release(fn_0046de63_object *object)
{
    if (::InterlockedDecrement(&object->m04) <= 0)
        delete reinterpret_cast<fn_0046de63_Object *>(object);
}

inline fn_006ee3d0_result &fn_006ee3d0_result::operator=(fn_0046de63_object *p)
{
    if (m00 != p)
    {
        if (m00)
            fn_006e2190_release(m00);
        m00 = p ? fn_006e2190_addref(p) : 0;
    }
    return *this;
}

// FUNCTION: STARFLEETOP 0x006e2190
long fn_006e1db0_object::fn_006e2190(const std::string &name, fn_006ee3d0_result *out)
{
    if (!m08)
        return 1;
    unsigned long size = 0;
    long type = fn_006e1eb0(name, size);
    long result;
    if (type != REG_NONE)
    {
        if (type != REG_BINARY)
            result = 2;
        else
        {
            unsigned long length = size;
            if (length != 0)
            {
                *out = new fn_0046de63_object(m1c, length, 0);
                result = 0;
            }
            else
                result = 4;
        }
    }
    else
        result = 1;
    return result;
}

// FUNCTION: STARFLEETOP 0x006e22f0
bool fn_006e1db0_object::fn_006e22f0(const std::string &name, long data, long size)
{
    if (!m08)
        return 0;
    if (::RegSetValueExA(m04, name.c_str(), 0, REG_BINARY, (const BYTE *)data, size)
        != ERROR_SUCCESS)
        return false;
    return true;
}

// HYPOTHESIS: only registers differ. In the destructor of result, expanded at the end, the original
// holds the buffer in eax and its count in cl; this holds them in ecx and al.
// FUNCTION: STARFLEETOP 0x006e23c0
std::wstring fn_006e23c0( const std::string& text )
{
	unsigned int length = text.length();
	if ( length == 0 )
		return std::wstring();
	wchar_t* buffer = new wchar_t[length + 1];
	AsciiToWide( buffer, text.c_str(), length );
	buffer[length] = 0;
	std::wstring result( buffer );
	delete[] buffer;
	return result;
}

// FUNCTION: STARFLEETOP 0x006e24f0
wchar_t* AsciiToWide( wchar_t* dest, const char* src, unsigned int length )
{
	if ( !dest )
		return 0;
	*dest = 0;
	if ( src )
		::MultiByteToWideChar( CP_ACP, 0, src, length, dest, length );
	return dest;
}

// MATCH-ONLY: a string on a class of its own, whose destructor the unwinding calls: with std::string
// itself this unit emits a copy of the claimed destructor (0x005f762d).
class fn_006e2520_text : public std::string
{
};

// Returns the text in lower case.
// FUNCTION: STARFLEETOP 0x006e2520
std::string fn_006e2520( const std::string& text )
{
	fn_006e2520_text result;
	result.reserve( text.length() );
	for ( unsigned int i = 0; i < text.length(); i++ )
		result += tolower( text[i] );
	return result;
}

// HYPOTHESIS: the library's tree (<xtree>), as far as the timer table's constructor and destructor
// expand it; the two trees share one copy of _Init, 0x006e4800.
class fn_006e4800_tree
{
public:
	explicit fn_006e4800_tree( const std::less<unsigned long>& compare, bool multi,
		const std::allocator<long>& allocator = std::allocator<long>() )
		: mAllocator( allocator ), mCompare( compare ), mMulti( multi )
	{
		fn_006e4800();
	}
	void fn_006e4800();
	void _Freenode( void* node ) { mAllocator.deallocate( node, 1 ); }
	void freeNodes()
	{
		_Freenode( mHead );
		mHead = 0, mSize = 0;
		_Freenode( mNil );
		mNil = 0;
	}

	std::allocator<long> mAllocator;
	std::less<unsigned long> mCompare;
	void* mHead;
	void* mNil;
	bool mMulti;
	unsigned int mSize;
};

// HYPOTHESIS: the timer table's first tree: the timers by time, several of them under one time. Its
// range erase is 0x005d9329, claimed on this layout's other declaration.
class fn_006e28e0_timers : public fn_006e4800_tree
{
public:
	fn_006e28e0_timers() : fn_006e4800_tree( std::less<unsigned long>(), true ) {}
	~fn_006e28e0_timers()
	{
		fn_005d9281_tree* tree = (fn_005d9281_tree*)this;
		tree->fn_005d9329( tree->begin(), tree->end() );
		freeNodes();
	}
	fn_0060ac82_tree::iterator begin() { return ( (fn_0060ac82_tree*)this )->begin(); }
	fn_0060ac82_tree::iterator end() { return ( (fn_0060ac82_tree*)this )->end(); }
};

// HYPOTHESIS: its second tree: the timers by object. Its range erase is 0x005d939d.
class fn_006e28e0_objects : public fn_006e4800_tree
{
public:
	fn_006e28e0_objects() : fn_006e4800_tree( std::less<unsigned long>(), false ) {}
	~fn_006e28e0_objects()
	{
		fn_005d92b9_object* tree = (fn_005d92b9_object*)this;
		tree->fn_005d939d( tree->begin(), tree->end() );
		freeNodes();
	}
	fn_0060ac82_tree::iterator end() { return ( (fn_0060ac82_tree*)this )->end(); }
};

// HYPOTHESIS: the timer table (0x006e3830 copies one into another): the two trees, and whether one
// time may have several timers.
class fn_006e28e0_object
{
public:
	fn_006e28e0_object() { m28 = true; }
	~fn_006e28e0_object();

	// HYPOTHESIS: takes an object's timer out of both trees; inline, 0x006e2e90 expands it.
	bool fn_remove( const fn_006e0700_ref& object )
	{
		fn_0060ac82_tree::iterator it = ( (fn_0060ac82_tree*)&m14 )->FUN_006d3a60( (const unsigned long&)object );
		if ( it == m14.end() )
			return false;
		( (tObject_006e36a0*)this )->FUN_006e36a0( ( (fn_005d9441_tree::node*)it._Mynode() )->_Value.second );
		return true;
	}

	fn_006e28e0_timers m00;
	fn_006e28e0_objects m14;
	bool m28;
};

// HYPOTHESIS: a critical section that sets itself up and deletes itself; its name is not known.
class fn_006e27b0_section
{
public:
	fn_006e27b0_section() { ::InitializeCriticalSection( &m00 ); }
	~fn_006e27b0_section() { ::DeleteCriticalSection( &m00 ); }

	CRITICAL_SECTION m00;
};

// The name is the executable's (RTTI); its members' are not known.
namespace WONAPI { class TimerThread : public WONAPI::Thread
	{
	public:
		TimerThread();
		virtual void fn_vfunction0();
		virtual ~TimerThread();
		virtual void fn_vfunction2();
		void fn_006e2bd0( fn_006e0520_owner* owner, DWORD time );
		void fn_006e2e90( fn_006e0520_owner* owner );

		fn_006e27b0_section m18;
		fn_006e28e0_object m30;
		fn_006e28e0_object m5c;
		DWORD m88;
	};
}

// The name the functions below use for it.
typedef WONAPI::TimerThread fn_006e27b0_object;

void __cdecl fn_006d1310( void* param );
// MATCH-ONLY: C linkage, as a C library function: 0x006e2670 keeps no unwind state for the call.
extern "C" unsigned long __cdecl fn_0073a7ea( void (__cdecl* start)( void* ), unsigned int stack, void* param );

extern fn_006e27b0_object* g_00c7ef5c;

inline WONAPI::Thread::Thread() { m_stopped = true; }

inline void WONAPI::Thread::fn_start()
{
	if ( m_stopped )
	{
		m_stopped = false;
		m_thread = fn_0073a7ea( fn_006d1310, 0, this );
	}
}

inline void WONAPI::Thread::fn_stop()
{
	if ( !m_stopped )
	{
		m_stopped = true;
		fn_vfunction2();
		if ( ::GetCurrentThreadId() != m_threadId )
			::WaitForSingleObject( (HANDLE)m_thread, INFINITE );
	}
}

// FUNCTION: STARFLEETOP 0x006e2670
void fn_006e2670( bool start )
{
	fn_006e27b0_object* object = new fn_006e27b0_object;
	g_00c7ef5c = object;
	if ( start )
		object->fn_start();
}

// MATCH-ONLY: a thread seen through its vftable: the original calls the deleting destructor with 1 and
// no test for null, which this compiler adds to a delete here.
class fn_006e26f0_view
{
public:
	virtual void fn_vfunction0();
	virtual void fn_vfunction1( int flags );
};

// FUNCTION: STARFLEETOP 0x006e26f0
void fn_006e26f0()
{
	fn_006e27b0_object* object = g_00c7ef5c;
	g_00c7ef5c = 0;
	object->fn_stop();
	reinterpret_cast< fn_006e26f0_view* >( object )->fn_vfunction1( 1 );
}

// FUNCTION: STARFLEETOP 0x006e2740
void fn_006e2740()
{
	reinterpret_cast< tObject_006e3000* >( g_00c7ef5c )->FUN_006e3000();
}

// FUNCTION: STARFLEETOP 0x006e2750
unsigned long fn_006e2750()
{
	return reinterpret_cast< tObject_006e3000* >( g_00c7ef5c )->FUN_006e31b0();
}

// FUNCTION: STARFLEETOP 0x006e2760
void fn_006e2760( fn_006e0520_owner* owner, DWORD time )
{
	if ( g_00c7ef5c )
	{
		g_00c7ef5c->fn_006e2bd0( owner, time );
		return;
	}
	owner->fn_006e0520();
}

// FUNCTION: STARFLEETOP 0x006e2790
void fn_006e2790( fn_006e0520_owner* owner )
{
	if ( g_00c7ef5c )
		g_00c7ef5c->fn_006e2e90( owner );
}

// FUNCTION: STARFLEETOP 0x006e27b0
WONAPI::TimerThread::TimerThread()
{
	m88 = 0;
}

// HYPOTHESIS: the release half of the reference count, as in 0x006e3000; inline.
inline void fn_006e28e0_release( tObject_006e3000_shared* object )
{
	if ( ::InterlockedDecrement( &object->mRefCount ) <= 0 )
		delete object;
}

// FUNCTION: STARFLEETOP 0x006e28e0
fn_006e28e0_object::~fn_006e28e0_object()
{
	for ( fn_0060ac82_tree::iterator it = m00.begin(); it != m00.end(); ++it )
	{
		// The entry's destructor and its delete, written out: the shared declaration has no destructor.
		tObject_006dbc40* entry = (*it).second;
		if ( entry )
		{
			if ( entry->m00 )
				fn_006e28e0_release( entry->m00 );
			operator delete( entry );
		}
	}
}

// HYPOTHESIS: the two halves of the reference count; inline, as in 0x006e2190.
inline fn_006e0520_owner* fn_006e2e90_addref( fn_006e0520_owner* owner )
{
	::InterlockedIncrement( &owner->mRefCount );
	return owner;
}

inline void fn_006e2e90_release( fn_006e0520_owner* owner )
{
	if ( ::InterlockedDecrement( &owner->mRefCount ) <= 0 )
		delete owner;
}

// HYPOTHESIS: the smart pointer fn_006e0700_ref with its constructor and destructor, which that
// class's shared declaration does not have.
class fn_006e2e90_ref : public fn_006e0700_ref
{
public:
	fn_006e2e90_ref( fn_006e0520_owner* owner ) { mPtr = owner ? fn_006e2e90_addref( owner ) : 0; }
	~fn_006e2e90_ref()
	{
		if ( mPtr )
			fn_006e2e90_release( mPtr );
	}
};

// 0x006e2bd0 (fn_006e2bd0) is not written yet. It adds a timer as 0x006e38a0 does, to m5c when the
// tick count would wrap and to m30 otherwise. HYPOTHESIS: the original keeps a value in edx across
// its call of 0x006e04e0, so its compiler saw that function's body, which another unit has here.
// Tried: with that body in this unit, not inline, VC6 does keep the value in edx and the frame is the
// original's 0x2c bytes. The registers of the first half are right when the m30 insert takes
// now + time by value and the m5c insert takes time - left (in a local) by reference. Still open: the
// original spills this and holds the unwind state 4 in bl, which moves the stack slots; VC6 here
// keeps this in ebx and merges the ends of the two inserts.

// FUNCTION: STARFLEETOP 0x006e2e90
void WONAPI::TimerThread::fn_006e2e90( fn_006e0520_owner* owner )
{
	tLock_006e3000 lock( &m18.m00 );
	if ( !m30.fn_remove( fn_006e2e90_ref( owner ) ) )
		m5c.fn_remove( fn_006e2e90_ref( owner ) );
}

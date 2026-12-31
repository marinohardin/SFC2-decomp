// Unit:      unsorted/fn_00725000.cpp
// Functions: 0x00725180 to 0x00725bf0, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include "unsorted/fn_0041a2f0_ostream.h"	// MATCH-ONLY: the stream's members are called, never emitted here
#include "Common/Thread/Optex.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "unsorted/nSwitch__tProxyObjectDirectory.h"
#include "unsorted/nSwitch__tUniqueNameReplaced.h"

#include <new>
#include <vector>
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/fn_00715500_Object.h"

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: 0x00716040 writes an address to a stream, like an operator<<; not recovered.
std::ostream& __cdecl fn_00716040( std::ostream& stream, int32u* address );

// The SDK defines the reader's constructor and Close inline; the handler below expands both.
// The check names the original's file and line; the numbering is restored after it.
inline nDataStore::tInput::tInput( const tBuffer* buffer ) :
	fInputFlags( fDefaultInputFlags ),
	fCleanUpBuffer( false ),
	fGetPos( 0 ),
	fBuffer( buffer )
{
#line 43 "..\\Common\\DataStore\\DataStoreInput.cpp"
	validate( fBuffer );
#line 37 "fn_00725000.cpp"
}

inline nDataStore::tBuffer* nDataStore::tInput::Close( bool cleanUpBuffer )
{
	tBuffer* buffer = const_cast<tBuffer*>( fBuffer );
	if( fBuffer != NULL )
	{
		if( cleanUpBuffer )
		{
			delete buffer;
			buffer = NULL;
		}
		fBuffer = NULL;
	}
	return buffer;
}

// HYPOTHESIS: slot 26 returns a smart pointer by value, which is dropped here; ObjectDirectory.h
// declares such a result as the hidden argument, so the release is written out.
// FUNCTION: STARFLEETOP 0x00725180
void nSwitch::tProxyObjectDirectory::fn_00725180( const nDataStore::tBuffer* buffer )
{
	tUniqueNameReplaced message;
	nDataStore::tInput input( buffer );
	input >> message;

	int32u result;
	fn_slot26( &result, (int32u)&message.field_0c, (int32u)&message.field_3c );
	if( result != NULL )
	{
		( (tAddress*)result )->Release();
	}

	fn_00716040( nLog::info, (int32u*)&message.field_0c ) << " replaced with SwitchID: " << message.field_3c.fn_00717300() << " and ObjectID: " << message.field_3c.fn_00717440() << nLog::report;
}

#include "Common/Database/DatabaseObjectUpdate.h"
#include "unsorted/nSwitch__tMessageCache.h"
#include "unsorted/nSwitch__tUniqueNameClosed.h"

// A name was closed: a new message cache takes its place, as in the directory's slot 27 (0x00729c00).
// The casts name the accessor 0x0072e880 by the class the evidence has for it.
// FUNCTION: STARFLEETOP 0x00725340
void nSwitch::tProxyObjectDirectory::fn_00725340( const nDataStore::tBuffer* buffer )
{
	tUniqueNameClosed message;
	nDataStore::tInput input( buffer );
	input >> message;

	tMessageCache* messageCache = new tMessageCache;
	fn_slot15( (const tUniqueName&)( (const nDatabase::tDatabaseObjectUpdate&)message ).GetUpdateID(), (int32u)messageCache, true, NULL );

	fn_00716040( nLog::info, (int32u*)&( (const nDatabase::tDatabaseObjectUpdate&)message ).GetUpdateID() ) << " closed" << nLog::report;
}

// HYPOTHESIS: the meaning of the message numbers; the second argument is the message's buffer.
// FUNCTION: STARFLEETOP 0x007254a0
void nSwitch::tProxyObjectDirectory::fn_slot5( int32u arg1, int32u arg2 )
{
	switch( arg1 )
	{
	default:
		tObjectDirectory::fn_slot5( arg1, arg2 );
		break;
	case 5:
		fn_00725340( (const nDataStore::tBuffer*)arg2 );
		break;
	case 4:
		fn_00725180( (const nDataStore::tBuffer*)arg2 );
		break;
	case 3:
		fn_00724fc0( (const nDataStore::tBuffer*)arg2 );
		break;
	}
}

// The global at 0x00c7fdc1 is the one <iostream> defines in every unit that includes it. Only <ios>
// is included, so that no second copy of the global after it is emitted.
#include <ios>

// FUNCTION: STARFLEETOP 0x00725520
// FUNCTION: STARFLEETOP 0x00725510
// FUNCTION: STARFLEETOP 0x00725500
static std::ios_base::Init _Ios_init;





// HYPOTHESIS: a global of an unnamed class at 0x00c7fdc0; its name is not known.
// FUNCTION: STARFLEETOP 0x00725560
// FUNCTION: STARFLEETOP 0x00725550
// FUNCTION: STARFLEETOP 0x00725540
fn_0074d8ad_Object g_00c7fdc0;

#include "unsorted/fn_00725570_owner.h"


















// FUNCTION: STARFLEETOP 0x00725570
void fn_00725570_owner::fn_00725570()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_00725570_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_00725570_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// HYPOTHESIS: the owner and the element are unknown; the shape (a vector of 0x30-byte virtual objects) is the only evidence.
class fn_00725a90_elem
{
public:
	virtual ~fn_00725a90_elem();
	// HYPOTHESIS: the assignment the vector's insert calls on each element is 0x00715500,
	// declared on fn_00715500_Object; MATCH-ONLY: this forwards to that one symbol.
	fn_00725a90_elem& operator=(const fn_00725a90_elem& _X)
		{((fn_00715500_Object*)this)->fn_00715500((int32u)&_X);
		return (*this); }
	char pad04[0x2c];
};

#include "unsorted/fn_00725a90_owner.h"











// HYPOTHESIS: the vector of these elements is a std::vector; its allocator's construct copies an element with the library's _Construct,
// out of line at 0x007259e0 (defined below under its table name).
void fn_007259e0( nSwitch::tUniqueName* _P, const nSwitch::tUniqueName& _V );

template<> inline void std::allocator<fn_00725a90_elem>::construct( pointer _P, const fn_00725a90_elem& _V )
{
	fn_007259e0( (nSwitch::tUniqueName*)_P, (const nSwitch::tUniqueName&)_V );
}

// FUNCTION: STARFLEETOP 0x007255c0
template<> void std::vector<fn_00725a90_elem>::insert( iterator _P, size_type _M, const fn_00725a90_elem& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_007255c0_use( std::vector<fn_00725a90_elem> * elements, const fn_00725a90_elem & value )
{
	void ( std::vector<fn_00725a90_elem>::*insert )( fn_00725a90_elem *, unsigned int, const fn_00725a90_elem & ) = &std::vector<fn_00725a90_elem>::insert;
	( elements->*insert )( elements->begin(), 1, value );
}

// HYPOTHESIS: the SDK defines tOptex's destructor and Leave inline; the unit expands both.
inline tOptex::~tOptex()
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

inline void tOptex::Leave()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections) {
			::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
		} else {
			--fpSharedInfo->fRecurseCount;
			if (fpSharedInfo->fRecurseCount > 0) {
				::InterlockedDecrement(&fpSharedInfo->fLockCount);
			} else {
				fpSharedInfo->fThreadId = 0;
				if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
					::SetEvent(fEvent);
			}
		}
	}
}

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_00725890_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_00725890_owner
{
public:
	~fn_00725890_owner();

	tOptex fOptex;
	int f14;
	fn_00725890_node* f18;
};

// FUNCTION: STARFLEETOP 0x00725890
fn_00725890_owner::~fn_00725890_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// HYPOTHESIS: the library allocator construct() instantiation for nSwitch::tUniqueName.
// FUNCTION: STARFLEETOP 0x007259e0
void fn_007259e0( nSwitch::tUniqueName* _P, const nSwitch::tUniqueName& _V )
{
	new ( (void*)_P ) nSwitch::tUniqueName( _V );
}

// HYPOTHESIS: the deleting destructor of the vector, which the compiler writes: the destructor's body, then delete this.
// FUNCTION: STARFLEETOP 0x00725a30
fn_00725a90_owner* fn_00725a90_owner::fn_00725a30(unsigned char flags)
{
	fn_00725a90_elem* e = last;
	for (fn_00725a90_elem* p = first; p != e; ++p)
		p->~fn_00725a90_elem();
	operator delete(first);
	first = 0;
	last = 0;
	end = 0;
	if (flags & 1)
		operator delete(this);
	return this;
}

// FUNCTION: STARFLEETOP 0x00725a90
void fn_00725a90_owner::fn_00725a90()
{
	fn_00725a90_elem* e = last;
	for (fn_00725a90_elem* p = first; p != e; ++p)
		p->~fn_00725a90_elem();
	operator delete(first);
	first = 0;
	last = 0;
	end = 0;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00725b30
void fn_00725b30()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00725b40
void fn_00725b40()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00725b50
void fn_00725b50()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdc5; its name is not known.
// FUNCTION: STARFLEETOP 0x00725ba0
// FUNCTION: STARFLEETOP 0x00725b90
// FUNCTION: STARFLEETOP 0x00725b80
fn_0074d41f_Object g_00c7fdc5;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdc4; its name is not known.
// FUNCTION: STARFLEETOP 0x00725be0
// FUNCTION: STARFLEETOP 0x00725bd0
// FUNCTION: STARFLEETOP 0x00725bc0
fn_0074d8ad_Object g_00c7fdc4;

// The includes sit here so the line records of the functions above stay as they are.
#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: StreamOut inlines the int32s write
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"

// FUNCTION: STARFLEETOP 0x00725bf0
void tDateAndTime::StreamOut( nDataStore::tOutput& output ) const
{
	output << fTime;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00725e00
void fn_00725e00()
{
	atexit(fn_004bd431);
}

// Unit:      unsorted/nSwitch__tUniqueName.cpp
// Functions: 0x00714f10 to 0x00715ed0, 11 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_00402e5d_streambuf.h"	// MATCH-ONLY: the streams' members are called, never emitted here
#include "unsorted/fn_0041a2f0_ostream.h"
#define STRINGBUF_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: the string buffer's destructor (0x00403a44) is called, never emitted here
#include "unsorted/fn_0042d292_stringstream.h"
#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in fn_00428313.cpp (0x00428313)
#define UNIQUE_NAME_OPTEX fn_004296c8_optex	// MATCH-ONLY: ~tUniqueName expands ~tOptex
#define VECTOR_BYTE_INLINE_RESERVE	// MATCH-ONLY: 0x00715cd0 expands reserve
#define VECTOR_BYTE_INLINE_ASSIGN	// MATCH-ONLY: 0x00715500 expands the assignment
#define VECTOR_BYTE_OWN_CLEAR// MATCH-ONLY: clear and _Destroy are defined below
#define VECTOR_BYTE_OWN_DESTROY
#define UNIQUE_NAME_APPEND
#include "unsorted/fn_00428430_vector.h"
#include <new>
#include "Common/Thread/Optex.h"

// MATCH-ONLY: most functions here expand the SDK's inline tOptex::Enter, while 0x00715ac0 and
// 0x00715c00 call its out-of-line copy (0x00429717). With the body on tOptex itself the unit would
// emit a second copy of it, so it stands on a class that adds nothing to tOptex.
class fn_007158e0_optex : public tOptex
{
public:
	void Enter();
};

#define GUARD_ENTER_OPTEX fn_007158e0_optex
#include "unsorted/fn_00429a18_guard.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/OSVersion.h"
#include "Common/Thread/Optex.inl"
#include "unsorted/fn_0053f5ad_owner.h"
#include "unsorted/fn_00715500_Object.h"
#include "unsorted/fn_00715ac0_object.h"
#include "unsorted/fn_005c72c4_tree.h"
#include "unsorted/nSwitch__tUniqueName.h"

// MATCH-ONLY: the linker shares one empty body (0x006dfe40) between the _Destroy of every vector of
// plain values, and the symbol table names it for unsigned short; the cast calls it by that name.
struct fn_006dfe40_access : public std::vector< int16u >
{
	void Destroy( int16u* first, int16u* last ) { _Destroy( first, last ); }
};

inline void std::vector< int8u >::_Destroy( iterator _F, iterator _L )
{
	( (fn_006dfe40_access*)this )->Destroy( (int16u*)_F, (int16u*)_L );
}

// The library's vector<unsigned char>::clear, which the stream operator in StreamIn expands.
// MATCH-ONLY: specialized because the range erase it calls is claimed on fn_0053f5ad_owner
// (0x0053f5ad).
inline void std::vector< int8u >::clear()
{
	( (fn_0053f5ad_owner*)this )->fn_0053f5ad( (char*)begin(), (char*)end() );
}

// The SDK's inline tOptex members, which Optex.h only declares. TryEnter stays a call.
inline void tOptex::Wait()
{
	::WaitForSingleObject( fEvent, INFINITE );
}

inline void fn_007158e0_optex::Enter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	if( fUseCriticalSections )
	{
		::EnterCriticalSection( &( fpSharedInfo->fCriticalSection ) );
		return;
	}

	if( TryEnter() )
	{
		return;
	}

	int32u threadId = ::GetCurrentThreadId();

	if( ::InterlockedIncrement( &fpSharedInfo->fLockCount ) == 1 )
	{
		fpSharedInfo->fThreadId = threadId;
		fpSharedInfo->fRecurseCount = 1;
	}
	else
	{
		if( fpSharedInfo->fThreadId == threadId )
		{
			fpSharedInfo->fRecurseCount++;
		}
		else
		{
			Wait();

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

inline void tOptex::Leave()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else
		{
			--fpSharedInfo->fRecurseCount;
			if( fpSharedInfo->fRecurseCount > 0 )
			{
				::InterlockedDecrement( &fpSharedInfo->fLockCount );
			}
			else
			{
				fpSharedInfo->fThreadId = 0;
				if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
				{
					::SetEvent( fEvent );
				}
			}
		}
	}
}

// MATCH-ONLY: the scoped lock of the functions that call tOptex::Enter.
class fn_00715ac0_guard
{
public:
	fn_00715ac0_guard( tOptex* optex )
		: fOptex( optex )
	{
		Enter();
	}

	~fn_00715ac0_guard()
	{
		if( fNeedToLeave )
		{
			fOptex->Leave();
		}
	}

	void Enter()
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// MATCH-ONLY: the library's reserve with its own _Destroy, which 0x007158e0 expands to nothing;
// this unit's vector names a folded copy there (0x006dfe40), which 0x00715cd0 calls. _Eq and _Lt
// are the library's too, which the specialization in fn_00428430_vector.h leaves out.
struct fn_007158e0_vector : public std::vector< int8u >
{
	bool _Eq( const _Myt& _X ) const
	{
		return ( size() == _X.size() && std::equal( begin(), end(), _X.begin() ) );
	}
	bool _Lt( const _Myt& _X ) const
	{
		return ( std::lexicographical_compare( begin(), end(), _X.begin(), _X.end() ) );
	}
	void reserve( size_type _N )
	{
		if( capacity() < _N )
		{
			iterator _S = allocator.allocate( _N, (void *)0 );
			_Ucopy( _First, _Last, _S );
			_Destroy_elements( _First, _Last );
			allocator.deallocate( _First, _End - _First );
			_End = _S + _N;
			_Last = _S + size();
			_First = _S;
		}
	}
};

class fn_007134c0_Object;
fn_007134c0_Object* dc_GetSwitchThreadState();

// MATCH-ONLY: reaches the members of a tUniqueName; it adds nothing to it.
struct fn_00715500_access : public nSwitch::tUniqueName
{
	friend class fn_00715500_Object;
	friend class fn_00715ac0_object;
	friend struct fn_00715c00_key;
};

// MATCH-ONLY: the library's string inserter (0x00404e8a), which 0x00714f30 expands; as in Common/Log/Log.cpp.
inline std::ostream& fn_emit_00714f30( std::ostream& stream, const std::string& text )
{
	for( size_t i = 0; i < text.size(); ++i )
	{
		if( std::char_traits<char>::eq_int_type( std::char_traits<char>::eof(), stream.rdbuf()->sputc( text[i] ) ) )
			break;
	}
	return stream;
}

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00714f10
void* tUniqueName::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tUniqueName::~tUniqueName();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// MATCH-ONLY: the cast of 0x007134c0's result, as in the copy constructor below.
// FUNCTION: STARFLEETOP 0x00714f30
tUniqueName::tUniqueName( const std::string& name, const std::string& text ) :
	fAccess( ( (tThreadState*)dc_GetSwitchThreadState() )->DefaultThreadObjectUse() )
{
	std::stringstream stream;
	// MATCH-ONLY: leaves no code. The unused inline call takes enough of the compiler's allowance for
	// inlining that it calls ios_base's constructor (0x006f6b30), as the original does.
	text.max_size();

	fn_emit_00714f30( fn_emit_00714f30( stream, text ), name );
	fn_007158e0( stream.str().c_str() );
}

// MATCH-ONLY: the casts: 0x007134c0 returns the switch's tThreadState (unsorted/fn_00713000.cpp), and
// the assignment is declared on fn_00715500_Object.
// FUNCTION: STARFLEETOP 0x00715380
tUniqueName::tUniqueName( const tUniqueName& copy ) :
	fAccess( ( (tThreadState*)dc_GetSwitchThreadState() )->DefaultThreadObjectUse() )
{
	( (fn_00715500_Object*)this )->fn_00715500( (int32u)&copy );
}

}

// HYPOTHESIS: tUniqueName's operator=, under the class and signature its callers name it by.
// FUNCTION: STARFLEETOP 0x00715500
int fn_00715500_Object::fn_00715500( int32u arg )
{
	fn_00715500_access* name = (fn_00715500_access*)this;
	const fn_00715500_access* copy = (const fn_00715500_access*)arg;
	fn_00429a18_guard guard( (tOptex*)&name->fAccess );

	if( name != copy )
	{
		name->field_20 = copy->field_20;
	}
	return (int)name;
}

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00715750
tUniqueName::~tUniqueName()
{
	// HYPOTHESIS: waits for a user of the name to finish.
	fn_00429a18_guard guard( (tOptex*)&fAccess );
}

// FUNCTION: STARFLEETOP 0x007158e0
void tUniqueName::fn_007158e0( const char* text )
{
	fn_00429a18_guard guard( (tOptex*)&fAccess );

	int32 length = strlen( text );
	( (fn_007158e0_vector&)field_20 ).reserve( length );
	for( int32 i = 0; i < length; i++ )
	{
		field_20.push_back( text[i] );
	}
}

}

// HYPOTHESIS: tUniqueName's operator==, under the class and signature its callers name it by.
// FUNCTION: STARFLEETOP 0x00715ac0
char fn_00715ac0_object::fn_00715ac0(long v)
{
	fn_00715500_access* name = (fn_00715500_access*)this;
	fn_00715500_access* compare = (fn_00715500_access*)v;
	fn_00715ac0_guard guard( (tOptex*)&name->fAccess );

	if( ( (const fn_007158e0_vector&)name->field_20 )._Eq( compare->field_20 ) )
	{
		return true;
	}
	return false;
}

// HYPOTHESIS: tUniqueName's operator<, under the class and signature its callers name it by.
// FUNCTION: STARFLEETOP 0x00715c00
bool fn_00715c00_key::fn_00715c00(const fn_00715c00_key &_X) const
{
	fn_00715500_access* name = (fn_00715500_access*)this;
	fn_00715500_access* compare = (fn_00715500_access*)&_X;
	fn_00715ac0_guard guard( (tOptex*)&name->fAccess );

	return ( (const fn_007158e0_vector&)name->field_20 )._Lt( compare->field_20 );
}

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00715cd0
void tUniqueName::StreamIn( nDataStore::tInput& input )
{
	fn_00429a18_guard guard( (tOptex*)&fAccess );

	input >> field_20;
}

// FUNCTION: STARFLEETOP 0x00715ed0
void tUniqueName::StreamOut( nDataStore::tOutput& output ) const
{
	// HYPOTHESIS: the original's optex is mutable; the cast does the same here.
	fn_00429a18_guard guard( (tOptex*)&fAccess );

	output << field_20;
}

}

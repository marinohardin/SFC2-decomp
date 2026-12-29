//	tDelayedResult.h: a result that a thread waits for; name from the RTTI, vftable 0x007bb8c4.
//	Used by unsorted/fn_00722000.cpp and Switch/SwitchDirectory.cpp.

#if !defined( tDelayedResult_h )
#define tDelayedResult_h

#ifdef DELAYED_RESULT_MEMBERS
#include <vector>
#include "Common/SmartPtr.h"
#include "Common/Thread/ThreadEvent.h"

// MATCH-ONLY: the string's destructor as the original expands it, a call of _Tidy (0x005da20a). A string
// that the unit destroys itself would bring a copy of ~basic_string (0x005f762d) for the unwind code. The
// unit defines XSTRING_TIDY_FRIEND.
class fn_005da20a_text
{
public:
	static __forceinline void Tidy( std::string* text ) { text->_Tidy( true ); }
};

// MATCH-ONLY: the event's empty name. VC6 expands calls eight deep: the steps below put the string's
// constructor (0x0040a9ca) past that, so that it stays a call wherever a result is made, as in the
// original; the destructor is expanded.
template< int kStep >
struct tDelayedResult_nameStep
{
	static __forceinline void Make( std::string* name, const std::allocator<char>& al )
	{
		tDelayedResult_nameStep< kStep - 1 >::Make( name, al );
	}
};
struct tDelayedResult_nameText : public std::string
{
	__forceinline tDelayedResult_nameText( const std::allocator<char>& al ) :
		std::basic_string< char, std::char_traits< char >, std::allocator< char > >( "", al )
	{
	}
};
template<>
struct tDelayedResult_nameStep< 0 >
{
	static __forceinline void Make( std::string* name, const std::allocator<char>& al )
	{
		( (tDelayedResult_nameText*)name )->tDelayedResult_nameText::tDelayedResult_nameText( al );
	}
};
class tDelayedResult_name
{
public:
	__forceinline tDelayedResult_name()
	{
		tDelayedResult_nameStep< 4 >::Make( (std::string*)this, std::allocator<char>() );
	}
	__forceinline ~tDelayedResult_name()
	{
		fn_005da20a_text::Tidy( (std::string*)this );
	}
	const std::string& Get() const { return *(const std::string*)this; }

private:
	int32u fString[ sizeof( std::string ) / 4 ];
};
#endif

// HYPOTHESIS: the layout, from the constructor that 0x00720540 expands (0x28 bytes).
// MATCH-ONLY: a unit that makes one defines DELAYED_RESULT_MEMBERS first; the other calls the
// destructor (0x007224e0) directly, for which it must not be virtual.
template< class tType >
class tDelayedResult
#ifdef DELAYED_RESULT_MEMBERS
	: public tRefCount
#endif
{
public:
#ifdef DELAYED_RESULT_MEMBERS
	__forceinline tDelayedResult() : field_08( false, true, tDelayedResult_name().Get() ),field_14( std::allocator< int16u >() ), field_24( -1 ) {}
	virtual ~tDelayedResult();

	// HYPOTHESIS: one inline member, as in 0x00720b30; the name is not recovered.
	__forceinline void SetResult( const tType& result )
	{
		(tType&)field_14 = result;
		field_08.Signal();
	}

	tThreadEvent field_08;
	// HYPOTHESIS: the result, a tType. MATCH-ONLY: the symbol table names the string's constructor
	// (0x006dbb20) for this vector, whose body the linker shares.
	std::vector< int16u > field_14;
	int32 field_24;
#else
	~tDelayedResult();
#endif
	tDelayedResult* scalar_deleting_destructor( unsigned char flags );
};

#endif

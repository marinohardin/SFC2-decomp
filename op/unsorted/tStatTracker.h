//	tStatTracker.h
//
//	The statistics registry and the counters it hands out. Names and access from the exe's and
//	the SDK's symbols.
//
#if !defined( tStatTracker_h )
#define tStatTracker_h

#include "Common/AutoPtr.h"
#include <string>

// HYPOTHESIS: the counter holds an owns flag followed by the pointer, deleted when the flag is
// set; the member's type and name are not evidenced.  It is not a std::auto_ptr: the constructor
// (0x0059a1cf) leaves the pointer unset when the flag is clear.  The assignment is 0x0059a1f8.
template<class T>
struct fn_0059a1cf_pointer
{
	T* get() const { return fPtr; }
	~fn_0059a1cf_pointer()
	{
		if( fOwns )
			delete fPtr;
	}

	bool	fOwns;
	T*	fPtr;
};

template<class T>
class tStatCounter
{
public:
	tStatCounter( T* p = 0 );
#if defined( SFCOP_STATCOUNTER_FROM_VALUE )
	// HYPOTHESIS: the counter of a value it does not own, as tStats::GetCounter32 (0x00712e70)
	// expands it; the original's parameter is not known.
	// MATCH-ONLY: only in the unit that asks for it.
	tStatCounter( T& value )
	{
		field_0.fPtr = &value;
		field_0.fOwns = false;
	}
#endif
	// HYPOTHESIS: the copy 0x005d4a81 expands: an empty counter, then the assignment.
	tStatCounter( const tStatCounter& other )
	{
		field_0.fOwns = false;
		field_0.fPtr = 0;
		*this = other;
	}
	// MATCH-ONLY: throw() in the one unit that asks for it: 0x005d4a81 sets no unwind frame around
	// the call, and 0x005d49ad no longer matches when its unit sees it.
#if defined( SFCOP_STATCOUNTER_ASSIGN_NOTHROW )
	tStatCounter& operator=( const tStatCounter& other ) throw();
#else
	tStatCounter& operator=( const tStatCounter& other );
#endif
	// HYPOTHESIS: the increment 0x005992f5 expands on its counter. It loads the value, adds one and
	// stores it; without the volatile the compiler increments it in place.
	T operator++() { return ++*(volatile T*)field_0.get(); }
	// HYPOTHESIS: the decrement 0x0059942a expands: a load, a decrement and a store.
	T operator--( int ) { T value = *field_0.get(); *field_0.get() = value - 1; return value; }

	fn_0059a1cf_pointer<T> field_0;
};

// HYPOTHESIS: the object the tracker owns, by its virtual destructor alone.
class fn_0070f480_Object
{
public:
	virtual ~fn_0070f480_Object();
};

class tStatTracker
{
public:
	static tStatTracker* Instance();	// 0x0070f370, allocates 0xc bytes
	tStatCounter<long> GetCounter32( const std::string& name );

private:
	tStatTracker();	// 0x0070f440
	virtual ~tStatTracker();	// 0x0070f480

	friend std::auto_ptr<tStatTracker>;

	// The SDK library's symbol; the object is at 0x00c7fcb8.
	static std::auto_ptr<tStatTracker> fStatTracker;

	// HYPOTHESIS: the constructor clears a flag and a pointer; the destructor deletes the object the
	// pointer names through its first virtual slot. Their names and its class are not recovered.
	bool field_04;
	fn_0070f480_Object* field_08;
};

typedef char tStatTracker_size_is_0xc[ sizeof( tStatTracker ) == 0xc ? 1 : -1 ];
typedef char tStatCounter_long_size_is_0x8[ sizeof( tStatCounter<long> ) == 0x8 ? 1 : -1 ];

#endif

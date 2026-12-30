// Common/Thread/Thread.h

#if !defined( Thread_h )
#define Thread_h

#include "Common/BaseTypes.h"
#include "Common/Callback.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/ThreadEvent.h"
#include "Common/Thread/ResourceGuard.h"
#include "Common/DataStore/Streamable.h"

// HYPOTHESIS: the SDK declares tInterlockedType, tInterlockedScalar and tCallStack in
// Common/Thread/InterlockedType.h, Common/Thread/InterlockedScalar.h and
// Common/Debug/CallStack.h; they stay here, in the SDK's form and with only what tThread
// uses, until those headers exist.

// CLASS PURPOSE: Instances of this class will be accessed by multiple
// threads. So, all members of this class (except the constructor and
// destructor) must be thread-safe.
template< typename tType >
class tInterlockedType
{
public:
//Setup
	// Note: Constructors & destructors are always thread safe
	tInterlockedType( const tType& value );
	virtual ~tInterlockedType();

//Accessors
	operator tType() const;

protected:
//Operations
	virtual void OnValChanged( const tType& newValue, const tType& prevValue ) const;
	tType SetVal( const tType& newValue );

//Accessors
	tType& GetVal();

//Fields
	// Guard for use by derived class functions
	mutable tResourceGuard fResourceGuard;

private:
//Hidden
	tInterlockedType( const tInterlockedType& copy );
	tInterlockedType& operator=( const tInterlockedType& copy );

//Fields
protected:
	tType fValue;
};

// MATCH-ONLY: left out where INTERLOCKED_OUT_OF_LINE_TYPE_CONSTRUCTOR is defined, for the units that call
// the game's copy of the <bool> instance (0x005d8ef2) and must emit none of their own.
#ifndef INTERLOCKED_OUT_OF_LINE_TYPE_CONSTRUCTOR
// The <bool> instance, claimed in unsorted/fn_005D8000.cpp.
// FUNCTION: STARFLEETOP 0x005d8ef2
template< typename tType >
inline tInterlockedType<tType>::tInterlockedType( const tType& value )
{
	fValue = value;
}
#endif

// MATCH-ONLY: left out where INTERLOCKED_OUT_OF_LINE_CONVERSION is defined, for the units that call
// the game's copy of the <bool> instance (0x005d8f12) and must emit none of their own.
#ifndef INTERLOCKED_OUT_OF_LINE_CONVERSION
// The <bool> instance, claimed in unsorted/fn_005D8000.cpp.
// FUNCTION: STARFLEETOP 0x005d8f12
template< typename tType >
inline tInterlockedType<tType>::operator tType() const
{
	tResourceGuard::tGuard guard( fResourceGuard );
	return fValue;
}
#endif

// The <long> instance, claimed in unsorted/fn_0071D1F0.cpp.
// FUNCTION: STARFLEETOP 0x0071d350
// FUNCTION: STARFLEETOP 0x0071d340
template< typename tType >
inline tInterlockedType<tType>::~tInterlockedType()
{
}

template< typename tType >
inline tType& tInterlockedType< tType >::GetVal()
{
	return fValue;
}

// MATCH-ONLY: left out where INTERLOCKED_OUT_OF_LINE_SET_VAL is defined, for the unit that calls
// the game's copy of the <bool> instance (0x005d8f37) and must emit none of its own.
#ifndef INTERLOCKED_OUT_OF_LINE_SET_VAL
// The <bool> instance, claimed in unsorted/fn_005D8000.cpp.
// FUNCTION: STARFLEETOP 0x005d8f37
template< typename tType >
inline tType tInterlockedType< tType >::SetVal( const tType& newValue )
{
	tType& value = GetVal();
	if( value != newValue )
	{
		tType prevValue = value;
		value = newValue;
		OnValChanged( newValue, prevValue );
	}

	return value;
}
#endif

template< typename tType >
inline void tInterlockedType< tType >::OnValChanged( const tType& newValue, const tType& prevValue ) const
{
}

// CLASS PURPOSE:
// Instances of this class will be accessed by multiple threads. So,
// all members of this class (except the constructor and destructor)
// must be thread-safe.
template< typename tType >
class tInterlockedScalar : public tInterlockedType< tType >
{
public:
//Setup
	tInterlockedScalar( tType value = tType() );
	~tInterlockedScalar();

//Operations
	tType operator=( tType value );
#if !defined( THREAD_NO_STEPS_OR_STACK_WORK )	// MATCH-ONLY: set by fn_005D6000.cpp; the declarations swap two register loads in 0x005d6617
	tType operator++();
	tType operator++( int );
	tType operator--( int );
#endif
};

// MATCH-ONLY: left out where INTERLOCKED_OUT_OF_LINE_ASSIGN is defined, for the units that call
// the game's copy of the <bool> instance (0x005d8e25) and must emit none of their own.
#ifndef INTERLOCKED_OUT_OF_LINE_ASSIGN
// The <bool> instance, claimed in unsorted/fn_005D8000.cpp.
// FUNCTION: STARFLEETOP 0x005d8e25
template< typename tType >
inline tType tInterlockedScalar<tType>::operator=( tType value )
{
	tResourceGuard::tGuard guard( fResourceGuard );

	return( SetVal( value ) );
}
#endif

#if !defined( THREAD_NO_STEPS_OR_STACK_WORK )
// HYPOTHESIS: the prefix form; the one use recovered (0x0071cc20) drops the result. The cast is
// for the explicit instances on an enum.
template< typename tType >
inline tType tInterlockedScalar<tType>::operator++()
{
	tResourceGuard::tGuard guard( fResourceGuard );

	return( SetVal( (tType)( GetVal() + 1 ) ) );
}

// The postfix form: 0x0071eb90 keeps the value from before the change.
template< typename tType >
inline tType tInterlockedScalar<tType>::operator++( int )
{
	tResourceGuard::tGuard guard( fResourceGuard );

	tType prevValue = GetVal();
	SetVal( (tType)( prevValue + 1 ) );
	return( prevValue );
}

// HYPOTHESIS: the postfix form; the one use recovered (0x0071cdf0) drops the result, but only this
// form gives its register allocation.
template< typename tType >
inline tType tInterlockedScalar<tType>::operator--( int )
{
	tResourceGuard::tGuard guard( fResourceGuard );

	tType prevValue = GetVal();
	SetVal( (tType)( prevValue - 1 ) );
	return( prevValue );
}
#endif

template< typename tType >
inline tInterlockedScalar<tType>::tInterlockedScalar( tType value ) :
	tInterlockedType<tType>( value )
{
}

// MATCH-ONLY: left out where INTERLOCKED_OUT_OF_LINE_DESTRUCTOR is defined, for the units that must
// emit no copy of the <bool> instance (0x005d8ee4).
#ifndef INTERLOCKED_OUT_OF_LINE_DESTRUCTOR
template< typename tType >
inline tInterlockedScalar<tType>::~tInterlockedScalar()
{
}
#endif

class tCallStack : public nDataStore::tStreamable
{
public:
// Setup
	tCallStack( bool recordCurStack = true );
	virtual ~tCallStack();
#if !defined( THREAD_NO_STEPS_OR_STACK_WORK )
	tCallStack& operator=( const tCallStack& copy );
#endif

// Operations
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );
	void ClearStackInfo();
#if !defined( THREAD_NO_STEPS_OR_STACK_WORK )
	void AddCallstack( const tCallStack& callStack );
	void CompactStack();
	void BuildCallStack();
#endif

protected:
// Types
	enum
	{
		kMaxStackTrace = 200
	};
#if !defined( THREAD_NO_STEPS_OR_STACK_WORK )
	struct tCompactStackPred;
#endif
// Fields
	int32u			fCallStackSize;
	std::string		fCallStack[ kMaxStackTrace ];
};

#if !defined( THREAD_NO_STEPS_OR_STACK_WORK )
std::ostream& operator<<( std::ostream& stream, tCallStack& callStack );
#endif

// CLASS PURPOSE: A class that encapsulates threading
class tThread
{
public:
// Types
	typedef tCallback< int32 > iThreadCallback;

// Setup
	tThread();
	~tThread();

// Operations
	bool StartWork( iThreadCallback* workItem, int32 context );
	void StopThread( int32u waitTime = 0 );

	// HYPOTHESIS: the enumerators are the SDK's; the original's names and values are not
	// recovered (the symbol of 0x006ff6d0 only names the type).
	enum ThreadPriority
	{
		kThreadPriorityIdle = 0,
		kThreadPriorityLow,
		kThreadPriorityBelowNormal,
		kThreadPriorityNormal,
		kThreadPriorityAboveNormal,
		kThreadPriorityHigh,
		kThreadPriorityRealTime
	};

	void mSetPriority( ThreadPriority priority );

// Accessors
	bool Working() const;
	bool Alive() const;

protected:
// Operations
	// HYPOTHESIS: the thread's work loop (the SDK's Work), 0x006ff710; no symbol names it.
	void fn_006ff710();
	static unsigned int __stdcall ThreadProc( void* param );

// Fields
	// HYPOTHESIS: fThread is the thread handle; the SDK also has fWaitingForThreadID and
	// fWaitingForOptex here, this build's layout has no room for them.
	int32u			fThread;			// 0x00
	tThreadEvent	fWorktimeEvent;		// 0x04
	tThreadEvent	fShutdownCompleteEvent;	// 0x10
	unsigned int	fThreadID;			// 0x1c

	// HYPOTHESIS: Working() reads fWorking, Alive() fAlive.
	tInterlockedScalar< bool >	fWorking;	// 0x20
	tInterlockedScalar< bool >	fAlive;		// 0x40
	iThreadCallback* fWorkItem;			// 0x60
	int32			fContext;			// 0x64
	tOptex			fStartUpGuard;		// 0x68, built with (kUseThreadObject, 4000)

	tCallStack		fCallStackOfCallingThread;	// 0x7c

private:
//Hidden
	tThread( const tThread& copy );
	tThread& operator=( const tThread& copy );
};

typedef char tThread_size_check[ sizeof( tThread ) == 0xd0c ? 1 : -1 ];

#endif

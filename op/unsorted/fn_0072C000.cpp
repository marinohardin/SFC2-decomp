// Unit:      unsorted/fn_0072C000.cpp
// Functions: 0x0072c080 to 0x0072cec0, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/SmartPtr.h"
#include "unsorted/tLanguageTag.h"

// MATCH-ONLY: <new> declares operator delete as not throwing, so the destructors store no state
// before they destroy fOptex.
#include <new>
#include <vector>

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

// MATCH-ONLY: the wrapper destructors below expand the SDK's inline tOptex::Enter, while the owners'
// destructors after them (0x0072c840 and on) call its out-of-line copy. With the body on tOptex
// itself the compiler expands it in both, so it stands here on a class that adds nothing to tOptex.
class fn_0072c2d0_optex : public tOptex
{
public:
	void Enter();
};

inline void fn_0072c2d0_optex::Enter()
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
			::WaitForSingleObject( fEvent, INFINITE );

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

template< typename tPtrType >
inline void tSingleAccessWrapper<tPtrType>::Delete()
{
	static_cast< fn_0072c2d0_optex& >( fPointerOptex ).Enter();
	if( fpPointer != NULL )
	{
		delete fpPointer;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

// HYPOTHESIS: a library tree (map or set); 0x0072c210 is its destructor. Its key and value types
// are not known, so its members are not declared.
class fn_0072c210_tree
{
public:
	void fn_0072c210();
};

// MATCH-ONLY: the class whose pointer the wrapper at 0x0072c080 holds; its destructor is the call
// to 0x0072c210, by the name the symbol table gives that function.
class fn_0072c080_pointee : public fn_0072c210_tree
{
public:
	~fn_0072c080_pointee() { fn_0072c210(); }
};

typedef tSingleAccessWrapper< fn_0072c080_pointee > fn_0072c080_wrapper;

// MATCH-ONLY: written as a specialization so that the claim has a line of its own.
// FUNCTION: STARFLEETOP 0x0072c080
template<> tSingleAccessWrapper< fn_0072c080_pointee >::~tSingleAccessWrapper()
{
	Delete();
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
void fn_emit_0072c080( fn_0072c080_wrapper* wrapper )
{
	wrapper->~fn_0072c080_wrapper();
}

#include "unsorted/fn_0072b7c0_tree.h"
#include "unsorted/fn_0072d250_type.h"

// MATCH-ONLY: the library member claimed at 0x0072b7c0, by a name of its own: named as the library's, VC6 would emit a second copy here.
struct fn_0072b7c0_owner { fn_0072b7c0_tree::iterator fn_0072b7c0( fn_0072b7c0_tree::iterator _P ); };

struct fn_0072c210_impl : public fn_0072b7c0_tree
{
	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			((fn_0072bba0_Tree *)this)->fn_0072bba0( (fn_0072bba0_Node *)_Right( next ) );
			next = _Left( next );
			((fn_0072d250_type *)&_Value( root ))->fn_0072d250( 0 );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase.
	void	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				( (fn_0072b7c0_owner*)this )->fn_0072b7c0( first++ );
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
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
// FUNCTION: STARFLEETOP 0x0072c210
void fn_0072c210_tree::fn_0072c210()
{
	((fn_0072c210_impl *)this)->destroy();
}

// HYPOTHESIS: the element of the vector whose _Destroy is 0x0072c420: 4 bytes, of unknown type,
// with its destructor at 0x00722c10. The symbol table gives that _Destroy the name of 0x0072a7e0,
// whose elements have another destructor (0x00729470), so 0x0072c2d0 waits for its correction.
class fn_0072c2d0_elem
{
public:
	~fn_0072c2d0_elem();

	int f00;
};

// HYPOTHESIS: the element of the vector whose _Destroy is 0x0072d340; its type and size are not
// known.
class fn_0072c5a0_elem
{
public:
	~fn_0072c5a0_elem();

	int f00;
};

// HYPOTHESIS: the vector whose _Destroy is 0x0072a7e0: 4-byte elements of unknown type, destroyed by
// 0x00729470. The SDK evidence names both after tSmartPtr<tLanguageTag>, whose vector and
// destructor are 0x007212e0 and 0x005d8703, so 0x0072c6f0 differs in that one name.
class fn_0072a7e0_elem { public: ~fn_0072a7e0_elem(); int f00; };
class fn_0072c6f0_vector : public std::vector< fn_0072a7e0_elem >
{
};

typedef tSingleAccessWrapper< std::vector< fn_0072c2d0_elem > > fn_0072c2d0_wrapper;
// HYPOTHESIS: the bytes show elements with no destructor, not their type; int16u is the one the
// symbol table knows the folded _Destroy (0x006dfe40) under.
typedef tSingleAccessWrapper< std::vector< int16u > > fn_0072c450_wrapper;
typedef tSingleAccessWrapper< std::vector< fn_0072c5a0_elem > > fn_0072c5a0_wrapper;
typedef tSingleAccessWrapper< fn_0072c6f0_vector > fn_0072c6f0_wrapper;

// FUNCTION: STARFLEETOP 0x0072c420
template<> void std::vector< fn_0072c2d0_elem >::_Destroy( fn_0072c2d0_elem* _F, fn_0072c2d0_elem* _L )
{
	for( ; _F != _L; ++_F )
		allocator.destroy( _F );
}

// MATCH-ONLY: the destructors are written as specializations so that each claim has a line of its
// own.
// FUNCTION: STARFLEETOP 0x0072c2d0
template<> tSingleAccessWrapper< std::vector< fn_0072c2d0_elem > >::~tSingleAccessWrapper()
{
	Delete();
}

// FUNCTION: STARFLEETOP 0x0072c450
template<> tSingleAccessWrapper< std::vector< int16u > >::~tSingleAccessWrapper()
{
	Delete();
}

// FUNCTION: STARFLEETOP 0x0072c5a0
template<> tSingleAccessWrapper< std::vector< fn_0072c5a0_elem > >::~tSingleAccessWrapper()
{
	Delete();
}

// FUNCTION: STARFLEETOP 0x0072c6f0
template<> tSingleAccessWrapper< fn_0072c6f0_vector >::~tSingleAccessWrapper()
{
	Delete();
}

// MATCH-ONLY: a user so that the specializations above are emitted out of line.
void fn_emit_0072c2d0( fn_0072c2d0_wrapper* first, fn_0072c450_wrapper* second, fn_0072c5a0_wrapper* third, fn_0072c6f0_wrapper* fourth )
{
	first->~fn_0072c2d0_wrapper();
	second->~fn_0072c450_wrapper();
	third->~fn_0072c5a0_wrapper();
	fourth->~fn_0072c6f0_wrapper();
}

// HYPOTHESIS: the owners and the node are unknown; the shape (that of STARFLEETOP 0x00725890: an optex, a flag
// and a node that holds another optex at +4) is the only evidence.
class fn_0072c840_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_0072c840_owner
{
public:
	~fn_0072c840_owner();

	tOptex fOptex;
	int f14;
	fn_0072c840_node* f18;
};

// FUNCTION: STARFLEETOP 0x0072c840
fn_0072c840_owner::~fn_0072c840_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

class fn_0072c990_owner
{
public:
	~fn_0072c990_owner();

	tOptex fOptex;
	int f14;
	fn_0072c840_node* f18;
};

// FUNCTION: STARFLEETOP 0x0072c990
fn_0072c990_owner::~fn_0072c990_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

class fn_0072cc20_owner
{
public:
	~fn_0072cc20_owner();

	tOptex fOptex;
	int f14;
	fn_0072c840_node* f18;
};

// FUNCTION: STARFLEETOP 0x0072cc20
fn_0072cc20_owner::~fn_0072cc20_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

class fn_0072cd70_owner
{
public:
	~fn_0072cd70_owner();

	tOptex fOptex;
	int f14;
	fn_0072c840_node* f18;
};

// FUNCTION: STARFLEETOP 0x0072cd70
fn_0072cd70_owner::~fn_0072cd70_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

class fn_0072cec0_owner
{
public:
	~fn_0072cec0_owner();

	tOptex fOptex;
	int f14;
	fn_0072c840_node* f18;
};

// FUNCTION: STARFLEETOP 0x0072cec0
fn_0072cec0_owner::~fn_0072cec0_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// Unit:      unsorted/fn_0056E000.cpp
// Functions: 0x0056edfe to 0x0056ef05, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <typeinfo>
#include "Common/Thread/Optex.h"
#include "Common/DynamicAllocator.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Database/DatabaseObject.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/tTurn.h"
#include "unsorted/tAuctionItem.h"
#include <vector>
#include "Common/Database/Evaluator.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_005718ab_object.h"
extern void* g_007b2a60[];
#include "unsorted/fn_005598e2_tree.h"

class tNotify;

using nDatabase::tDatabaseObject;

// HYPOTHESIS: the query below is declared as unsorted/fn_0056F000.cpp declares it; the vector is
// in unsorted/fn_00571a7a_vector.h; empty lines keep the line numbers.
#include "unsorted/fn_00571a7a_vector.h"













namespace nDatabase {
	template <class T> class tQuery {
	public:
		virtual ~tQuery();
		virtual void fn_0056f04f(void *value);
		virtual bool operator()(const T *value) const;
		fn_00571a7a_vector m_results;
	};
}

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// fn_005719df_map is in unsorted/fn_00571a7a_vector.h; empty lines keep the line numbers.





#include "unsorted/fn_0056edfe_owner.h"




















// FUNCTION: STARFLEETOP 0x0056edfe
void fn_0056edfe_owner::fn_0056edfe()
{
	fn_0056edfe_elem *last = m_08;
	fn_0056edfe_elem *first = m_04;
	for ( ; first != last; ++first )
		first->~fn_0056edfe_elem();
	operator delete( m_04 );
	m_04 = 0;
	m_08 = 0;
	m_0c = 0;
}

typedef std::vector< nDatabase::tEval<tNotify>* > fn_0056ee33_vector;

// The library's constructor of a query's vector of evaluators.
// MATCH-ONLY: written as a specialization so the copy has a source line in this unit, and called
// under inline_depth(0) so that it is emitted out of line.
// FUNCTION: STARFLEETOP 0x0056ee33
template<>
std::vector< nDatabase::tEval<tNotify>* >::vector( const std::allocator< nDatabase::tEval<tNotify>* >& _Al )
	: allocator( _Al ), _First( 0 ), _Last( 0 ), _End( 0 )
{}

// MATCH-ONLY: never called; makes VC6 emit the specialization above, and not the destructor.
#pragma inline_depth( 0 )
void fn_0056ee33_use( void* p )
{
	new( p ) std::vector< nDatabase::tEval<tNotify>* >;
}
#pragma inline_depth()

// HYPOTHESIS: the library's single erase for this element, as for 0x0053f546.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0056ee4b
template<>
std::vector< tAuctionItem >::iterator std::vector< tAuctionItem >::erase( iterator _P )
{
	tAuctionItem *last = _Last;
	tAuctionItem *dest = _P;
	for ( tAuctionItem *src = _P + 1; src != last; ++dest, ++src )
		*dest = *src;
	tAuctionItem *e = _Last;
	for ( tAuctionItem *p = e - 1; p != e; ++p )
		p->~tAuctionItem();
	--_Last;
	return _P;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0056ee4b_use( std::vector< tAuctionItem >& v )
{
	tAuctionItem* (std::vector< tAuctionItem >::*single_erase)( tAuctionItem* ) = &std::vector< tAuctionItem >::erase;
	(v.*single_erase)( v.begin() );
}

// HYPOTHESIS: the tree's _Lbound, as 0x0055973a calls it.
// FUNCTION: STARFLEETOP 0x0056eeb2
fn_005598e2_tree::node *fn_005598e2_tree::fn_0056eeb2(const nDatabase::tID &_Kv) const
{
	node *_X = _Head->_Parent;
	node *_Y = _Head;
	while (_X != _Nil)
		if (_X->_Value < _Kv)
			_X = _X->_Right;
		else
			_Y = _X, _X = _X->_Left;
	return (_Y);
}

// The class is in unsorted/fn_0056ef05_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_0056ef05_owner.h"















// HYPOTHESIS: the destructor of tQuery<tTurn> (it stores that class's vftable, 0x007b2a60),
// written as the function 0x005718ab calls.
// MATCH-ONLY: the vftable is stored by hand.
// FUNCTION: STARFLEETOP 0x0056eee7
void fn_005718ab_object::fn_0056eee7()
{
	*(void**)this = g_007b2a60;
	( (fn_005717f7_vector*)( (char*)this + 4 ) )->~fn_005717f7_vector();
}

// FUNCTION: STARFLEETOP 0x0056eef5
void nDatabase::tQuery<tTurn>::fn_0056f04f(void *value) { m_results.fn_00571a69(value); }

// FUNCTION: STARFLEETOP 0x0056ef05
void fn_0056ef05_owner::fn_0056ef05(const nDatabase::tQuery<tTurn> &query, fn_00571a58_owner *result, bool mustLockAll)
{
	tOptex::tGuard guard(&fAccess);
	long allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(tTurn));
	// MATCH-ONLY: the assertion names the original's Database.h (the body is that header's
	// member template); the named #line gives __FILE__ that header until it is rebuilt there.
#line 210 "../Common/Database/Database.h"
	validate(allocID != kInvalidAllocatorID);
#line 183 "fn_0056E000.cpp"
	fn_00571a7a_vector &objects = fTypeIndex.fn_005719df(allocID);
	bool lockFailed = false;
	fn_00571a7a_vector holdResult;
	for (void **i = objects.begin(); i != objects.end() && !lockFailed; i++) {
		tTurn *pObject = static_cast<tTurn *>((tDatabaseObject *)*i);
		if (query(pObject)) {
			pObject->AddReference();
			holdResult.fn_00571a69((void *)pObject);
		}
	}
	guard.Leave();
	if (holdResult.size() > 0) {
		MultiLock(&holdResult, mustLockAll);
		for (void **lockedObject = holdResult.begin(); lockedObject != holdResult.end(); lockedObject++) {
			if (*lockedObject) {
				tTurn *pObject = static_cast<tTurn *>((tDatabaseObject *)*lockedObject);
				if (!pObject->IsDead())
					result->fn_00571a58((int)pObject);
				pObject->RemoveReference();
			}
		}
	}
}

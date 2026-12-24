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





// HYPOTHESIS: a vector's _Tidy for an element of 0x4c bytes with a virtual destructor, as
// 0x0056ad13; the table's name (vector<int>'s destructor) cannot hold such an element.
class fn_0056edfe_elem
{
public:
	virtual ~fn_0056edfe_elem();

	char	pad04[0x48];
};

class fn_0056edfe_owner
{
public:
	void fn_0056edfe();

	int			m_00;
	fn_0056edfe_elem*	m_04;
	fn_0056edfe_elem*	m_08;
	fn_0056edfe_elem*	m_0c;
};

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

// HYPOTHESIS: the LockingQueryDB member template of 0x0056f05f, instantiated for tTurn; this
// stand-in for tDatabase mirrors that unit's. The result's push_back is 0x00571a58.
class fn_0056ef05_owner {
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void MultiLock(fn_00571a7a_vector *objects, bool mustLockAll);
	void fn_0056ef05(const nDatabase::tQuery<tTurn> &query, fn_00571a58_owner *result, bool mustLockAll);
	tOptex fAccess;
	fn_005719df_map fTypeIndex;
};

// FUNCTION: STARFLEETOP 0x0056ef05
void fn_0056ef05_owner::fn_0056ef05(const nDatabase::tQuery<tTurn> &query, fn_00571a58_owner *result, bool mustLockAll)
{
	tOptex::tGuard guard(&fAccess);
	long allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(tTurn));
	// MATCH-ONLY: the assertion names the original's Database.h (the body is that header's
	// member template); the named #line gives __FILE__ that header until it is rebuilt there.
#line 210 "../Common/Database/Database.h"
	validate(allocID != kInvalidAllocatorID);
#line 112 "fn_0056E000.cpp"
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

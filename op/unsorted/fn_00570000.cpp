// Unit:      unsorted/fn_00570000.cpp
// Functions: 0x005700a7 to 0x00570ea2, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <typeinfo>
#include "Common/Thread/Optex.h"
#include "Common/DynamicAllocator.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Database/DatabaseID.h"
#include "Common/Database/DatabaseObject.h"
#include "Common/Database/Database.h"
#include "unsorted/fn_005f3dfb_tree.h"
#include "unsorted/tCampaignInfo.h"
#include "unsorted/tMetaMapHex.h"
#include "Common/Database/Query.h"
#include "unsorted/tNewsStory.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_005719c3_object.h"
extern void* g_007b2b40;	// the vftable of tQuery<tPreparedMissions>
// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// The vector of pointers and the type index are in unsorted/fn_00571a7a_vector.h; empty lines keep the line numbers.
#include "unsorted/fn_00571a7a_vector.h"

#include "Common/Database/Evaluator.h"
#include "unsorted/fn_0054695e_owner.h"

typedef nDatabase::tMemberEval<tNewsStory, tNewsStory::tDetailTime, std::less<tNewsStory::tDetailTime> > fn_005700ed_eval;

// HYPOTHESIS: the evaluator's constructor, as Common/Database/Evaluator.h writes it.
// MATCH-ONLY: written as a specialization so the copy has a source line in this unit, and called
// under inline_depth(0) so that it is emitted out of line.
// FUNCTION: STARFLEETOP 0x005700a7
template<>
inline fn_005700ed_eval::tMemberEval( iAccessor accessor, tNewsStory::tDetailTime value ) :
	fAccessor( accessor ),
	fValue( value )
{
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
#pragma inline_depth( 0 )
void fn_005700a7_use( fn_005700ed_eval::iAccessor accessor, const tNewsStory::tDetailTime& value )
{
	fn_005700ed_eval eval( accessor, value );
}
#pragma inline_depth()

// HYPOTHESIS: the evaluator's call operator; std::less on two detail times reaches 0x0054695e.
// FUNCTION: STARFLEETOP 0x005700ed
template<> bool fn_005700ed_eval::operator()( const tNewsStory* value ) const
{
	// MATCH-ONLY: the comparison is called by the name of the class it is claimed on.
	bool same = ((const fn_0054695e_owner*)&(value->*fAccessor)())->fn_0054695e( (const fn_0054695e_owner*)&fValue );
	return same ? true : false;
}




// HYPOTHESIS: the LockingQueryDB member template of 0x0056fcd7, instantiated for three more
// types; this class stands in for tDatabase (fAccess at +0x4, fTypeIndex at +0x18). The result
// containers are reached through the forwarding push_back members of fn_00571a58_owner.
class fn_0057013d_owner {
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
	virtual void vfunction9(nDatabase::tDatabaseObject *pObject);
	virtual void MultiLock(fn_00571a7a_vector *objects, bool mustLockAll);
	void fn_0057013d(const nDatabase::tQuery<tNewsStory> &query, fn_00571a58_owner *result, bool mustLockAll);
	void fn_00570372(const nDatabase::tQuery<tPreparedMissions> &query, fn_00571a58_owner *result, bool mustLockAll);
	void fn_005704ae(const nDatabase::tQuery<tPreparedMissions> &query, fn_00571a58_owner *result);
	void fn_00570618(const nDatabase::tQuery<tPoliticalTensionMatrix> &query, fn_00571a58_owner *result, bool mustLockAll);
	tOptex fAccess;
	fn_005719df_map fTypeIndex;
};

// MATCH-ONLY (all three): the assertion names the original's Database.h (the body is that
// header's member template); the named #line gives __FILE__ that header, restored after it.
// FUNCTION: STARFLEETOP 0x0057013d
void fn_0057013d_owner::fn_0057013d(const nDatabase::tQuery<tNewsStory> &query, fn_00571a58_owner *result, bool mustLockAll)
{
	tOptex::tGuard guard(&fAccess);
	long allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(tNewsStory));
#line 210 "../Common/Database/Database.h"
	validate(allocID != kInvalidAllocatorID);
#line 106 "fn_00570000.cpp"
	fn_00571a7a_vector &objects = fTypeIndex.fn_005719df(allocID);
	bool lockFailed = false;
	fn_00571a7a_vector holdResult;
	for (void **i = objects.begin(); i != objects.end() && !lockFailed; i++) {
		tNewsStory *pObject = static_cast<tNewsStory *>((nDatabase::tDatabaseObject *)*i);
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
				tNewsStory *pObject = static_cast<tNewsStory *>((nDatabase::tDatabaseObject *)*lockedObject);
				if (!pObject->IsDead())
					result->fn_00571acd((int)pObject);
				pObject->RemoveReference();
			}
		}
	}
}

typedef nDatabase::tMemberEval<tPreparedMissions, nDatabase::tID, std::equal_to<nDatabase::tID> > fn_005702b9_eval;

// HYPOTHESIS: the evaluator's constructor, as Common/Database/Evaluator.h writes it.
// MATCH-ONLY: written as a specialization so the copy has a source line in this unit, and called
// under inline_depth(0) so that it is emitted out of line.
// FUNCTION: STARFLEETOP 0x00570279
template<>
inline fn_005702b9_eval::tMemberEval( iAccessor accessor, nDatabase::tID value ) :
	fAccessor( accessor ),
	fValue( value )
{
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
#pragma inline_depth( 0 )
void fn_00570279_use( fn_005702b9_eval::iAccessor accessor, const nDatabase::tID& value )
{
	fn_005702b9_eval eval( accessor, value );
}
#pragma inline_depth()

// HYPOTHESIS: the evaluator's call operator, comparing the accessor's ID with the value.
// FUNCTION: STARFLEETOP 0x005702b9
template<> bool fn_005702b9_eval::operator()( const tPreparedMissions* value ) const
{
	bool same = fCompare( (value->*fAccessor)(), fValue );
	return same ? true : false;
}

// HYPOTHESIS: the destructor of tQuery<tPreparedMissions>, written as a function under the name
// 0x005719c3 calls it by: it stores the query's vftable and destroys the vector at +4.
// FUNCTION: STARFLEETOP 0x00570309
void fn_005719c3_object::fn_00570309()
{
	*(void**)this = &g_007b2b40;
	((fn_005717f7_vector*)((char*)this + 4))->~fn_005717f7_vector();
}

// HYPOTHESIS: vtable slot 1 of the query, the SDK's AddEval; the vector's push_back is the folded
// copy claimed at 0x00571a69.
// FUNCTION: STARFLEETOP 0x00570317
template<> inline void nDatabase::tQuery<tPreparedMissions>::AddEval( iEvaluator* eval )
{
	((fn_00571a58_owner*)&fEvaluators)->fn_00571a69( (int)&eval );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
typedef nDatabase::tQuery<tPreparedMissions> fn_00570317_query;
#pragma inline_depth( 0 )
void fn_00570317_use( fn_00570317_query* query, fn_00570317_query::iEvaluator* eval )
{
	query->fn_00570317_query::AddEval( eval );
}
#pragma inline_depth()

// HYPOTHESIS: the query's call operator. The body reads tQuery's fields; the instance for
// tNewsStory would be the same code, so which of the two the linker kept is not known.
// FUNCTION: STARFLEETOP 0x00570327
template<> bool nDatabase::tQuery<tPreparedMissions>::operator()( const tPreparedMissions* value ) const
{
	bool result = true;
	bool done = false;
	for (unsigned int i = 0; !done && i < fEvaluators.size(); i++) {
		result = (*fEvaluators[i])(value);
		switch (fOpperation) {
		case kAnd:
			if (!result)
				done = true;
			break;
		case kOr:
			if (result == true)
				done = true;
			break;
		default:
			done = true;
		}
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x00570372
void fn_0057013d_owner::fn_00570372(const nDatabase::tQuery<tPreparedMissions> &query, fn_00571a58_owner *result, bool mustLockAll)
{
	tOptex::tGuard guard(&fAccess);
	long allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(tPreparedMissions));
#line 210 "../Common/Database/Database.h"
	validate(allocID != kInvalidAllocatorID);
#line 218 "fn_00570000.cpp"
	fn_00571a7a_vector &objects = fTypeIndex.fn_005719df(allocID);
	bool lockFailed = false;
	fn_00571a7a_vector holdResult;
	for (void **i = objects.begin(); i != objects.end() && !lockFailed; i++) {
		tPreparedMissions *pObject = static_cast<tPreparedMissions *>((nDatabase::tDatabaseObject *)*i);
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
				tPreparedMissions *pObject = static_cast<tPreparedMissions *>((nDatabase::tDatabaseObject *)*lockedObject);
				if (!pObject->IsDead())
					result->fn_00571a9a((int)pObject);
				pObject->RemoveReference();
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x005704ae
void fn_0057013d_owner::fn_005704ae(const nDatabase::tQuery<tPreparedMissions> &query, fn_00571a58_owner *result)
{
	tOptex::tGuard guard(&fAccess);
	long allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(tPreparedMissions));
#line 183 "../Common/Database/Database.h"
	validate(allocID != kInvalidAllocatorID);
#line 250 "fn_00570000.cpp"
	const fn_00571a7a_vector &objects = fTypeIndex.fn_005719df(allocID);
	// MATCH-ONLY: fields read directly, as at 0x0056f19b, give the original's registers.
	for (void *const *i = objects.m_first; i != objects.m_last; i++) {
		tPreparedMissions *pObject = (tPreparedMissions *)*i;
		if (query(pObject)) {
			result->fn_00571a9a((int)pObject);
			((tPreparedMissions *)result->fn_00571a58_ptr - 1)->MakeReadOnly();
		}
	}
	guard.Leave();
}

#include "unsorted/tServCharacter.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseSingle.h"

// MATCH-ONLY: the index's find is the game's copy (0x0055b3e1), claimed on the tree of
// unsorted/fn_005f3dfb_tree.h; declared only, so that it stays a call.
template<> std::map< nDatabase::tID, nDatabase::tDatabaseObject* >::iterator std::map< nDatabase::tID, nDatabase::tDatabaseObject* >::find( const nDatabase::tID& _Kv );

// HYPOTHESIS: finds the stored character with the first one's ID, hands it to the database's
// slot 9 and copies it out. Slot 9 with its argument is reached through the stand-in above.
// MATCH-ONLY: validate( object != fMasterIndex.end() ) written out with the two node pointers;
// through end() VC6 loads the end first, where the original loads object.
// FUNCTION: STARFLEETOP 0x00570578
void fn_0056c414_Database::fn_00570578( tServCharacter* character, tServCharacter* characterStore )
{
	tOptex::tGuard guard(&fAccess);
	tServCharacter* pActualDBObject = NULL;
	std::map< nDatabase::tID, nDatabase::tDatabaseObject* >::iterator object = fMasterIndex.find(character->GetID());
#line 268 "../Common/Database/Database.h"
	if ((void*)object._Mynode() == ((fn_005f3dfb_tree*)&fMasterIndex)->m_head) { nException::tValidationFailed failed("object != fMasterIndex.end()", __FILE__, __LINE__); failed.ReportException(); }
#line 282 "fn_00570000.cpp"
	pActualDBObject = reinterpret_cast<tServCharacter*>(object->second);
	guard.Leave();
	((fn_0057013d_owner *)this)->vfunction9((nDatabase::tDatabaseObject *)pActualDBObject);
	*characterStore = *pActualDBObject;
}

// FUNCTION: STARFLEETOP 0x00570618
void fn_0057013d_owner::fn_00570618(const nDatabase::tQuery<tPoliticalTensionMatrix> &query, fn_00571a58_owner *result, bool mustLockAll)
{
	tOptex::tGuard guard(&fAccess);
	long allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(tPoliticalTensionMatrix));
#line 210 "../Common/Database/Database.h"
	validate(allocID != kInvalidAllocatorID);
#line 296 "fn_00570000.cpp"
	fn_00571a7a_vector &objects = fTypeIndex.fn_005719df(allocID);
	bool lockFailed = false;
	fn_00571a7a_vector holdResult;
	for (void **i = objects.begin(); i != objects.end() && !lockFailed; i++) {
		tPoliticalTensionMatrix *pObject = static_cast<tPoliticalTensionMatrix *>((nDatabase::tDatabaseObject *)*i);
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
				tPoliticalTensionMatrix *pObject = static_cast<tPoliticalTensionMatrix *>((nDatabase::tDatabaseObject *)*lockedObject);
				if (!pObject->IsDead())
					result->fn_00571abc((int)pObject);
				pObject->RemoveReference();
			}
		}
	}
}

// HYPOTHESIS: the database object these instantiations of the SDK's member template
// tDatabase::AssignObjectToDB handle (virtual slots 0x2c SetLockID, 0x30 GetID, 0x3c AttachToDB),
// as in unsorted/fn_00571000.cpp; each casts to its own type only to assign.
// The object and its storage are in unsorted/fn_00571018_object.h; empty lines keep the line numbers.
#include "unsorted/fn_00571018_object.h"

























// HYPOTHESIS: the types of the assignments at 0x00541f81, 0x005560f7, 0x0054e4dc and 0x0054cec5.
class fn_00541f81_owner { public: void fn_00541f81(const fn_00541f81_owner& other); };
class fn_005560f7_owner { public: void fn_005560f7(const fn_005560f7_owner& other); };
class fn_0054e4dc_owner { public: void fn_0054e4dc(const fn_0054e4dc_owner& other); };
#include "unsorted/fn_0054cec5_owner.h"

#include "unsorted/fn_00570754_owner.h"
// The class is in unsorted/fn_00570754_owner.h; empty lines keep the line numbers.












// HYPOTHESIS: an instantiation of the same member template as 0x00571018.
// FUNCTION: STARFLEETOP 0x00570754
void fn_00570754_owner::fn_00570754(fn_00571018_object* pObject)
{
	tOptex::tGuard guard(&fAccess);
	{
	// MATCH-ONLY: the assertions name the original's Database.h (this is that header's member
	// template); the named #line gives __FILE__ that header, restored after it.
#line 152 "../Common/Database/Database.h"
	validate(pObject);
	iAllocatorID allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(*pObject));
#line 154
	validate(allocID != kInvalidAllocatorID);
	fn_00571018_object* pActualObject = static_cast<fn_00571018_object*>(tDynamicAllocator::Instance()->mAllocateClass(allocID));
#line 157
	validate(pActualObject);
	*(tCampaignInfo*)pActualObject = *(const tCampaignInfo*)pObject;
#line 160
	validate(pActualObject->GetID().IsValid() == false);
#line 390 "fn_00570000.cpp"
	const nDatabase::tID& newID = fn_00571018_storage_ptr()->AddToStorage(pActualObject);
	pActualObject->AttachToDB(newID);
	pActualObject->SetLockID(0);

	AddObjectToDBIndex((nDatabase::tDatabaseObject*)pActualObject, allocID);

	*(tCampaignInfo*)pObject = *(const tCampaignInfo*)pActualObject;
	}
	guard.Leave();
}

#line 402 "fn_00570000.cpp"
// HYPOTHESIS: an instantiation of the same member template as 0x00571018.
// FUNCTION: STARFLEETOP 0x005708ca
void fn_00570754_owner::fn_005708ca(fn_00571018_object* pObject)
{
	tOptex::tGuard guard(&fAccess);
	{
	// MATCH-ONLY: the assertions name the original's Database.h (this is that header's member
	// template); the named #line gives __FILE__ that header, restored after it.
#line 152 "../Common/Database/Database.h"
	validate(pObject);
	iAllocatorID allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(*pObject));
#line 154
	validate(allocID != kInvalidAllocatorID);
	fn_00571018_object* pActualObject = static_cast<fn_00571018_object*>(tDynamicAllocator::Instance()->mAllocateClass(allocID));
#line 157
	validate(pActualObject);
	((fn_00541f81_owner*)pActualObject)->fn_00541f81(*(const fn_00541f81_owner*)pObject);
#line 160
	validate(pActualObject->GetID().IsValid() == false);
#line 422 "fn_00570000.cpp"
	const nDatabase::tID& newID = fn_00571018_storage_ptr()->AddToStorage(pActualObject);
	pActualObject->AttachToDB(newID);
	pActualObject->SetLockID(0);

	AddObjectToDBIndex((nDatabase::tDatabaseObject*)pActualObject, allocID);

	((fn_00541f81_owner*)pObject)->fn_00541f81(*(const fn_00541f81_owner*)pActualObject);
	}
	guard.Leave();
}

// HYPOTHESIS: an instantiation of the same member template as 0x00571018.
// FUNCTION: STARFLEETOP 0x00570a40
void fn_00570754_owner::fn_00570a40(fn_00571018_object* pObject)
{
	tOptex::tGuard guard(&fAccess);
	{
	// MATCH-ONLY: the assertions name the original's Database.h (this is that header's member
	// template); the named #line gives __FILE__ that header, restored after it.
#line 152 "../Common/Database/Database.h"
	validate(pObject);
	iAllocatorID allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(*pObject));
#line 154
	validate(allocID != kInvalidAllocatorID);
	fn_00571018_object* pActualObject = static_cast<fn_00571018_object*>(tDynamicAllocator::Instance()->mAllocateClass(allocID));
#line 157
	validate(pActualObject);
	((fn_005560f7_owner*)pActualObject)->fn_005560f7(*(const fn_005560f7_owner*)pObject);
#line 160
	validate(pActualObject->GetID().IsValid() == false);
#line 453 "fn_00570000.cpp"
	const nDatabase::tID& newID = fn_00571018_storage_ptr()->AddToStorage(pActualObject);
	pActualObject->AttachToDB(newID);
	pActualObject->SetLockID(0);

	AddObjectToDBIndex((nDatabase::tDatabaseObject*)pActualObject, allocID);

	((fn_005560f7_owner*)pObject)->fn_005560f7(*(const fn_005560f7_owner*)pActualObject);
	}
	guard.Leave();
}

// HYPOTHESIS: an instantiation of the same member template as 0x00571018.
// FUNCTION: STARFLEETOP 0x00570bb6
void fn_00570754_owner::fn_00570bb6(fn_00571018_object* pObject)
{
	tOptex::tGuard guard(&fAccess);
	{
	// MATCH-ONLY: the assertions name the original's Database.h (this is that header's member
	// template); the named #line gives __FILE__ that header, restored after it.
#line 152 "../Common/Database/Database.h"
	validate(pObject);
	iAllocatorID allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(*pObject));
#line 154
	validate(allocID != kInvalidAllocatorID);
	fn_00571018_object* pActualObject = static_cast<fn_00571018_object*>(tDynamicAllocator::Instance()->mAllocateClass(allocID));
#line 157
	validate(pActualObject);
	((fn_0054e4dc_owner*)pActualObject)->fn_0054e4dc(*(const fn_0054e4dc_owner*)pObject);
#line 160
	validate(pActualObject->GetID().IsValid() == false);
#line 484 "fn_00570000.cpp"
	const nDatabase::tID& newID = fn_00571018_storage_ptr()->AddToStorage(pActualObject);
	pActualObject->AttachToDB(newID);
	pActualObject->SetLockID(0);

	AddObjectToDBIndex((nDatabase::tDatabaseObject*)pActualObject, allocID);

	((fn_0054e4dc_owner*)pObject)->fn_0054e4dc(*(const fn_0054e4dc_owner*)pActualObject);
	}
	guard.Leave();
}

// HYPOTHESIS: an instantiation of the same member template as 0x00571018.
// FUNCTION: STARFLEETOP 0x00570d2c
void fn_00570754_owner::fn_00570d2c(fn_00571018_object* pObject)
{
	tOptex::tGuard guard(&fAccess);
	{
	// MATCH-ONLY: the assertions name the original's Database.h (this is that header's member
	// template); the named #line gives __FILE__ that header, restored after it.
#line 152 "../Common/Database/Database.h"
	validate(pObject);
	iAllocatorID allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(*pObject));
#line 154
	validate(allocID != kInvalidAllocatorID);
	fn_00571018_object* pActualObject = static_cast<fn_00571018_object*>(tDynamicAllocator::Instance()->mAllocateClass(allocID));
#line 157
	validate(pActualObject);
	*(tMetaMapHex*)pActualObject = *(const tMetaMapHex*)pObject;
#line 160
	validate(pActualObject->GetID().IsValid() == false);
#line 515 "fn_00570000.cpp"
	const nDatabase::tID& newID = fn_00571018_storage_ptr()->AddToStorage(pActualObject);
	pActualObject->AttachToDB(newID);
	pActualObject->SetLockID(0);

	AddObjectToDBIndex((nDatabase::tDatabaseObject*)pActualObject, allocID);

	*(tMetaMapHex*)pObject = *(const tMetaMapHex*)pActualObject;
	}
	guard.Leave();
}

// HYPOTHESIS: an instantiation of the same member template as 0x00571018.
// FUNCTION: STARFLEETOP 0x00570ea2
void fn_00570754_owner::fn_00570ea2(fn_00571018_object* pObject)
{
	tOptex::tGuard guard(&fAccess);
	{
	// MATCH-ONLY: the assertions name the original's Database.h (this is that header's member
	// template); the named #line gives __FILE__ that header, restored after it.
#line 152 "../Common/Database/Database.h"
	validate(pObject);
	iAllocatorID allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(*pObject));
#line 154
	validate(allocID != kInvalidAllocatorID);
	fn_00571018_object* pActualObject = static_cast<fn_00571018_object*>(tDynamicAllocator::Instance()->mAllocateClass(allocID));
#line 157
	validate(pActualObject);
	((fn_0054cec5_owner*)pActualObject)->fn_0054cec5(*(const fn_0054cec5_owner*)pObject);
#line 160
	validate(pActualObject->GetID().IsValid() == false);
#line 546 "fn_00570000.cpp"
	const nDatabase::tID& newID = fn_00571018_storage_ptr()->AddToStorage(pActualObject);
	pActualObject->AttachToDB(newID);
	pActualObject->SetLockID(0);

	AddObjectToDBIndex((nDatabase::tDatabaseObject*)pActualObject, allocID);

	((fn_0054cec5_owner*)pObject)->fn_0054cec5(*(const fn_0054cec5_owner*)pActualObject);
	}
	guard.Leave();
}

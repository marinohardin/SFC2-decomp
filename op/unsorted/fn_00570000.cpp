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
#include "unsorted/tCampaignInfo.h"
#include "unsorted/tMetaMapHex.h"
#include "Common/Database/Query.h"
#include "unsorted/tNewsStory.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/fn_00571a58_owner.h"
// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// HYPOTHESIS: the vector of pointers and the type index, as unsorted/fn_0056F000.cpp declares
// them for the same member template.
struct fn_00571a7a_allocator {};
struct fn_00571a7a_vector {
	fn_00571a7a_vector(const fn_00571a7a_allocator &al = fn_00571a7a_allocator()) : m_allocator(al), m_first(0), m_last(0), m_end(0) {}
	~fn_00571a7a_vector();
	void fn_00571a69(void *const &value);
	void **begin() { return m_first; }
	void **end() { return m_last; }
	unsigned int size() const { return m_first == 0 ? 0 : m_last - m_first; }
	fn_00571a7a_allocator m_allocator;
	void **m_first;
	void **m_last;
	void **m_end;
};

struct fn_005719df_map {
	fn_00571a7a_vector &fn_005719df(const long &key);
};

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
	virtual void vfunction9();
	virtual void MultiLock(fn_00571a7a_vector *objects, bool mustLockAll);
	void fn_0057013d(const nDatabase::tQuery<tNewsStory> &query, fn_00571a58_owner *result, bool mustLockAll);
	void fn_00570372(const nDatabase::tQuery<tPreparedMissions> &query, fn_00571a58_owner *result, bool mustLockAll);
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
#line 82 "fn_00570000.cpp"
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

// FUNCTION: STARFLEETOP 0x00570372
void fn_0057013d_owner::fn_00570372(const nDatabase::tQuery<tPreparedMissions> &query, fn_00571a58_owner *result, bool mustLockAll)
{
	tOptex::tGuard guard(&fAccess);
	long allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(tPreparedMissions));
#line 210 "../Common/Database/Database.h"
	validate(allocID != kInvalidAllocatorID);
#line 114 "fn_00570000.cpp"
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

// FUNCTION: STARFLEETOP 0x00570618
void fn_0057013d_owner::fn_00570618(const nDatabase::tQuery<tPoliticalTensionMatrix> &query, fn_00571a58_owner *result, bool mustLockAll)
{
	tOptex::tGuard guard(&fAccess);
	long allocID = tDynamicAllocator::Instance()->mGetAllocatorID(typeid(tPoliticalTensionMatrix));
#line 210 "../Common/Database/Database.h"
	validate(allocID != kInvalidAllocatorID);
#line 146 "fn_00570000.cpp"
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
class fn_00571018_object : public tAllocatedClass {
public:
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void SetLockID(long lockID);
	virtual const nDatabase::tID& GetID();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void AttachToDB(const nDatabase::tID& id);
};

// HYPOTHESIS: the database's storage; slot 4 is AddToStorage.
class fn_00571018_storage {
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual nDatabase::tID AddToStorage(fn_00571018_object* pObject);
};

// HYPOTHESIS: the types of the assignments at 0x00541f81, 0x005560f7, 0x0054e4dc and 0x0054cec5.
class fn_00541f81_owner { public: void fn_00541f81(const fn_00541f81_owner& other); };
class fn_005560f7_owner { public: void fn_005560f7(const fn_005560f7_owner& other); };
class fn_0054e4dc_owner { public: void fn_0054e4dc(const fn_0054e4dc_owner& other); };
class fn_0054cec5_owner { public: fn_0054cec5_owner& fn_0054cec5(const fn_0054cec5_owner& other); };

// HYPOTHESIS: stands in for the member templates of tDatabase that these functions instantiate, as
// in unsorted/fn_00571000.cpp.
class fn_00570754_owner : public nDatabase::tDatabase {
public:
	void fn_00570754(fn_00571018_object* pObject);
	void fn_005708ca(fn_00571018_object* pObject);
	void fn_00570a40(fn_00571018_object* pObject);
	void fn_00570bb6(fn_00571018_object* pObject);
	void fn_00570d2c(fn_00571018_object* pObject);
	void fn_00570ea2(fn_00571018_object* pObject);
	// HYPOTHESIS: the storage's slot 4 is AddToStorage.
	fn_00571018_storage* fn_00571018_storage_ptr() { return (fn_00571018_storage*)fDatabaseStorage; }
};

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
#line 161 "fn_00570000.cpp"
	const nDatabase::tID& newID = fn_00571018_storage_ptr()->AddToStorage(pActualObject);
	pActualObject->AttachToDB(newID);
	pActualObject->SetLockID(0);

	AddObjectToDBIndex((nDatabase::tDatabaseObject*)pActualObject, allocID);

	*(tCampaignInfo*)pObject = *(const tCampaignInfo*)pActualObject;
	}
	guard.Leave();
}

#line 252 "fn_00570000.cpp"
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
#line 272 "fn_00570000.cpp"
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
#line 303 "fn_00570000.cpp"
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
#line 334 "fn_00570000.cpp"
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
#line 365 "fn_00570000.cpp"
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
#line 396 "fn_00570000.cpp"
	const nDatabase::tID& newID = fn_00571018_storage_ptr()->AddToStorage(pActualObject);
	pActualObject->AttachToDB(newID);
	pActualObject->SetLockID(0);

	AddObjectToDBIndex((nDatabase::tDatabaseObject*)pActualObject, allocID);

	((fn_0054cec5_owner*)pObject)->fn_0054cec5(*(const fn_0054cec5_owner*)pActualObject);
	}
	guard.Leave();
}

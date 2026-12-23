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
// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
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

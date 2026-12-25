//	fn_00570754_owner.h: the stand-in for tDatabase's member templates of unsorted/fn_00570000.cpp.
// Evidence:  the instantiations at 0x00570754 to 0x00570ea2

#ifndef fn_00570754_owner_h
#define fn_00570754_owner_h 1

#include "Common/Database/Database.h"
#include "unsorted/fn_00571018_object.h"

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

#endif	// fn_00570754_owner_h

//	fn_00571018_object.h: the database object and storage of the SDK's tDatabase::AssignObjectToDB copies.
// Evidence:  the instantiations at 0x00571018 and 0x00570754 (original class unknown)

#ifndef fn_00571018_object_h
#define fn_00571018_object_h 1

#include "Common/DynamicAllocator.h"
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the database object type this instantiation of the SDK's member template
// tDatabase::AssignObjectToDB handles (virtual slots 0x2c SetLockID, 0x30 GetID, 0x3c
// AttachToDB); its name and members are not recovered.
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
	fn_00571018_object& operator=(const fn_00571018_object& other);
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

#endif // fn_00571018_object_h

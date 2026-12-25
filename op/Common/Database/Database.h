//	Database.h: nDatabase::tDatabase, the in-memory database of tDatabaseObjects.
//
//	Declarations follow the SDK's header; only what the rebuilt functions need is declared yet.

#if !defined( Database_h )
#define Database_h

#pragma once

#include <string>

#include "Common/BaseTypes.h"
#include "Common/DynamicAllocator.h"
#include "Common/Thread/Optex.h"
#include "Common/Timer/Timer.h"
#include "Common/MemberCallback.h"
#include "unsorted/fn_005f3dfb_tree.h"

namespace nDatabase
{

class tDatabaseObject;
class tDatabaseObjectUpdate;

// HYPOTHESIS: minimal declarations; the constructors are those called at 0x007036b2 and
// 0x0070b30e.
// HYPOTHESIS: the destructor deletes the storage through its vtable slot 0 (0x00703cb0), so the
// class has a virtual destructor.
class tDatabaseStorage
{
public:
	virtual ~tDatabaseStorage();
};

class tStreamDatabaseStorage : public tDatabaseStorage
{
public:
	tStreamDatabaseStorage( const std::string& name );
	// HYPOTHESIS: only the name, from the symbol of the pair its index tree destroys
	// (0x0070ca70); the members are not known, padded to the 4 bytes the tree's node gives it
	// after the tID (its colour byte is at +0x20, read at 0x00706bab).
	class tBlock
	{
		char				fPad_members[4];
	};

private:
	// HYPOTHESIS: members unknown; padded to the 0x40 bytes the original allocates for this
	// class (New and Load).
	char					fPad_members[0x40 - sizeof( tDatabaseStorage )];
};

// HYPOTHESIS: the class has a vtable of its own, with the destructor at slot 0 (symbol at
// 0x00703cb0); the other slots follow the stand-ins that call them: RemoveObjectFromDB is
// slot 2, UnLock( tDatabaseObject* ) slot 6 and UpdateObject slot 7. Slots 1, 3 to 5, 8 and 9
// are not named yet; slot 8 returns a long (read at 0x005715f0). The members are those the
// constructor (0x00703940) and the rebuilt member templates read: the optex at +0x4 and the
// storage at +0x40; the rest is padding up to the size New allocates (0x68).
class tDatabase
{
public:
	// The entry of fLocks; the names and signatures are the SDK's, the offsets are the
	// constructor's stores. HYPOTHESIS: the members' names; what the byte at +0 says.
	class tLockInfo
	{
	public:
		tLockInfo( int32u lockID, long param_2, tDatabaseObject* pObject );	// 0x007038e0
		bool operator<( const tLockInfo& other ) const;	// 0x00703900
		bool operator<( int32u lockID ) const;	// 0x00703920
		bool operator==( int32u lockID ) const;	// 0x00703930

	protected:
		bool				field_00;	// the constructor sets it
		int32u				field_04;	// what the operators compare
		long				field_08;
		tDatabaseObject*	field_0c;
	};

	tDatabase( tDatabaseStorage* storage );
	virtual ~tDatabase();

	virtual void vfunction1();
	virtual void RemoveObjectFromDB( tDatabaseObject* pObject );
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void UnLock( tDatabaseObject* pObject );
	virtual void UpdateObject( const tDatabaseObjectUpdate& update, bool unlock = true );
	virtual long vfunction8( long param_1 );
	virtual void vfunction9();

protected:
	void AddObjectToDBIndex( tDatabaseObject* pActualObject, iAllocatorID allocID );

	tOptex					fAccess;
	char					fPad_after_access[0x2c - 4 - sizeof( tOptex )];
	// The name is the exe's assertion text at 0x00570578. HYPOTHESIS: the type, a map from tID to
	// tDatabaseObject*, under the tree its find (0x0055b3e1) is claimed on.
	fn_005f3dfb_tree		fMasterIndex;
	tDatabaseStorage*		fDatabaseStorage;
	int32u					fNextLockID;
	// HYPOTHESIS: fLocks (the SDK's deque of tLockInfo) sits here; the destructor (0x00703cb0)
	// releases a container at +0x48 with its count at +0x58, not modelled yet.
	char					fPad_locks[0x5c - 0x48];
	tTimer*					fAlarm;
	tMemberCallback< tDatabase, int32u >*	fAlarmCB;
	bool					fSingleThreaded;
};

typedef char tDatabase_size_is_0x68[sizeof( tDatabase ) == 0x68 ? 1 : -1];

}

#endif

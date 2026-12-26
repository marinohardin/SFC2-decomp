//	Database.h: nDatabase::tDatabase, the in-memory database of tDatabaseObjects.
//
//	Declarations follow the SDK's header; only what the rebuilt functions need is declared yet.

#if !defined( Database_h )
#define Database_h

#pragma once

#include <map>
#include <string>
#include <vector>

#include "Common/BaseTypes.h"
#include "Common/Database/DatabaseID.h"
#include "Common/DynamicAllocator.h"
#include "Common/Thread/Optex.h"
#include "Common/Timer/Timer.h"
#include "Common/MemberCallback.h"
#include "unsorted/std_deque.h"	// the game's own std::deque

namespace nDatabase
{

class tDatabase;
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

	// Slot 1, called by tDatabase::Flush (0x00704290).
	// HYPOTHESIS: the name is that of tStreamDatabaseStorage's member in this slot.
	virtual void Flush();
	// Slot 2, called by tDatabase's constructor (0x00703940) with the database.
	// HYPOTHESIS: the name is that of tStreamDatabaseStorage's member with this parameter.
	virtual void RecoverData( tDatabase* pDatabase );
	// Slot 3, called by tDatabase::Store (0x00704420) with the object's ID.
	// HYPOTHESIS: the name is that of tStreamDatabaseStorage's member in this slot.
	virtual void Store( const tID& id );
	// Slots 4 and 5; tDatabase::RemoveObjectFromDB (0x00704720) calls the second.
	// HYPOTHESIS: the names and signatures are those of tStreamDatabaseStorage's members there.
	virtual tID AddToStorage( tDatabaseObject* pObject );
	virtual void Free( tID id );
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
// slot 2, UnLock( tDatabaseObject* ) slot 6 and UpdateObject slot 7. UnLock( const tID& ),
// GetObjectA, Lock, RecordLock and CompactLocks are slots 5, 8, 9, 11 and 12 of the vtable at
// 0x007bb4a4, Flush is slot 1 and the two Stores slots 3 and 4. Slot 10 is not named here yet.
// The members are those the constructor (0x00703940) initializes, up to the size New allocates (0x68).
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

		// HYPOTHESIS: public, since tDatabase::OnTick (0x00703ea0) uses them directly.
		bool				field_00;	// the constructor sets it, OnTick clears it on a timeout
		int32u				field_04;	// what the operators compare
		long				field_08;	// OnTick compares it with the current time
		tDatabaseObject*	field_0c;
	};

	tDatabase( tDatabaseStorage* storage );
	virtual ~tDatabase();

	virtual void Flush();	// 0x00704290
	virtual void RemoveObjectFromDB( tDatabaseObject* pObject );
	// The compiler lays overloads out in reverse: the first is slot 4, the second slot 3.
	virtual void Store( const tDatabaseObject* pObject );	// 0x00704420
	virtual void Store( const tDatabaseObject& object );	// 0x007045a0
	virtual void UnLock( tDatabaseObject* pObject );	// 0x00705320
	virtual void UnLock( const tID& id );	// 0x007054a0
	virtual void UpdateObject( const tDatabaseObjectUpdate& update, bool unlock = true );
	void RecoverObjectFromStorage( tDatabaseObject* pActualObject );	// 0x00705780
protected:
	virtual const tDatabaseObject* GetObjectA( const tID& id ) const;	// 0x00704120
	virtual void Lock( tDatabaseObject* pObject );	// 0x00704a10
	virtual void vfunction10();
	virtual void RecordLock( int32u lockID, tDatabaseObject* pObject );	// 0x00704fa0
	virtual void CompactLocks();	// 0x00705690

	void OnTick( int32u context );	// 0x00703ea0
	void AddObjectToDBIndex( tDatabaseObject* pActualObject, iAllocatorID allocID );	// 0x00705900

	mutable tOptex			fAccess;	// GetObjectA, a const member, locks it
	// The two maps' types are those the SDK library match gives their destructors (0x00703b10
	// and 0x00703be0), in the order ~tDatabase shows; their names are not recovered.
	std::map< iAllocatorID, std::vector< tDatabaseObject* > >	field_18;
	std::map< tID, tDatabaseObject* >	field_2c;
	tDatabaseStorage*		fDatabaseStorage;
	int32u					fNextLockID;
	std::deque< tLockInfo >	fLocks;
	tTimer*					fAlarm;
	tMemberCallback< tDatabase, int32u >*	fAlarmCB;
	bool					fSingleThreaded;
};

typedef char tDatabase_size_is_0x68[sizeof( tDatabase ) == 0x68 ? 1 : -1];

}

#endif

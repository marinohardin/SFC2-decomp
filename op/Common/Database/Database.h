//	Database.h: nDatabase::tDatabase, the in-memory database of tDatabaseObjects.
//
//	Declarations follow the SDK's header; only what the rebuilt functions need is declared yet.

#if !defined( Database_h )
#define Database_h

#pragma once

#include <iosfwd>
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
	virtual ~tStreamDatabaseStorage();	// 0x0070b3f0

	virtual void RecoverData( tDatabase* pDatabase );	// 0x0070bc80
	virtual void Store( const tID& id );	// 0x0070bcf0
	virtual void Flush();	// 0x0070c0e0
	virtual tID AddToStorage( tDatabaseObject* pObject );	// 0x0070bf70
	virtual void Free( tID id );	// 0x0070c490
	virtual void CompactDatabaseFile();	// 0x0070b560

	// The entry of the storage's index and of its free list, 0x28 bytes.
	// HYPOTHESIS: the members' names and what field_24 is; the offsets and sizes are those
	// CompactDatabaseFile and ReleaseObjectsFromMemory use, field_08 what SetStreamPos takes.
	class tBlock
	{
	public:
		// The initial values are those ReadObjectsFromFile (0x0070b940) stores; it leaves field_24.
		tBlock() : field_00( false ), field_04( 0 ), field_08( 0 ), field_20( 0 ) {}

		std::streampos SetStreamPos( std::streampos pos );	// 0x0070b600

		// HYPOTHESIS: inline accessors, whose names are not known. With plain member accesses VC6
		// expands calls in CompactDatabaseFile and ReleaseObjectsFromMemory that the original makes.
		void fn_0070b560_set00( bool value )	{ field_00 = value; }
		void fn_0070b560_set04( int32u value )	{ field_04 = value; }
		tDatabaseObject* fn_0070b630_get20() const	{ return field_20; }
		bool fn_0070bd10_get00() const	{ return field_00; }
		int32u fn_0070c400_get04() const	{ return field_04; }
		std::streampos fn_0070c400_get08() const	{ return field_08; }
		void fn_0070c400_set08( std::streampos value )	{ field_08 = value; }
		void fn_0070bf70_set20( tDatabaseObject* value )	{ field_20 = value; }

		bool				field_00;
		int32u				field_04;
		std::streampos		field_08;
		tDatabaseObject*	field_20;
		int32u				field_24;
	};

protected:
	void ReleaseObjectsFromMemory();	// 0x0070b630
	void CreateFileA();	// 0x0070b740
	void ReadObjectsFromFile();	// 0x0070b940
	void SaveObjectsToFile();	// 0x0070bd10
	void SaveBlock( std::ofstream& file, tBlock& block );	// 0x0070c100
	bool FindBlockInFreeList( tBlock& block, int32u size );	// 0x0070c400

private:
	// HYPOTHESIS: a node of the tree whose head is at +0x20, as 0x0070bc80 walks it (the _Isnil
	// form of VC6's _Tree). Only the object pointer in its value is known.
	struct tObjectNode
	{
		tObjectNode*		_Left;
		tObjectNode*		_Parent;
		tObjectNode*		_Right;
		char				field_0c[0x34];
		tDatabaseObject*	field_40;
		char				field_44[4];
		char				_Color;
		char				_Isnil;
	};

	// The increment of that tree's iterator.
	static void Inc( tObjectNode*& _Ptr )
	{
		if ( !_Ptr->_Right->_Isnil )
		{
			tObjectNode* _P = _Ptr->_Right;
			while ( !_P->_Left->_Isnil )
				_P = _P->_Left;
			_Ptr = _P;
		}
		else
		{
			tObjectNode* _P;
			while ( _Ptr == (_P = _Ptr->_Parent)->_Right )
				_Ptr = _P;
			if ( _Ptr->_Right != _P )
				_Ptr = _P;
		}
	}

	// MATCH-ONLY: RecoverData walks the index from its head node, the tree's first pointer (+0x20).
	tObjectNode* fn_0070bc80_head()	{ return *(tObjectNode**)( (char*)&field_1c + 4 ); }
	__declspec( property( get = fn_0070bc80_head ) ) tObjectNode* field_20;

	// HYPOTHESIS: the members' names; field_18 is not known. The types are those the destructor
	// (0x0070b3f0) destroys, up to the 0x40 bytes the original allocates (New and Load).
	bool					field_04;	// the destructor compacts the file when it is set
	std::string				field_08;
	int32u					field_18;
#if !defined( fn_007073a0_OPAQUE_INDEX )
	std::map< tID, tBlock >	field_1c;
#ifndef DATABASE_RAW_BLOCK_LIST
	std::vector< tBlock >	field_30;
#else	// MATCH-ONLY: for units that declare that vector's class themselves (unsorted/fn_0067aef0_vector.h)
	char	field_30[ 0x10 ];
#endif
#else
	// MATCH-ONLY: unsorted/fn_00707000.cpp specializes the map's pair (0x007073a0) after this class,
	// which VC6 refuses once a map member has instantiated it.
	char					field_1c[0x14];
	char					field_30[0x10];
#endif
};

std::istream& operator>>( std::istream& input, tStreamDatabaseStorage::tBlock& block );	// 0x0070ac90

typedef char tStreamDatabaseStorage_size_is_0x40[sizeof( tStreamDatabaseStorage ) == 0x40 ? 1 : -1];

// HYPOTHESIS: the class has a vtable of its own, with the destructor at slot 0 (symbol at
// 0x00703cb0); the other slots follow the stand-ins that call them: RemoveObjectFromDB is
// slot 2, UnLock( tDatabaseObject* ) slot 6 and UpdateObject slot 7. UnLock( const tID& ),
// GetObjectA, Lock, RecordLock and CompactLocks are slots 5, 8, 9, 11 and 12 of the vtable at
// 0x007bb4a4, Flush is slot 1 and the two Stores slots 3 and 4. Slot 10 has no known name.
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
	virtual void fn_00704b70( std::vector< tDatabaseObject* >& objects, bool wait );	// 0x00704b70
	virtual void RecordLock( int32u lockID, tDatabaseObject* pObject );	// 0x00704fa0
	virtual void CompactLocks();	// 0x00705690

	void OnTick( int32u context );	// 0x00703ea0
	void AddObjectToDBIndex( tDatabaseObject* pActualObject, iAllocatorID allocID );	// 0x00705900

	mutable tOptex			fAccess;	// GetObjectA, a const member, locks it
	// The two maps' types are those the SDK library match gives their destructors (0x00703b10
	// and 0x00703be0), in the order ~tDatabase shows. The first one's name is not recovered; the
	// second's is the exe's assertion text at 0x00570578.
	std::map< iAllocatorID, std::vector< tDatabaseObject* > >	field_18;
	std::map< tID, tDatabaseObject* >	fMasterIndex;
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

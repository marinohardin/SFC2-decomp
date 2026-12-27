//	tShip.h
//
//	The database record of a ship. Only what the rebuilt functions need is declared yet.
//
#pragma once

#if !defined( tShip_h )
#define tShip_h

#include <iosfwd>
#include <string>

#include "Common/Database/DatabaseObject.h"
#include "Common/Database/DatabaseID.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/tStoresState.h"

// The class named in RTTI, whose base list gives nDataStore::tStreamable (0xc bytes, as in
// tOfficerList); 0x70 bytes: tShipSystemMask's constructor (0x004454c1) news 0x70 for it and
// calls 0x00450dc1. Copied out of line (0x00450e04).
class tDamageState : public nDataStore::tStreamable
{
public:
	// body at 0x00450dc1
	tDamageState();
	tDamageState( const tDamageState& source );
	// No destructor is declared: 0x00485137 and 0x00590044 destroy one with ~tStreamable alone.

	// vftable 0x0079e0e0 slots 1 and 2 (0x00450efe, 0x00450f94).
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );
	// HYPOTHESIS: slot 3 (0x00450fef); its name is not known.
	virtual	bool vfunction4();

	// HYPOTHESIS: says whether the four arrays equal another state's (0x00450e9c compares them
	// byte by byte); 0x00450eed returns the opposite.
	bool fn_00450e9c( const tDamageState& other ) const;
	bool fn_00450eed( const tDamageState& other ) const;
	// HYPOTHESIS: takes over another state's values; tShipSystemMask's copy constructor
	// (0x004456a1) calls it as it calls tOfficerList's assignment. It returns this object
	// (0x00450e41 keeps it in eax).
	tDamageState& fn_00450e41( const tDamageState& source );

	// HYPOTHESIS: four arrays of 25 bytes; 0x00450e9c walks field_0xc and field_0x25 in one
	// loop and field_0x3e and field_0x57 in a second.
	int8u	field_0xc[25];
	int8u	field_0x25[25];
	int8u	field_0x3e[25];
	int8u	field_0x57[25];
};

typedef char tDamageState_size_is_0x70[ sizeof( tDamageState ) == 0x70 ? 1 : -1 ];

// The class named in RTTI, the element of tOfficerList's array; 0x28 bytes, copied out of line
// (0x004281ac). Its vftable (0x007982f4) holds the two streaming slots (0x0045266c, 0x0045269a);
// the destructor (0x00428227) destroys a string and then calls tStreamable's.
class tOfficer : public nDataStore::tStreamable
{
public:
	// body at 0x004525e8
	tOfficer();
	virtual	~tOfficer();

	// 0x00452637: copies the string and the three dwords, not tStreamable's members.
	tOfficer& operator=( const tOfficer& source );

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	// StreamOut writes the string with 0x0042a116 and the three dwords with 0x00535919;
	// StreamIn reads them back in the same order (0x0042a397, 0x00535998).
	std::string	field_0xc;
	// HYPOTHESIS: the dwords' signedness; the two streaming functions read and write them
	// through folded bodies.
	int32u		field_0x1c;
	int32u		field_0x20;
	int32u		field_0x24;
};

typedef char tOfficer_size_is_0x28[ sizeof( tOfficer ) == 0x28 ? 1 : -1 ];

// HYPOTHESIS: the class named in RTTI (vtable 0x007982d0); 0x124 bytes: the streamable base
// and seven officers, read from its copy constructor at 0x00427fb2.
class tOfficerList : public nDataStore::tStreamable
{
public:
	// body at 0x00445573: tShipSystemMask's constructor (0x004454c1) news 0x124 bytes and
	// calls it.
	tOfficerList();
	// The original declares no copy constructor and no destructor: the ones at 0x00427fb2 and
	// 0x00428096 are the compiler's own (the destructor stores no vftable).
	// MATCH-ONLY: declared all the same where SFCOP_OFFICER_IMPLICIT is not defined, so that
	// only the unit that claims them, unsorted/fn_00427382.cpp, emits a copy.
#if !defined( SFCOP_OFFICER_IMPLICIT )
	tOfficerList( const tOfficerList& source );
	virtual	~tOfficerList();
#endif

	// 0x004526cb: copies the seven officers, not tStreamable's members.
	tOfficerList& operator=( const tOfficerList& source );

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );
	// HYPOTHESIS: slot 3 (0x00452744), true when any officer's string is not empty.
	virtual	bool vfunction4();

	// The original's member is the array. MATCH-ONLY: raw storage of the same layout except in the
	// units that ask for the array: 0x00445573's, whose construction of it is the compiler's vector
	// constructor, and unsorted/fn_00427382.cpp, whose copy and destruction are the compiler's.
#ifdef SFCOP_OFFICER_ARRAY
	tOfficer	field_0xc[7];
#else
	int8u	field_0xc[7 * 0x28];
#endif
};

typedef char tOfficerList_size_is_0x124[ sizeof( tOfficerList ) == 0x124 ? 1 : -1 ];

class tSpecEntry;

// The class and its base are the exe's RTTI (tShip, nDatabase::tQuery<tShip>,
// nDatabase::tMemberEval<tShip,nDatabase::tID const&,...>). The exe's vtable holds tShip's own
// functions only in the destructor's slot, the two streaming slots and tDatabaseObject's four SQL
// slots (0x00545ad1 to 0x00546021); the rest are the base's, so the class adds no virtual.
class tShip : public nDatabase::tDatabaseObject
{
public:
	// HYPOTHESIS: its allocator news 0x434 bytes and constructs it with 0x00545737.
	tShip();
	// HYPOTHESIS: the compiler's memberwise copy, out of line at 0x00427c6b; the members below
	// are read from it.
	tShip( const tShip& source );
	// 0x00545806: a new ship of a specification, with the turn it was created and its name
	// (0x0058be95).
	tShip( tSpecEntry* spec, int32s turnCreated, const std::string& name );
	// No destructor is declared: the one at 0x0042801a, which 0x0056e095 calls, stores no
	// vftable, so it is the compiler's own.
	// MATCH-ONLY: declared all the same where TSHIP_IMPLICIT_DESTRUCTOR is not defined, so that only
	// the unit that claims it, unsorted/fn_00427382.cpp, emits a copy.
#if !defined( TSHIP_IMPLICIT_DESTRUCTOR )
	virtual ~tShip();
#endif
	// 0x0045d230: copies the base and every member, the parts through their own assignments.
	tShip& operator=( const tShip& source );

	// vtable slot 1 of the tStreamable base (0x0054595b).
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	// vtable slot 2 (0x00545a17).
	virtual void StreamIn( nDataStore::tInput& input );

	virtual void SQLFillInsertStream( std::stringstream* SQL, bool lastOne = false );
	virtual void SQLFillUpdateStream( std::stringstream* SQL, bool lastOne = false );
	virtual const char* SQLTableName() const;
	virtual const char* SQLFieldNames() const;

	// HYPOTHESIS: a four-byte member getter; identical getters fold to this address.
	int fn_00410223() const;
	std::string fn_00546296() const;
	int fn_00546292() const;
	void fn_005d58e4( int a1 );

	// HYPOTHESIS: accessors 0x0056e40b queries ships by (tMemberEval<tShip,bool,...>,
	// tMemberEval<tShip,nDatabase::tID const&,...>, tMemberEval<tShip,long,std::less<long> >).
	bool fn_00546278() const;
	const nDatabase::tID& fn_0055658b() const;
	long fn_005462cc() const;

	// HYPOTHESIS: the layout is read from the copy constructor 0x00427c6b; the size (0x434) is
	// also the element size of the query results that copy tShip by value (0x0056f2a4,
	// 0x0056f3e0), and 0x0056e095 takes one by value and returns with ret 0x434.
	nDatabase::tID		field_0x48;
	// The SQL streams write field_0x58 as a bool and the int32s members as longs (0x00545ad1).
	bool				field_0x58;
	int32u				field_0x5c;
	int32u				field_0x60;
	int32s				field_0x64;
	int32s				field_0x68;
	std::string			field_0x6c;
	int32s				field_0x7c;
	std::string			field_0x80;
	tDamageState		field_0x90;
	tStoresState		field_0x100;
	tOfficerList		field_0x30c;
	int32s				field_0x430;
};

typedef char tShip_size_is_0x434[ sizeof( tShip ) == 0x434 ? 1 : -1 ];

#endif

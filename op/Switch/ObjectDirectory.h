//	Switch/ObjectDirectory.h
//
//	nSwitch::tObjectDirectory, the table of objects a switch keeps by address, and the base of
//	tCentralObjectDirectory and tProxyObjectDirectory (neither adds a member: both are 0x17c
//	bytes, as the allocations in the tSwitch constructors show).
//
//	HYPOTHESIS: the original's header is not recovered. The class and its bases are named by the
//	exe's RTTI (.?AVtObjectDirectory@nSwitch@@: tDataHandler, then tRefCount); the layout by the
//	constructor (STARFLEETOP 0x00727a90) and the destructor (0x00727d20), the slots by the
//	vtable at 0x007bba68. No member or virtual name is recovered, so each is named by its offset
//	or its slot, and an argument or result whose type the exe does not show is a 32-bit word.

#if !defined( ObjectDirectory_h )
#define ObjectDirectory_h

#include <map>
#include <vector>

#include "Common/BaseTypes.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/Thread.h"
#include "Switch/DataHandler.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tUniqueName.h"

// MATCH-ONLY: the original folds the destructors of the wrappers below with others of the same bytes;
// the unit of the class's destructor (0x00727d20), which calls them, names here the types those
// destructors are claimed with (unsorted/nSwitch__tObjectDirectory.cpp).
#ifndef OBJECT_DIRECTORY_E4
#define OBJECT_DIRECTORY_C0 tInterlockedScalar<long>
#define OBJECT_DIRECTORY_E4 std::map< tUniqueName, fn_00727a40_owner* >
#define OBJECT_DIRECTORY_FC std::vector< int32u >
#define OBJECT_DIRECTORY_114 std::vector< int32u >
#define OBJECT_DIRECTORY_12C std::vector< tUniqueName >
#define OBJECT_DIRECTORY_164 std::vector< int32u >
#endif

class fn_00727a40_owner;
namespace nDataStore { class tBuffer; }

namespace nSwitch
{
	class tPacket;

	class tObjectDirectory : public tDataHandler, public tRefCount
	{
	public:
		// The constructor (STARFLEETOP 0x00727a90) takes the switch it belongs to, as the tSwitch
		// constructors pass themselves; it asks slot 14 for the address of that switch and of
		// itself, and keeps the second in +0xbc.
		tObjectDirectory( tDataHandler *owner );
		virtual ~tObjectDirectory();		// slot 10, STARFLEETOP 0x00727d00 (deleting)
		tObjectDirectory* scalar_deleting_destructor( unsigned char flags );

		// Slots 0 to 10 are tDataHandler's; this class replaces slot 5 and the destructor.
		// Slot 5 (0x0072a2f0) is an asserting body in ObjectDirectory.cpp, line 0x27b.
		virtual void	fn_slot5( int32u arg1, int32u arg2 );

		// Slots 11 to 31 follow the exe's table at 0x007bba68 in order. The ones named below
		// are overridden by tCentralObjectDirectory or tProxyObjectDirectory. A result passed
		// through a hidden first argument is declared as that argument and returned.
		// Slot 11 (0x00728120): walks the table at +0xe4 and the list at +0xfc with its argument.
		virtual void	fn_slot11( int32u arg );
		// Slot 12 (0x00728430): sets the smart pointer at +0xe0; the argument is a smart
		// pointer passed by value and may not be null (assertion text "pCentralID.IsValid()").
		virtual void	fn_slot12( tSmartPtr<tAddress> arg );
		// Slot 13 (0x007284f0): clears the pointer at +0xe0, then calls slot 11 with -1.
		virtual void	fn_slot13( void );
		// Slot 14 (0x007288b0): allocates a 0x48-byte address object for the handler passed.
		virtual tSmartPtr<tAddress>	fn_slot14( tDataHandler *handler );
		// Slot 15 (0x00728730). HYPOTHESIS: the name, as in slots 21 and 29: 0x00722940 looks up
		// the same argument in the table at +0xe4, whose nodes have room for a tUniqueName.
		virtual tSmartPtr<tAddress>	fn_slot15( const tUniqueName& name, int32u arg2, bool arg3,
							const tAddress* arg4 );
		// Slot 16 (0x00728a90): slot 15 for a handler that already has an address.
		virtual void	fn_slot16( const tUniqueName& name, tDataHandler *handler );
		// Slot 17 (0x00729480): hands a packet to the handler its address names.
		virtual void	fn_slot17( tPacket* packet );
		// Slot 18 (0x00729260): makes a packet for an address; keeps it in the vector at +0x164
		// while the flag at +0x144 is set, else passes it to slot 17.
		virtual void	fn_slot18( const tAddress& dest, int32 arg2, const nDataStore::tBuffer* arg3 );
		// Slots 19 and 20 (0x00729690, 0x007296a0) set and clear the flag at +0x144; the
		// second one calls slot 31 before and after.
		virtual void	fn_slot19( void );
		virtual void	fn_slot20( void );
		// Slot 21 is the exe's pure-virtual stub in this class's table (0x00737f86);
		// tCentralObjectDirectory (0x00722940) and tProxyObjectDirectory (0x00724250) fill it.
		virtual tConstSmartPtr<tAddress>	fn_slot21( const tUniqueName& name, int32u arg2 ) = 0;
		// Slot 22 (0x007299b0) and slot 23 (0x00729cc0): takes a handler that closes off the table.
		virtual void	fn_slot22( int32u arg );
		virtual void	fn_slot23( int32u *arg );
		// Slot 24 (0x0072a2c0): returns the smart pointer at +0xe0.
		virtual tSmartPtr<tAddress>	fn_slot24( void );
		// Slot 25 (0x00728520): finds a free place in the vector at +0x114, or appends, stores
		// the argument there and returns its index (assertion text "newObjectID >
		// tAddress::kInvalidObject && newObjectID < pLocalObjectHandlers->size()").
		virtual int32u	fn_slot25( int32u arg );
		// Slot 26 (0x00728b90): slot 15 (0x00728730) keeps its result, a smart pointer returned by
		// value, and passes the name and the address it hands out.
		virtual tSmartPtr<tAddress>	fn_slot26( const tUniqueName& name, const tAddress& address );
		// MATCH-ONLY: the same slot with the result as the hidden argument, the form the message
		// handlers (0x007230b0, 0x00724fc0, 0x00725180) call it in; the original has the one above.
		int32u*	fn_slot26( int32u *result, int32u arg1, int32u arg2 )
		{
			typedef int32u* (tDataHandler::*iSlot26)( int32u *result, int32u arg1, int32u arg2 );
			return ( this->*( *(iSlot26**)this )[26] )( result, arg1, arg2 );
		}
		// Slot 27 (0x00729c00): puts a new message cache in slot 15 under the object's name.
		virtual void	fn_slot27( fn_00727a40_owner* entry );
		// Slot 28 (0x00728f60), slot 29 (0x00729840), slot 30 (0x0072a110).
		// HYPOTHESIS: slot 28's arguments: 0x00722c20 reads the first as an address and the
		// second as the object kept for a name.
		// Slot 29 returns the object kept for a name, or 0 (0x00722940).
		virtual void	fn_slot28( const tAddress& address, fn_00727a40_owner* entry );
		virtual fn_00727a40_owner*	fn_slot29( const tUniqueName& name );
		virtual bool	fn_slot30( int32u arg );
		// Slot 31 (0x007296c0).
		virtual void	fn_slot31( void );

	protected:
		// +0xbc: the address object slot 14 made for this directory, assigned in the
		// constructor.
		tSmartPtr<tAddress>			f_bc;
		// +0xc0: an interlocked value, built with -1.
		OBJECT_DIRECTORY_C0			f_c0;
		// +0xe0: the central directory's address; tCentralObjectDirectory copies f_bc into it.
		tSmartPtr<tAddress>			f_e0;

		// The five members below are each a tSingleAccessWrapper: a pointer, then the tOptex
		// that guards it (0x18 bytes). Each pointer is allocated by the constructor except
		// the one at +0x12c; the destructor deletes them in the reverse order.
		// +0xe4: a std::map whose nodes are 0x44 bytes, the last pointer in each node at +0x3c
		// holding an object the destructor deletes. HYPOTHESIS: the map's and the vectors' element
		// types; the constructor shows only their sizes.
		tSingleAccessWrapper< OBJECT_DIRECTORY_E4 >	f_e4;
		// +0xfc: a std::vector (0x10 bytes) of 4-byte words.
		tSingleAccessWrapper< OBJECT_DIRECTORY_FC >	f_fc;
		// +0x114: a std::vector of 4-byte words; slot 25 keeps the addresses it hands out here.
		tSingleAccessWrapper< OBJECT_DIRECTORY_114 >	f_114;
		// +0x12c: a std::vector of 0x30-byte objects with a virtual destructor, like the member
		// at tDataHandler +0x7c. The constructor clears it.
		tSingleAccessWrapper< OBJECT_DIRECTORY_12C >	f_12c;
		// +0x144: an interlocked flag, built false; slots 19 and 20 set and clear it.
		tInterlockedScalar<bool>	f_144;
		// +0x164: a std::vector (0x10 bytes) of 4-byte words.
		tSingleAccessWrapper< OBJECT_DIRECTORY_164 >	f_164;
	};

	typedef char tObjectDirectory_size_is_0x17c[sizeof(tObjectDirectory) == 0x17c ? 1 : -1];

};

#endif

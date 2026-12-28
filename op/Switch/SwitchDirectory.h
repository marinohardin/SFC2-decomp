//	SwitchDirectory.h
//
//	nSwitch::tSwitchDirectory and nSwitch::tInterSwitchConnection, the pipe between two switches.
//
#if !defined( SwitchDirectory_h )
#define SwitchDirectory_h

#include "Common/Callback.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/Thread.h"
#include "unsorted/MapObject.h"
#include "unsorted/nSwitch__tAddress.h"
#include <list>
#include <map>
#include <string>
#include <vector>

// MATCH-ONLY: a unit that uses the members of tInterSwitchConnection past +0x10 defines
// SWITCH_CONNECTION_MEMBERS first; the others see padding of the same size, so that they do not
// take in the data store buffer's inline bodies.
#ifdef SWITCH_CONNECTION_MEMBERS
#include "Common/DataStore/DataStoreBuffer.h"
#include "Common/Thread/Optex.h"
// MATCH-ONLY: a unit whose destructor expands ~tOptex may name another type of the same size here
// (unsorted/fn_00429a18_guard.h).
#ifndef SWITCH_CONNECTION_OPTEX
#define SWITCH_CONNECTION_OPTEX tOptex
#endif
#endif

class fn_00714cb0_elem;
namespace nSwitch { class tSwitchDirectory; class tInterSwitchConnection; }
namespace nDataStore { class tBuffer; }
class fn_005d8703_ptr;

// RTTI at 0x007bb820. The constructor calls tRefCount at 0x0071d982.
// Only the prefix of the virtual table needed for the default pipe is declared.
class nSwitch::tInterSwitchConnection : public tRefCount	// named in full, so that tools/manifest.py names the nested class right
{
public:
	// Name and base from RTTI, vftable 0x007bb810. No destructor is declared: slot 0 (0x0071d5e0)
	// is a body the linker shares with other classes.
	class tInterSwitchHeader : public nDataStore::tStreamable
	{
	public:
		tInterSwitchHeader();	// 0x0071d580
		// 0x0071d650. HYPOTHESIS: the parameter names; 0x00716d70 copies the first.
		tInterSwitchHeader( const tAddress& address, int32 param_2 );
		virtual void StreamOut( nDataStore::tOutput& output ) const;	// 0x0071d6b0, shared
		virtual void StreamIn( nDataStore::tInput& input );	// 0x0071d8b0, shared

		tAddress field_0c;
		int32 field_54;	// cleared by the default constructor
	};

protected:
	tInterSwitchConnection();	// 0x0071d960
	virtual ~tInterSwitchConnection();

public:
	// HYPOTHESIS: 0x0071ef06 passes the directory by smart pointer and a switch ID.
	// Slot 1 at 0x0071dd50 stores the two arguments at +8 and +0xc.
	virtual void vfunction2( tSmartPtr< tSwitchDirectory > directory, long switchID );
	// Pure slot 2. The WON override at 0x005d7ec8 returns a bool.
	virtual bool vfunction3() = 0;
	// HYPOTHESIS: slot 3 has no arguments or observed result (0x005d804b).
	virtual void vfunction4() = 0;
	// Slot 4 is pure. Its WON override at 0x005d80ce tests the flag at +0x170.
	virtual bool vfunction5() = 0;
	// HYPOTHESIS: slots 5 and 6 have no arguments or result. Slots 5, 6 and 8 are pure; the WON
	// overrides are 0x005d80e0 (empty), 0x005d7ed9 and 0x005d837b, which returns a string.
	virtual void vfunction6() = 0;
	virtual void vfunction7() = 0;
	// 0x0071ddd0. HYPOTHESIS: the parameter names. It writes a header made of the first two and the
	// buffer, which may be null, and hands the bytes to slot 13.
	virtual void vfunction8( const tAddress& address, int32 param_2, const nDataStore::tBuffer* buffer );
	virtual std::string vfunction9() = 0;
	// The names of slots 9, 11 and 12 say nothing: 0x0071e060, 0x0071e220, 0x0071e2a0.
	virtual void vfunction10();
	// 0x0071e090. HYPOTHESIS: the parameter names. It hands the bytes to 0x0071e510 piece by piece.
	virtual void vfunction11( int32u size, const byte* data );
	virtual void vfunction12();
	virtual int32 vfunction13();	// 0x0071e2a0
	// HYPOTHESIS: slot 13, called by 0x0071ddd0 with a buffer's size and bytes; pure, and without a
	// result, because no body or use of one is known here.
	virtual void vfunction14( int32u size, const byte* data ) = 0;
	// Slot 14: the constructor calls it directly, with no arguments, and drops any result.
	virtual void fn_0071e2d0();
	virtual void vfunction16();	// 0x0071e590

	// HYPOTHESIS: takes bytes from the front of the data and returns how many it took.
	int32u fn_0071e510( int32u size, const byte* data );

protected:
	// HYPOTHESIS: the names; slot 1 stores its arguments in the first two. The access: 0x005d8afc,
	// a member of the derived connection, reads the second.
	tSmartPtr< tSwitchDirectory > field_08;
	long field_0c;

private:
	// HYPOTHESIS: the derived constructor initializes its first byte at +0xd0.
#ifdef SWITCH_CONNECTION_MEMBERS
	// Layout from the constructor 0x0071d960, which leaves +0x28 and +0x88 unset.
	SWITCH_CONNECTION_OPTEX field_10;
	int8u field_24;	// the size of a streamed header
	int32u field_28;	// the size of the packet that follows, read by 0x0071e2d0
	int32u field_2c;	// the receive state; 0x0071e2d0 compares it unsigned
	tInterSwitchHeader field_30;
	int32u field_88;	// the bytes the current state waits for
	nDataStore::tBuffer field_8c;
	SWITCH_CONNECTION_OPTEX field_a4;
	nDataStore::tBuffer field_b8;
#else
	char field_10[ 0xc0 ];
#endif
};



typedef char nSwitch_tInterSwitchConnection_size_is_0xd0[ sizeof( nSwitch::tInterSwitchConnection ) == 0xd0 ? 1 : -1 ];
// HYPOTHESIS: 0x58, the end of the last member; no allocation confirms it.
typedef char nSwitch_tInterSwitchHeader_size_is_0x58[ sizeof( nSwitch::tInterSwitchConnection::tInterSwitchHeader ) == 0x58 ? 1 : -1 ];

// RTTI at 0x007bb874 identifies the class and its tRefCount base.
namespace nSwitch { class tSwitchDirectory : public tRefCount
{
public:
	// 0x0071eb90. HYPOTHESIS: the second argument is the default pipe; the tSwitch constructor
	// (0x007136f0) passes its object directory and an empty pointer.
	tSwitchDirectory( tSmartPtr< fn_00714cb0_elem > objectDirectory, tSmartPtr< tInterSwitchConnection > defaultPipe );
	// HYPOTHESIS: 0x00720d30; the tSwitch constructor hands its result to slot 11 of the object
	// directory.
	int32u fn_00720d30();
	// HYPOTHESIS: public access. The caller tests AL at 0x00713eed.
	bool fn_0071f160();
	// HYPOTHESIS: public void member. Initiates shutdown on the connected pipes.
	void fn_0071f1d0();
	// HYPOTHESIS: public access. Reports whether shutdown has completed.
	bool fn_0071f3b0();
	// HYPOTHESIS: public void wrapper taking long. The direct caller discards EAX,
	// and the wrapper passes the argument to the scalar assignment unchanged.
	void fn_0071f630( long value );
	// HYPOTHESIS: public access. The caller stores the returned iterator for removal.
	std::list< tCallback< long >* >::iterator fn_0071fe60( tCallback< long >* callback );
	// HYPOTHESIS: public void member. The removal wrapper passes the saved registration iterator.
	void fn_0071fed0( std::list< tCallback< long >* >::iterator it );
	// HYPOTHESIS: the parameter names. 0x0071e25d passes a connection by smart pointer and
	// streams the result as a switch ID.
	long fn_0071f640( tSmartPtr< tInterSwitchConnection > connection );
	// HYPOTHESIS: takes the switch ID a connection held.
	void fn_0071fa30( long switchID );
	// HYPOTHESIS: a send; tSwitch::fn_00714000 passes its three arguments on.
	void fn_0071faa0( const tAddress* destination, int flags, const nDataStore::tStreamable* object );
	// HYPOTHESIS: it takes the header's two fields and the received bytes.
	void fn_0071fd90( const tAddress& address, int32 param_2, const nDataStore::tBuffer& buffer );
	// HYPOTHESIS: the lookup tSwitch::fn_00714190 passes its switch ID to.
	fn_005d8703_ptr fn_00720540( int32u switchID );
	// HYPOTHESIS: public void member; the parameter names. tSwitch::fn_007147f0 passes the two members
	// of the answer to a request for a connection's IP address.
	void fn_00720b30( long switchID, const std::string& address );

protected:
	// Slot 0 is the deleting destructor. HYPOTHESIS: protected as in tRefCount.
	virtual ~tSwitchDirectory();

private:
	// HYPOTHESIS: private void member. The directory caller checks no result.
	void fn_00720220();
	// HYPOTHESIS: void members taking a long, the type of the callbacks the constructor
	// (0x0071eb90) makes of them.
	void fn_00720250( long value );
	void fn_0071ff00( long switchID );

	// The constructor allocates a tMemberCallback<tSwitchDirectory,long> for each.
	tCallback< long >* field_08;
	tCallback< long >* field_0c;
	// Constructor vtable 0x007bb888. The two callbacks adjust this count.
	tInterlockedScalar< unsigned long > field_10;
	// The constructor sets the tInterlockedScalar<long> vtable at offset 0x30.
	tInterlockedScalar< long > field_30;
	// The constructor's first argument.
	tSmartPtr< fn_00714cb0_elem > field_50;
	// Assertion at 0x0088d7e8. The constructor passes this directory to pipe slot 1.
	tSmartPtr< tInterSwitchConnection > fpDefaultPipe;
	// HYPOTHESIS: 0x0071f1d0 locks a vector with four-byte entries. 0x0071ff00
	// clears an entry by smart pointer assignment before releasing the lock.
	typedef std::vector< tSmartPtr< tInterSwitchConnection > > PipeList;
	tSingleAccessWrapper< PipeList > field_58;
	// The constructor counts it up when it adds a pipe to the list, and keeps the old value at +0x30.
	tInterlockedScalar< long > field_70;
	// Bool scalar vtable 0x007b4adc at +0x90. The check at 0x0071ff00 names it at 0x0088d988.
	tInterlockedScalar< bool > fCentralSwitch;
	// Nested enum from RTTI at 0x007bb87c. Spelling from the assertion at 0x0088d838.
	// HYPOTHESIS: the completed state has value 2 (0x0071f3b0).
	enum eShutdownMode { kShutingDown = 1, kShutdownComplete = 2 };
	tInterlockedScalar< eShutdownMode > fShutdownMode;
	// HYPOTHESIS: a map, by its size and by the constructor its allocation calls (0x00720fd0), which
	// the symbol table names for these types; the original's key and value are not recovered.
	tSingleAccessWrapper< std::map< char, eMapObjectType > > field_d0;
	// The constructor creates the list at +0xe8; registration passes tCallback<long> objects.
	std::list< tCallback< long >* > field_e8;
};

}

// Both original factory paths allocate 0xf4 bytes for this constructor.
typedef char tSwitchDirectory_size_check[ sizeof( nSwitch::tSwitchDirectory ) == 0xf4 ? 1 : -1 ];

#endif

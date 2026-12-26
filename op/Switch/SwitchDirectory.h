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
#include <list>
#include <string>
#include <vector>

class fn_00714cb0_elem;
namespace nSwitch { class tSwitchDirectory; }

// RTTI at 0x007bb820. The constructor calls tRefCount at 0x0071d982.
// Only the prefix of the virtual table needed for the default pipe is declared.
namespace nSwitch { class tInterSwitchConnection : public tRefCount
{
public:
	// Name from RTTI; declared here so that its own header can define it.
	class tInterSwitchHeader;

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
	// HYPOTHESIS: slots 5 to 7 have no arguments or result. Slots 5, 6 and 8 are pure; the WON
	// overrides are 0x005d80e0 (empty), 0x005d7ed9 and 0x005d837b, which returns a string.
	virtual void vfunction6() = 0;
	virtual void vfunction7() = 0;
	virtual void vfunction8();	// 0x0071ddd0
	virtual std::string vfunction9() = 0;

private:
	// HYPOTHESIS: the names; slot 1 stores its arguments in the first two.
	tSmartPtr< tSwitchDirectory > field_08;
	long field_0c;
	// HYPOTHESIS: the derived constructor initializes its first byte at +0xd0.
	char field_10[ 0xc0 ];
};

}

typedef char nSwitch_tInterSwitchConnection_size_is_0xd0[ sizeof( nSwitch::tInterSwitchConnection ) == 0xd0 ? 1 : -1 ];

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

protected:
	// Slot 0 is the deleting destructor. HYPOTHESIS: protected as in tRefCount.
	virtual ~tSwitchDirectory();

private:
	// HYPOTHESIS: private void member. The directory caller checks no result.
	void fn_00720220();

	char field_08[ 0x8 ];
	// Constructor vtable 0x007bb888. The two callbacks adjust this count.
	tInterlockedScalar< unsigned long > field_10;
	// The constructor sets the tInterlockedScalar<long> vtable at offset 0x30.
	tInterlockedScalar< long > field_30;
	char field_50[ 0x4 ];
	// Assertion at 0x0088d7e8. The constructor passes this directory to pipe slot 1.
	tSmartPtr< tInterSwitchConnection > fpDefaultPipe;
	// HYPOTHESIS: 0x0071f1d0 locks a vector with four-byte entries. 0x0071ff00
	// clears an entry by smart pointer assignment before releasing the lock.
	typedef std::vector< tSmartPtr< tInterSwitchConnection > > PipeList;
	tSingleAccessWrapper< PipeList > field_58;
	char field_70[ 0x20 ];
	// Bool scalar vtable 0x007b4adc at +0x90. The check at 0x0071ff00 names it at 0x0088d988.
	tInterlockedScalar< bool > fCentralSwitch;
	// Nested enum from RTTI at 0x007bb87c. Spelling from the assertion at 0x0088d838.
	// HYPOTHESIS: the completed state has value 2 (0x0071f3b0).
	enum eShutdownMode { kShutingDown = 1, kShutdownComplete = 2 };
	tInterlockedScalar< eShutdownMode > fShutdownMode;
	char field_d0[ 0x18 ];
	// The constructor creates the list at +0xe8; registration passes tCallback<long> objects.
	std::list< tCallback< long >* > field_e8;
};

}

// Both original factory paths allocate 0xf4 bytes for this constructor.
typedef char tSwitchDirectory_size_check[ sizeof( nSwitch::tSwitchDirectory ) == 0xf4 ? 1 : -1 ];

#endif

#include "Common/Callback.h"
#include "Common/Exceptions/Validate.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/Thread.h"

#include <list>

namespace nSwitch
{

class tSwitchDirectory;

// RTTI at 0x007bb820. The constructor calls tRefCount at 0x0071d982.
// Only the prefix of the virtual table needed for the default pipe is declared.
class tInterSwitchConnection : public tRefCount
{
protected:
	virtual ~tInterSwitchConnection();

public:
	// HYPOTHESIS: 0x0071ef06 passes the directory by smart pointer and a switch ID.
	// Slot 1 at 0x0071dd50 stores the two arguments at +8 and +0xc.
	virtual void vfunction2( tSmartPtr< tSwitchDirectory > directory, long switchID );
	// Pure slot 2. The WON override at 0x005d7ec8 returns a bool.
	virtual bool vfunction3() = 0;

private:
	// HYPOTHESIS: the derived constructor initializes its first byte at +0xd0.
	char field_08[ 0xc8 ];
};

// RTTI at 0x007bb874 identifies the class and its tRefCount base.
class tSwitchDirectory : public tRefCount
{
public:
	// HYPOTHESIS: public access. The caller tests AL at 0x00713eed.
	bool fn_0071f160();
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

	char field_08[ 0x28 ];
	// The constructor sets the tInterlockedScalar<long> vtable at offset 0x30.
	tInterlockedScalar< long > field_30;
	char field_50[ 0x4 ];
	// Assertion at 0x0088d7e8. The constructor passes this directory to pipe slot 1.
	tSmartPtr< tInterSwitchConnection > fpDefaultPipe;
	char field_58[ 0x38 ];
	// The constructor installs the bool scalar vtable 0x007b4adc at +0x90.
	tInterlockedScalar< bool > field_90;
	char field_b0[ 0x38 ];
	// The constructor creates the list at +0xe8; registration passes tCallback<long> objects.
	std::list< tCallback< long >* > field_e8;
};

// Both original factory paths allocate 0xf4 bytes for this constructor.
typedef char tSwitchDirectory_size_check[ sizeof( tSwitchDirectory ) == 0xf4 ? 1 : -1 ];

// FUNCTION: STARFLEETOP 0x0071f160
bool tSwitchDirectory::fn_0071f160()
{
	if( field_90 )
		return true;

	// The reconstructed SmartPtr header defines Get but only declares IsValid.
	if( !fpDefaultPipe.Get() )
	{
		nException::tValidationFailed failed( "fpDefaultPipe.IsValid()", __FILE__, 99 );
		failed.ReportException();
	}
	return fpDefaultPipe.Get()->vfunction3();
}

// FUNCTION: STARFLEETOP 0x0071f630
void tSwitchDirectory::fn_0071f630( long value )
{
	field_30 = value;
}

// FUNCTION: STARFLEETOP 0x0071fe60
std::list< tCallback< long >* >::iterator tSwitchDirectory::fn_0071fe60( tCallback< long >* callback )
{
	field_e8.push_front( callback );
	return field_e8.begin();
}

// FUNCTION: STARFLEETOP 0x0071fed0
void tSwitchDirectory::fn_0071fed0( std::list< tCallback< long >* >::iterator it )
{
	field_e8.erase( it );
}

// FUNCTION: STARFLEETOP 0x00720220
void tSwitchDirectory::fn_00720220()
{
	for( std::list< tCallback< long >* >::iterator it = field_e8.begin(); it != field_e8.end(); ++it )
	{
		(*it)->Callback( 0 );
	}
}

}

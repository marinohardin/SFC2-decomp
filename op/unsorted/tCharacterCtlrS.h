//	tCharacterCtlrS.h
//
//	The character server's controller. Name and base from the exe's RTTI, vftable 0x007b37ac.
//
#if !defined( tCharacterCtlrS_h )
#define tCharacterCtlrS_h

#include "Common/Callback.h"
#include "Common/Object.h"
#include "Common/Thread/Optex.h"
#include "unsorted/fn_0059a25d_Object.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tCampaignInfo.h"
#include "unsorted/tCharacterSettings.h"
#include "unsorted/tStatTracker.h"

#include <vector>

class tServCharacter;

// Layout from the constructor 0x00598b8b and the destructor 0x00598d0d; the character relay's
// constructor (0x0059a51c) allocates 0x32c bytes.
class tCharacterCtlrS : public tObject
{
public:
	// HYPOTHESIS: the parameter's type; the constructor pops one.
	tCharacterCtlrS( void* param_1 );
	virtual ~tCharacterCtlrS();

	// HYPOTHESIS: the return type; 0x0059737f hands it the characters of a response.
	void fn_0059942a( std::vector<tServCharacter>& characters );

	tOptex field_08;
	tCharacterSettings field_1c;
	void* field_198;	// HYPOTHESIS: the type
	tCampaignInfo field_19c;
	// HYPOTHESIS: a tSingleAccessWrapper of a library tree (the constructor allocates its head
	// node), fn_00599c87_tree; the destructor locks it with the wrapper's Lock.
	fn_0059a25d_Object field_304;
	// HYPOTHESIS: an object of 12 bytes, deleted through its vftable; the size and the
	// tMemberCallback on this class (0x0059a28c) suggest the address status callback.
	tCallback< nSwitch::tAddress::tStatusChangeInfo >* field_31c;
	int field_320;	// HYPOTHESIS: the type
	tStatCounter<long> field_324;
};

typedef char tCharacterCtlrS_size_is_0x32c[ sizeof( tCharacterCtlrS ) == 0x32c ? 1 : -1 ];

#endif

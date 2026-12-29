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
#ifdef TCHARACTERCTLRS_LOCKED_POINTER
#include "unsorted/tObject_00583828.h"
#endif

#include <vector>

class fn_0059918c_entry;
struct fn_0057a96e_info;
class tCharacterRelayS;
class tClientCharacter;
class tServCharacter;

// Layout from the constructor 0x00598b8b and the destructor 0x00598d0d; the character relay's
// constructor (0x0059a51c) allocates 0x32c bytes.
class tCharacterCtlrS : public tObject
{
public:
	// HYPOTHESIS: the parameter's type; the constructor pops one.
	tCharacterCtlrS( void* relay );
	virtual ~tCharacterCtlrS();

	// HYPOTHESIS: takes the campaign info of a turn response (0x005969e7), for field_19c; the
	// return type is not known.
	void fn_00598ef8( const tCampaignInfo& info );
	// Enters the address of each connected character of a list under its log on relay's name, then
	// waits up to ten minutes while the count at +0x320 is not zero.
	void fn_00598f0a( const std::vector<tServCharacter>& characters );
	// Hands each character of a list to 0x005992f5 with the result.
	void fn_00599271( const std::vector<tServCharacter>& characters, int32 result );
	// Answers the log on request of a character with the result.
	void fn_005992f5( const tClientCharacter& character, int32 result );
	// HYPOTHESIS: finds a character's entry by its name and copies it; false when there is none.
	bool fn_0059987a( const std::string& name, fn_0059918c_entry& entry );
	// HYPOTHESIS: stores a character's entry back by its name; the return type is not known.
	void fn_00599938( const std::string& name, const fn_0059918c_entry& entry );
	// HYPOTHESIS: reports a text ("Logged On") for a character; the return type is not known.
	void fn_005999ee( const std::string& text, const tClientCharacter& character );
	// HYPOTHESIS: the return type; 0x0059737f hands it the characters of a response.
	void fn_0059942a( std::vector<tServCharacter>& characters );
	// The callback at +0x31c: a character's address has connected (0) or gone away (1).
	// HYPOTHESIS: fn_0057a96e_info stands in for nSwitch::tAddress::tStatusChangeInfo.
	void fn_005995c8( fn_0057a96e_info info );

	tOptex field_08;
	tCharacterSettings field_1c;
	tCharacterRelayS* field_198;	// 0x005992f5 calls 0x0059b49e on it
	tCampaignInfo field_19c;
	// HYPOTHESIS: a tSingleAccessWrapper of a library tree (the constructor allocates its head
	// node), fn_00599c87_tree; the destructor locks it with the wrapper's Lock.
#ifdef TCHARACTERCTLRS_LOCKED_POINTER	// MATCH-ONLY: set by the constructor's unit, to name the wrapper's constructor (0x00583828) as it is claimed
	tObject_00583828 field_304;
#else
	fn_0059a25d_Object field_304;
#endif
	// HYPOTHESIS: an object of 12 bytes, deleted through its vftable; the size and the
	// tMemberCallback on this class (0x0059a28c) suggest the address status callback.
	tCallback< nSwitch::tAddress::tStatusChangeInfo >* field_31c;
	int32u field_320;	// 0x00598f0a counts in it and compares it unsigned
	tStatCounter<long> field_324;
};

typedef char tCharacterCtlrS_size_is_0x32c[ sizeof( tCharacterCtlrS ) == 0x32c ? 1 : -1 ];

#endif

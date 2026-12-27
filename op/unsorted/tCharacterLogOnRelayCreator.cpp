// Unit:      unsorted/tCharacterLogOnRelayCreator.cpp
// Functions: 0x005f1766 to 0x005f17ad, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientCreator.h"

#include "unsorted/tCharacterLogOnRelayC.h"

// The name string of unsorted/fn_005F171A.cpp.
extern std::string g_00c39640;

// HYPOTHESIS: derives from tMetaClientCreator, as its constructor shows; the argument's type and
// the member at +0x44 are guesses.
class tCharacterLogOnRelayCreator : public tMetaClientCreator
{
public:
	tCharacterLogOnRelayCreator( void* param_1 );
	virtual ~tCharacterLogOnRelayCreator();
	virtual void vfunction3();
	tCharacterLogOnRelayCreator* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	tCharacterLogOnRelayC* fn_005f17ad();

	void* field_44;
};

// FUNCTION: STARFLEETOP 0x005f1766
tCharacterLogOnRelayCreator::tCharacterLogOnRelayCreator( void* param_1 )
	: tMetaClientCreator( g_00c39640 ), field_44( param_1 )
{
}

// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
// FUNCTION: STARFLEETOP 0x005f1786
tCharacterLogOnRelayCreator* tCharacterLogOnRelayCreator::scalar_deleting_destructor( unsigned char flags )
{
	this->tCharacterLogOnRelayCreator::~tCharacterLogOnRelayCreator();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x005f17a2
tCharacterLogOnRelayCreator::~tCharacterLogOnRelayCreator()
{
}

// FUNCTION: STARFLEETOP 0x005f17ad
tCharacterLogOnRelayC* tCharacterLogOnRelayCreator::fn_005f17ad()
{
	return new tCharacterLogOnRelayC( field_44 );
}

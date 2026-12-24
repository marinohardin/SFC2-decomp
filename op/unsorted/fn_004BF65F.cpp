#include <map>
#include "unsorted/tActionBase.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_004bf6b9_owner.h"

// HYPOTHESIS: the registry keeps its map of names to value objects at +4.
struct fn_004bf6b9_layout
{
	char m00[4];
	std::map<tString, tValueBase*> m04;
};

// FUNCTION: STARFLEETOP 0x004bf65f
tValueBase* fn_004bf6b9_owner::fn_004bf65f( const char* name )
{
	fn_004bf6b9_layout* self = (fn_004bf6b9_layout*)this;
	tValueBase* result = 0;
	std::map<tString, tValueBase*>::iterator it;
	{
		tString key( name );
		it = self->m04.find( key );
	}
	if( it != self->m04.end() )
		result = (*it).second;
	return result;
}

// FUNCTION: STARFLEETOP 0x004bf6b9
bool fn_004bf6b9_owner::fn_004bf6b9( long arg1, long arg2 )
{
	tValue<tString>* value = (tValue<tString>*)fn_004bf65f( (const char*)arg1 );
	if( value == 0 )
		return false;
	*value = *(const tString*)arg2;
	return true;
}

// FUNCTION: STARFLEETOP 0x004bf8d6
void fn_004bf8d6()
{
	fn_004d35bf("DesireGameSpeed", false);
	fn_004d35bf("DesireSoundVolume", false);
	fn_004d35bf("DesireMusicVolume", false);
	fn_004d35bf("DesireVoiceVolume", false);
	fn_004d35bf("DesireScrollSpeed", false);
}

#include "unsorted/tMetaMapHex.h"

#include "unsorted/tMetaLocationSpec.h"

// tMetaLocationSpec is declared in unsorted/tMetaLocationSpec.h.










#include "Meta/Servers/Mission/AsynchMissionProcedures/tTaskPrepareMatchedMission.h"
#include "unsorted/fn_0057a481_object.h"
#include "unsorted/fn_00586017_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/tMatchedMission.h"

// Returns one of the server's strings, chosen by the mission's hex.
// HYPOTHESIS: the object at +0x3b4 is the matched mission, by the point at +0x60; the vector of
// strings is the one fn_00585bde_owner.h places at the same offset.
// FUNCTION: STARFLEETOP 0x00581e15
std::string tTaskPrepareMatchedMission::fn_00581e15()
{
	int count = ( (std::vector< std::string >*)( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00586126() )->size();
	int x = ( (tMatchedMission*)( (fn_0057a481_object*)field_10 )->fn_0057a488() )->field_60.fn_0055f269();
	int y = ( (tMatchedMission*)( (fn_0057a481_object*)field_10 )->fn_0057a488() )->field_60.fn_005e8f21();
	int index = x * y % count;
	return ( *(std::vector< std::string >*)( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00586126() )[index];
}

// FUNCTION: STARFLEETOP 0x005822ae
void tTaskPrepareMatchedMission::fn_005822ae( tMetaLocationSpec& location, tMetaMapHex& hex )
{
	location.fRange = 0;
	location.fLocationWhoHexFlags = 0;

	int32 key = 0;
	// HYPOTHESIS: the location codes are stored as integers in the map that the
	// current tMetaMapHex declaration models as having float values.
	switch( *(const int32*)&hex.fn_0053a2fc().find( key )->second )
	{
		case 0:  location.fLocationWhoHexFlags = 0x000008; break;
		case 1:  location.fLocationWhoHexFlags = 0x000010; break;
		case 2:  location.fLocationWhoHexFlags = 0x000020; break;
		case 3:  location.fLocationWhoHexFlags = 0x000080; break;
		case 4:  location.fLocationWhoHexFlags = 0x000100; break;
		case 5:  location.fLocationWhoHexFlags = 0x000040; break;
		case 6:  location.fLocationWhoHexFlags = 0x000400; break;
		case 7:  location.fLocationWhoHexFlags = 0x000200; break;
		case 23: location.fLocationWhoHexFlags = 0x000800; break;
	}

	key = 1;
	switch( *(const int32*)&hex.fn_0053a2fc().find( key )->second )
	{
		case 8:  location.fLocationWhoHexFlags = 0x001000; break;
		case 9:  location.fLocationWhoHexFlags = 0x002000; break;
		case 10: location.fLocationWhoHexFlags = 0x004000; break;
		case 11: location.fLocationWhoHexFlags = 0x008000; break;
		case 12: location.fLocationWhoHexFlags = 0x010000; break;
		case 13: location.fLocationWhoHexFlags = 0x020000; break;
		case 14: location.fLocationWhoHexFlags = 0x040000; break;
		case 15: location.fLocationWhoHexFlags = 0x080000; break;
	}

	location.fLocationObjectFlags = 0;
	switch( hex.fn_0053a35c() )
	{
		case 1:
			location.fLocationObjectFlags |= 0x07c0;
			break;
		case 2:
			location.fLocationObjectFlags |= 0x07c0;
			break;
		case 4:
			location.fLocationObjectFlags |= 0x07c0;
			break;
		case 8:
			location.fLocationObjectFlags |= 0x07c0;
			break;
		case 16:
			location.fLocationObjectFlags |= 0x07c0;
			break;
	}

	switch( hex.fn_0053a33c() )
	{
		case 0x0007:
		case 0x0038:
		case 0x01c0:
		case 0x0e00:
			location.fLocationObjectFlags |= 0x7800;
			break;
	}

	int32 terrain = hex.fn_0053a31c();
	if( terrain & 0x00fc0000 )
		location.fLocationObjectFlags |= 0x04;
	if( terrain & 0x02000000 )
		location.fLocationObjectFlags |= 0x08;
	if( terrain & 0x00000fc0 )
		location.fLocationObjectFlags |= 0x01;
	if( terrain & 0x0003f000 )
		location.fLocationObjectFlags |= 0x02;
	if( terrain & 0x01000000 )
		location.fLocationObjectFlags |= 0x10;
	if( terrain & 0x0000003f )
		location.fLocationObjectFlags |= 0x20;
}

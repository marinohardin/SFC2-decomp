// Unit:      unsorted/tMetaSpecLoader__tMetaSpecSettings_0058AC34.cpp
// Functions: 0x0058ac34 to 0x0058ac45, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Settings.h"
#include "unsorted/tMetaSpecLoader.h"

void fn_005d80e0( void * );
tSettings *fn_0040c868();

// FUNCTION: STARFLEETOP 0x0058ac34
void tMetaSpecLoader::tMetaSpecSettings::fn_0058ac34()
{
	// MATCH-ONLY: the empty body at 0x005d80e0, called with the object in ecx.
	typedef void (__fastcall *fn_005d80e0_Call)( void * );
	((fn_005d80e0_Call)fn_005d80e0)( this );
	fn_0058ac45();
}

// FUNCTION: STARFLEETOP 0x0058ac45
void tMetaSpecLoader::tMetaSpecSettings::fn_0058ac45()
{
	fn_0040c868()->GetList( "ShipNames/Federation", &field_14, &field_04 );
	fn_0040c868()->GetList( "ShipNames/Klingon", &field_34, &field_24 );
	fn_0040c868()->GetList( "ShipNames/Romulan", &field_54, &field_44 );
	fn_0040c868()->GetList( "ShipNames/Lyran", &field_74, &field_64 );
	fn_0040c868()->GetList( "ShipNames/Hydran", &field_94, &field_84 );
	fn_0040c868()->GetList( "ShipNames/Gorn", &field_b4, &field_a4 );
	fn_0040c868()->GetList( "ShipNames/ISC", &field_d4, &field_c4 );
	fn_0040c868()->GetList( "ShipNames/Mirak", &field_f4, &field_e4 );
	fn_0040c868()->GetList( "ShipNames/Orion", &field_114, &field_104 );
	fn_0040c868()->GetList( "ShipNames/OrionOrion", &field_134, &field_124 );
	fn_0040c868()->GetList( "ShipNames/OrionKorgath", &field_154, &field_144 );
	fn_0040c868()->GetList( "ShipNames/OrionPrime", &field_174, &field_164 );
	fn_0040c868()->GetList( "ShipNames/OrionTigerHeart", &field_194, &field_184 );
	fn_0040c868()->GetList( "ShipNames/OrionBeastRaiders", &field_1b4, &field_1a4 );
	fn_0040c868()->GetList( "ShipNames/OrionSyndicate", &field_1d4, &field_1c4 );
	fn_0040c868()->GetList( "ShipNames/OrionWyldeFire", &field_1f4, &field_1e4 );
	fn_0040c868()->GetList( "ShipNames/OrionCamboro", &field_214, &field_204 );
}

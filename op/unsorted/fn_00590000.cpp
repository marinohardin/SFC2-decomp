// Unit:      unsorted/fn_00590000.cpp
// Functions: 0x00590400 to 0x00590a34, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "unsorted/tSpecEntry.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/fn_00556583_owner.h"
#include "unsorted/fn_0053434b_object.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/fn_005915e2_owner.h"
#include "unsorted/tAICharacterParameters.h"
#include "unsorted/fn_005915e6_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/c_0054628e.h"
#include "unsorted/tObject_005915ea.h"
#include "unsorted/tListBox_Base.h"
#include "unsorted/fn_005915f6_owner.h"
#include "unsorted/fn_005915fa_owner.h"
#include "unsorted/fn_0043e366_part.h"

long __fastcall fn_0054b552( char* param_1 );
unsigned long __fastcall fn_00547a28( const void* pObject );

char fn_0040503b( const std::string& param_1, char* param_2 );

// The twenty names the lookup walks.
extern char* g_00869c64[20];
// HYPOTHESIS: a short text; its content is not recovered.
extern char g_00869cfc[];

// HYPOTHESIS: the parameter is another tSpecEntry: each getter reads the member it is stored in.
// The linker shares the getters among classes, hence the casts to the classes that claim them.
// FUNCTION: STARFLEETOP 0x00590400
tSpecEntry& tSpecEntry::fn_00590400( const void* param_1 )
{
	if( this != param_1 )
	{
		field_0xc = ( (tCurrentTime*)param_1 )->fn_0055f269();
		field_0x10 = *(const std::string*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse*)param_1 )->fn_0058c2e1();
		field_0x20 = ( (tSpecEntry*)param_1 )->fn_0055d2b3();
		field_0x30 = ( (tSpecEntry*)param_1 )->fn_00559cb4();
		field_0x34 = ( (tSpecEntry*)param_1 )->fn_0054deec();
		field_0x38 = ( (tSpecEntry*)param_1 )->fn_0055657f();
		field_0x3c = ( (fn_00556583_owner*)param_1 )->fn_00556583();
		field_0x40 = fn_0054b552( (char*)param_1 );
		field_0x44 = ( (const fn_0053434b_object*)param_1 )->fn_0053434b();
		field_0x48 = ( (tState_Namespace_Tactical::tCameraMgrEx*)param_1 )->tCameraMgrEx::vfunction9();
		field_0x4c = ( (fn_005915e2_owner*)param_1 )->fn_005915e2();
		field_0x50 = ( (tAICharacterParameters*)param_1 )->fn_00598b08();
		field_0x54 = ( (fn_005915e6_owner*)param_1 )->fn_005915e6();
		field_0x58 = ( (fn_005430ad_owner*)param_1 )->fn_00543455();
		field_0x5c = ( (c_0054628e*)param_1 )->fn_0054628e();
		field_0x60 = ( (const tShip*)param_1 )->fn_00546292();
		field_0x64 = ( (const tShip*)param_1 )->fn_00410223();
		field_0x68 = (int32s)( (tObject_005915ea*)param_1 )->fn_005915ea();
		field_0x6c = ( (tListBox_Base*)param_1 )->tListBox_Base::vfunction45();
		field_0x70 = ( (tListBox_Base*)param_1 )->tListBox_Base::vfunction46();
		field_0x74 = ( (fn_005915f6_owner*)param_1 )->fn_005915f6();
		field_0x78 = ( (fn_005915fa_owner*)param_1 )->fn_005915fa();
		field_0x7c = ( (const tShip*)param_1 )->fn_005462cc();
		field_0x80 = ( (fn_0043e366_part*)param_1 )->fn_0043da08();
		field_0x84 = fn_00547a28( param_1 );
		field_0x88.fn_00450e41( *( (tSpecEntry*)param_1 )->fn_005915fe() );
		field_0xf8.fn_004457b7( *( (tSpecEntry*)param_1 )->fn_0054a889() );
	}

	return *this;
}

// HYPOTHESIS: the class is not known; the function takes a this it never reads.
class fn_00590559_owner
{
public:
	int fn_00590559( const std::string& param_1 );
};

// The number of the race with this name, -2 for none.
// FUNCTION: STARFLEETOP 0x00590559
int fn_00590559_owner::fn_00590559( const std::string& param_1 )
{
	if( fn_0040503b( param_1, "Federation" ) )
		return 0;
	else if( fn_0040503b( param_1, "Klingon" ) )
		return 1;
	else if( fn_0040503b( param_1, "Romulan" ) )
		return 2;
	else if( fn_0040503b( param_1, "Lyran" ) )
		return 3;
	else if( fn_0040503b( param_1, "Hydran" ) )
		return 4;
	else if( fn_0040503b( param_1, "Gorn" ) )
		return 5;
	else if( fn_0040503b( param_1, "ISC" ) )
		return 6;
	else if( fn_0040503b( param_1, "Mirak" ) )
		return 7;
	else if( fn_0040503b( param_1, "Orion" ) )
		return 16;
	else if( fn_0040503b( param_1, "OrionOrion" ) )
		return 8;
	else if( fn_0040503b( param_1, "OrionKorgath" ) )
		return 9;
	else if( fn_0040503b( param_1, "OrionPrime" ) )
		return 10;
	else if( fn_0040503b( param_1, "OrionTigerHeart" ) )
		return 11;
	else if( fn_0040503b( param_1, "OrionBeastRaiders" ) )
		return 12;
	else if( fn_0040503b( param_1, "OrionSyndicate" ) )
		return 13;
	else if( fn_0040503b( param_1, "OrionWyldeFire" ) )
		return 14;
	else if( fn_0040503b( param_1, "OrionCamboro" ) )
		return 15;
	else if( fn_0040503b( param_1, "Monster" ) )
		return 17;
	else if( fn_0040503b( param_1, "Neutral" ) )
		return 23;
	else if( fn_0040503b( param_1, g_00869cfc ) )
		return -2;

	return -2;
}

// HYPOTHESIS: the class is not known; the function takes a this it never reads.
class fn_00590728_owner
{
public:
	int fn_00590728( const std::string& param_1 );
};

// FUNCTION: STARFLEETOP 0x00590728
int fn_00590728_owner::fn_00590728( const std::string& param_1 )
{
	for( int i = 0; i < 20; i++ )
	{
		if( fn_0040503b( param_1, g_00869c64[i] ) )
			return i;
	}

	return -1;
}

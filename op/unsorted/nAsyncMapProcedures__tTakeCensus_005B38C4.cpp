// Unit:      unsorted/nAsyncMapProcedures__tTakeCensus_005B38C4.cpp
// Functions: 0x005b38c4 to 0x005b3dd4, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/nAsyncMapProcedures__tTakeCensus.h"
#include "unsorted/fn_005430ad_owner.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0054efe0_owner.h"
#include "unsorted/fn_0054efe5_owner.h"
#include "unsorted/fn_005b776b_owner.h"
#include "unsorted/fn_005c45a7_Holder.h"
#include "unsorted/fn_005c45c7_Holder.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "unsorted/nAsyncMapProcedures__tTurnBreak.h"
#include "unsorted/fn_005bbcab_owner.h"
#include "unsorted/fn_005c42d0_Holder.h"
#include "unsorted/fn_005c42f0_Holder.h"
#include "unsorted/fn_005c4319_Holder.h"
#include "unsorted/fn_005c4587_Holder.h"
#include "unsorted/fn_005c478f_Holder.h"
#include "unsorted/tAccessPointer_005ab93f.h"
#include "unsorted/tAICharacterParameters.h"
#include "unsorted/tDistanceToEmpireBase.h"
#include "unsorted/tEmpireEconomicStatus.h"
#include "unsorted/fn_00463046_owner.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include <algorithm>
#include <stdlib.h>

// The library's vector assignment for characters, claimed in unsorted/fn_00551F45.cpp.
template<>
std::vector< tServCharacter >& std::vector< tServCharacter >::operator=( const std::vector< tServCharacter >& _X );

// The two random_shuffle helpers claimed in unsorted/fn_005B4000.cpp (0x005b4194, 0x005b41fa).
namespace std
{
template<> void _Random_shuffle( tAICharacterParameters* _F, tAICharacterParameters* _L, int* );
template<> void _Random_shuffle( nDatabase::tID* _F, nDatabase::tID* _L, int* );
};

// The library's vector members for ship strengths and AI parameters, claimed in
// unsorted/fn_00462000.cpp (0x00462fd8) and unsorted/fn_00552000.cpp (0x005529c6).
template<> std::vector< tShipStrength >::vector( const std::vector< tShipStrength >& _X );
template<> void std::vector< tAICharacterParameters >::push_back( const tAICharacterParameters& _X );

// The operator* every access pointer shares, claimed in unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the pointer tMapCtlrS::fn_005b9f5c returns, as in unsorted/fn_005AB700.cpp. That function
// is claimed for the vector of int, whose pointer has another destructor (0x0042c75e); this one
// builds the result in place, passing the hidden result pointer by hand, and expands the destructor
// 0x005ab93f.
class fn_005b9f5c_pointer
{
public:
	fn_005b9f5c_pointer( tMapCtlrS* ctlr ) : field_00( ctlr ) {}
	__forceinline ~fn_005b9f5c_pointer()
	{
		( (tAccessPointer_005ab93f*)this )->fn_005ab96a();
	}

	// The tOptex, which the called function constructs with the rest of the pointer.
	struct tAccess
	{
		tAccess( tMapCtlrS* ctlr )
		{
			( ctlr->*reinterpret_cast<void (tMapCtlrS::*)( tAccess* )>( &tMapCtlrS::fn_005b9f5c ) )( this );
		}
		~tAccess() { ( (tOptex*)this )->~tOptex(); }
		long pad00[5];
	} field_00;
	long pad14[2];
};

// HYPOTHESIS: the callback for the census request: keeps its two numbers, or the controller's where
// they are -1, and asks for the characters.
// MATCH-ONLY: the casts name the request's and the controller's getters as they are claimed;
// tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount.
// FUNCTION: STARFLEETOP 0x005b38c4
void nAsyncMapProcedures::tTakeCensus::fn_005b38c4( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	fn_00719050();

	field_a8 = ( (fn_0054efe0_owner&)field_48 ).fn_0054efe0() == -1
		? ( (fn_005c45a7_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c45a7()
		: ( (fn_0054efe0_owner&)field_48 ).fn_0054efe0();
	field_ac = ( (fn_0054efe5_owner&)field_48 ).fn_0054efe5() == -1
		? ( (fn_005c45c7_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c45c7()
		: ( (fn_0054efe5_owner&)field_48 ).fn_0054efe5();

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 16 ), false );
	field_1c->fn_00714020( field_74, 7, &request );
}

// HYPOTHESIS: the callback for the characters: keeps them and works out the census.
// MATCH-ONLY: the cast names the response's getter by the one symbol 0x0058c2e1 has.
// FUNCTION: STARFLEETOP 0x005b39c1
void nAsyncMapProcedures::tTakeCensus::fn_005b39c1( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	field_64 = (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1();
	fn_005b3ad5();
}

// FUNCTION: STARFLEETOP 0x005b3a55
bool nAsyncMapProcedures::tTakeCensus::fn_005b3a55( int wanted, int present, int value )
{
	bool missing = false;
	int difference = wanted - present;
	if( difference > 0 )
	{
		if( difference > field_a8 )
			difference = field_a8;
		fn_005b3dd4( value, difference );
		missing = true;
	}
	else
	{
		if( difference == 0 && ( (fn_005c45a7_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c45a7() > 0 )
			difference = -( (fn_005c4587_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c4587();
		if( difference < -field_ac )
			difference = -field_ac;
		fn_005b3d32( value, abs( difference ) );
	}
	return missing;
}

// HYPOTHESIS: the census: counts the characters of each of 25 empires, those with bit 2 of +0x114
// set (bit 3 clear) apart from the others, whose hexes it collects; then adds or removes
// characters until each empire has the number its bases call for.
// MATCH-ONLY: the casts name the controller's functions by the classes they are claimed on, and the
// folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x005b3ad5
void nAsyncMapProcedures::tTakeCensus::fn_005b3ad5()
{
	( (tMapCtlrS*)field_44 )->fn_005b90b4();

	int aiCounts[25];
	int playerCounts[25];
	for( int i = 0; i < 25; i++ )
	{
		playerCounts[i] = 0;
		aiCounts[i] = 0;
	}

	for( std::vector<tServCharacter>::iterator it = field_64.begin(); it != field_64.end(); ++it )
	{
		int empire = ( (fn_005430ad_owner*)it )->fn_005434a3();
		if( it->fn_005433e8() )
		{
			if( !it->fn_005433f4() )
				aiCounts[empire]++;
		}
		else
		{
			playerCounts[empire]++;
			field_b0.push_back( ( (fn_005430ad_owner*)it )->fn_005434b1() );
		}
	}
	( (fn_005bbcab_owner*)field_44 )->fn_005bbc61( (int)&field_b0 );

	float scale = ( (fn_005c478f_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c4d06();
	fn_005b9f5c_pointer distances( (tMapCtlrS*)field_44 );
	int total = 0;
	for( std::vector<tDistanceToEmpireBase>::iterator base = ( (std::vector<tDistanceToEmpireBase>&)*(tAccessPointer< int, int >&)distances ).begin();
		base != ( (std::vector<tDistanceToEmpireBase>&)*(tAccessPointer< int, int >&)distances ).end(); ++base )
	{
		int empire = base->fn_005b649e();
		if( empire != 0x17 )
		{
			int present = aiCounts[empire] + playerCounts[empire];
			int count = base->fn_005b64dc();
			total += count;
			int wanted = ( (fn_005c42d0_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c42d0();
			if( wanted == -1 )
				wanted = count * scale;
			fn_005b3a55( wanted, present, empire );
		}
	}

	float first = ( (fn_005c42f0_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c42f0();
	float second = ( (fn_005c4319_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c4319();
	float firstRate = first * scale;
	float secondRate = second * scale;
	int wantedFirst = total * firstRate;
	int wantedSecond = total * secondRate;
	int presentFirst = aiCounts[16] + playerCounts[16];
	int presentSecond = aiCounts[17] + playerCounts[17];
	fn_005b3a55( wantedFirst, presentFirst, 16 );
	fn_005b3a55( wantedSecond, presentSecond, 17 );
	( (tAccessPointer_005ab93f&)distances ).fn_005ab96a();

	std::random_shuffle( ( (std::vector<tAICharacterParameters>&)field_78 ).begin(), ( (std::vector<tAICharacterParameters>&)field_78 ).end() );
	std::random_shuffle( field_88.begin(), field_88.end() );
	( (fn_005bbcab_owner*)field_44 )->fn_005bb802( (std::vector<tAICharacterParameters>&)field_78, true );
	fn_005b4142();
	field_44->fn_005bb86e( &field_88 );
}

// HYPOTHESIS: a member of tTakeCensus: it walks the character vector at +0x64 and adds to the ID
// vector at +0x88 of that class's layout. It looks at no more than count characters and collects
// the IDs of those that hold the given value at +0x108 and have bit 2 of +0x114 set, bit 3 clear.
// FUNCTION: STARFLEETOP 0x005b3d32
void nAsyncMapProcedures::tTakeCensus::fn_005b3d32( int value, int count )
{
	for( std::vector<tServCharacter>::iterator i = field_64.begin(); i != field_64.end() && count > 0; i++, count-- )
	{
		// HYPOTHESIS: 0x00543495 is declared on the record's other name, fn_005430ad_owner.
		if( ((fn_005430ad_owner*)i)->fn_00543495() == value && i->fn_005433e8() && !i->fn_005433f4() )
		{
			nDatabase::tID id = i->GetID();
			field_88.push_back( id );
		}
	}
}

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8).
// MATCH-ONLY: with the body in view the compiler knows it cannot throw, so 0x005b3dd4 sets no
// unwind state before the call, as in the original. 0x005b3ad5 above does set one: with throw(),
// as other units write it, that store is lost there too.
inline tOptex::~tOptex()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// HYPOTHESIS: adds count characters of an empire to the vector at +0x78. Each has a random hex of
// that empire, two random numbers and one ship whose battle value lies between two limits, which
// scale with the empire's economic status.
// MATCH-ONLY: the casts name the controller's functions by the classes they are claimed on, the
// folded operator* (0x00604259) and the ship vector's push_back (0x00463046) by their one symbol.
// FUNCTION: STARFLEETOP 0x005b3dd4
void nAsyncMapProcedures::tTakeCensus::fn_005b3dd4( int value, int count )
{
	bool found = false;
	fn_005b9f5c_pointer distances( (tMapCtlrS*)field_44 );
	std::vector<tDistanceToEmpireBase>::iterator base;
	for( base = ( (std::vector<tDistanceToEmpireBase>&)*(tAccessPointer< int, int >&)distances ).begin();
		base != ( (std::vector<tDistanceToEmpireBase>&)*(tAccessPointer< int, int >&)distances ).end(); ++base )
	{
		if( base->fn_005b649e() == value )
		{
			found = true;
			break;
		}
	}
	( (tAccessPointer_005ab93f&)distances ).fn_005ab96a();

	float offset = ( (fn_005c478f_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c4d4f();
	float status = !found ? 1.0f : offset - ( (tEmpireEconomicStatus*)base )->fn_005b681f();

	for( int i = 0; i < count; i++ )
	{
		int range = ( (fn_005c478f_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c4e1c();
		int second = rand() % range - range / 2 + range;
		int first;
		switch( rand() % 6 )
		{
		case 0:
			first = 0;
			break;
		case 1:
			first = 1;
			break;
		case 2:
			first = 2;
			break;
		case 3:
		case 4:
			first = 3;
			break;
		case 5:
			first = 4;
			break;
		default:
			first = 3;
			break;
		}

		tHexPoint point = ( (tMapCtlrS*)field_44 )->fn_005bb183( value );

		// The original never uses these three results.
		float unusedLow = ( (fn_005c478f_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c4dca();
		float unusedHigh = ( (fn_005c478f_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c4df3();
		int unusedRoll = rand();

		int battleValue = ( (fn_005c478f_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c4d2f();
		float low = ( (fn_005c478f_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c4d78();
		float high = ( (fn_005c478f_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c4da1();
		int minValue = battleValue * low * status;
		int maxValue = battleValue * high * status;

		int roll = 0;
		for( int j = 0; j < 3; j++ )
			roll += rand() % 6;
		float curve = roll;
		curve = curve * curve * ( 1.0 / 18.0 );
		int shipValue = ( maxValue - minValue ) * curve + minValue;

		int minClass = 2;
		int maxClass = 12;
		if( value == 17 )
		{
			minClass = 17;
			maxClass = 17;
		}
		tShipStrength ship( (eClassTypes)minClass, (eClassTypes)maxClass, minValue, shipValue );
		std::vector<tShipStrength> ships;
		( (fn_00463046_owner*)&ships )->fn_00463046( (int)&ship );
		tStrength strength( ships );

		tAICharacterParameters character( value, point, first, second, strength, ( (std::vector<tAICharacterParameters>&)field_78 ).size() + 100, 0, false, false );
		( (std::vector<tAICharacterParameters>&)field_78 ).push_back( character );
	}
}

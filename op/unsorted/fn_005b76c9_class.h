//	unsorted/fn_005b76c9_class.h
//
//	The functions of this class are in unsorted/fn_005B7000.cpp and unsorted/fn_005B8000.cpp.

#if !defined( fn_005b76c9_class_h )
#define fn_005b76c9_class_h

#include <string>
#include <vector>
#include "Common/BaseTypes.h"
#include "Common/Database/DatabaseID.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/Optex.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tMetaMapHex.h"

class tDataFactory;
class fn_005430ad_owner;

// HYPOTHESIS: a reference-counted object with its tRefCount at +0xc; what comes before is unknown.
class fn_005b76c9_base
{
public:
	virtual void vfunction0();
	int	m_04;
	int	m_08;
};

class fn_005b76c9_ref : public fn_005b76c9_base, public tRefCount
{
};

// HYPOTHESIS: the object at +0xa8; only slot 7, returning a counted pointer, is known.
class fn_005b76c9_source
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual tSmartPtr< fn_005b76c9_ref > vfunction7();
};

// HYPOTHESIS: the object at +0x5ec; only slot 1 and its four arguments are known.
class fn_005b76c9_timer
{
public:
	virtual void vfunction0();
	virtual void vfunction1( int32 a, int32 b, void* c, int32 d );
};

// HYPOTHESIS: what 0x005bbd62 returns; 0x005b8a41 writes these four members, the first from a
// character's identifier. What the two numbers mean is not known.
struct fn_005bbd62_value
{
	nDatabase::tID	m_00;
	tHexPoint	m_10;
	int32		m_24;
	int32		m_28;
};

class fn_005bbd62_owner
{
public:
	fn_005bbd62_value& fn_005bbd62( const nDatabase::tID& id );
};

// HYPOTHESIS: the object the map initialize procedure calls 0x005b76c9 on at the end of its slot
// 4 override; not recovered. The other members here are taken to be its: same optex at +0x18.
class fn_005b76c9_class
{
public:
	void fn_005b75d2( int32 a, int32 b );
	void fn_005b75fa( const std::vector< tMetaMapHex >& hexes );
	void fn_005b76c9();
	bool fn_005b78d6( std::string name );
	bool fn_005b793a();
	// HYPOTHESIS: 0x005b793a calls these six in turn with its tDataFactory and uses no result.
	bool fn_005b7a22( tDataFactory* data );
	bool fn_005b7ada( tDataFactory* data );
	bool fn_005b7c89( tDataFactory* data );
	bool fn_005b8060( tDataFactory* data );
	bool fn_005b8351( tDataFactory* data );
	void fn_005b8538( tDataFactory* data );
	void fn_005b89d8( nDatabase::tID id, int32 x, int32 y );
	void fn_005b8a41( fn_005430ad_owner& character, bool param_2 );
	// HYPOTHESIS: takes the number 0x005434a3 returns and gives back a point by value.
	tHexPoint fn_005b8bb0( int param_1 );

	char				pad00[0x18];
	tOptex				m_18;
	bool				m_2c;
	std::vector< tMetaMapHex >	m_30;
	int32				m_40;
	int32				m_44;
	std::string			m_48;
	// HYPOTHESIS: 25 numbers each, -1 where no map hex has the number (0x005b75fa).
	std::vector< int32 >	m_58;
	std::vector< int32 >	m_68;
	// HYPOTHESIS: a flag for each entry of the map file's "Terrain" section (0x005b7c89).
	std::vector< int32 >	m_78;
	// HYPOTHESIS: a flag for each entry of the map file's "Planets" section (0x005b8060).
	std::vector< int32 >	m_88;
	// HYPOTHESIS: a flag for each entry of the map file's "Bases" section (0x005b8351).
	std::vector< int32 >	m_98;
	fn_005b76c9_source*	m_a8;
	fn_005bbd62_owner	m_ac;
	char				pad_ac[0x5ec - 0xad];
	fn_005b76c9_timer*	m_5ec;
	void*				m_5f0;
};

#endif

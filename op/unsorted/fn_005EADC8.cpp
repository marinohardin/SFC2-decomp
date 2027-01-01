// Unit:      unsorted/fn_005EADC8.cpp
// Functions: 0x005eadc8 to 0x005eaf85, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "unsorted/tMetaMapControl.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tGauge.h"
#include "unsorted/tVisObject.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/fn_005e1cfb_owner.h"
#include "unsorted/fn_005eb438_owner.h"
#include "unsorted/tAnimatingSprite.h"

// HYPOTHESIS: a std::string at 0x00c391e8 holding the name of the arrow's control; 0x005eae34
// and 0x005eae4a pass it on.
#include "unsorted/g_00c391e8_Owner.h"

// Erases all the sprites.
// MATCH-ONLY: the casts reach the erase under the name it is claimed with.
// FUNCTION: STARFLEETOP 0x005eadcd
void tMovementArrow::fn_005eadcd()
{
	( (fn_005eb438_owner&)field_4 ).fn_005eb449( (fn_005eb4a0_elem*)field_4.begin(), (fn_005eb4a0_elem*)field_4.end() );
}

// HYPOTHESIS: the number at +0x14 indexes 56-byte records at +0x4, each drawn from as a
// fn_005e1cfb_owner.
// FUNCTION: STARFLEETOP 0x005eaddc
c_tScrollBar_FieldA8 *tMovementArrow::fn_005eaddc()
{
	unsigned int index = ( (fn_005e89fd_layout*) this )->fn_005e8f25();
	if( index < field_4.size() )
		return (c_tScrollBar_FieldA8*) ( (fn_005e1cfb_owner*) &field_4[ index ] )->fn_005e1d92();
	return 0;
}

// FUNCTION: STARFLEETOP 0x005eae11
bool tMovementArrow::fn_005eae11()
{
	fn_005eae7e();
	if( (unsigned long)field_54->GetCurrentSystemTime() <= (unsigned long)field_48 && !field_51 )
		return true;
	return false;
}

// FUNCTION: STARFLEETOP 0x005eae34
void tMovementArrow::fn_005eae34()
{
	fn_004d3331( g_00c391e8_Owner::g_00c391e8.c_str() );
}

// FUNCTION: STARFLEETOP 0x005eae4a
void tMovementArrow::fn_005eae4a()
{
	fn_004d3340( g_00c391e8_Owner::g_00c391e8.c_str() );
}

#include "unsorted/fn_005eae60_owner.h"
// The class is in unsorted/fn_005eae60_owner.h; empty lines keep the line numbers.








// FUNCTION: STARFLEETOP 0x005eae60
void fn_005eae60_owner::fn_005eae60(int a1)
{
	m_14 = a1;
}

#include "unsorted/fn_005eae6a_owner.h"
// The class is in unsorted/fn_005eae6a_owner.h; empty lines keep the line numbers.








// FUNCTION: STARFLEETOP 0x005eae6a
int * fn_005eae6a_owner::fn_005eae6a()
{
	return &m_2c;
}

// HYPOTHESIS: the point at +0x40, the first bytes of field_40.
// FUNCTION: STARFLEETOP 0x005eae6e
const tPoint &tMovementArrow::fn_005eae6e()
{
	return *(const tPoint *)field_40;
}

// FUNCTION: STARFLEETOP 0x005eae72
void tMovementArrow::fn_005eae72( const tPoint &point )
{
	*(tPoint *)field_40 = point;
}

// HYPOTHESIS: the owner is unnamed; the object at +0x58 has a child list whose first tGauge is
// returned.
class fn_005eaf58_owner
{
public:
	tGauge *fn_005eaf58();

	char		pad00[0x58];
	tObjBase	*field_58;
};

// FUNCTION: STARFLEETOP 0x005eae7e
void tMovementArrow::fn_005eae7e()
{
	if( field_50 )
	{
		fn_005eaefb();
		field_50 = 0;
	}
	int now = field_54->GetCurrentSystemTime();
	field_4c += now - field_60;
	field_60 = now;
	field_5c->vfunction41( (float)(int)( (unsigned long)field_4c * 100.0f / (unsigned long)field_44 ) );
	field_5c->vfunction42();
}

// FUNCTION: STARFLEETOP 0x005eaefb
void tMovementArrow::fn_005eaefb()
{
	field_5c = ( (fn_005eaf58_owner*)this )->fn_005eaf58();
	field_5c->fn_004c4162( 0.0f );
	field_5c->fn_004c40f4( 100.0f );
	field_5c->vfunction41( 0.0f );
	field_5c->vfunction42();
	fn_004d3331( g_00c391e8_Owner::g_00c391e8.c_str() );
}

// FUNCTION: STARFLEETOP 0x005eaf58
tGauge *fn_005eaf58_owner::fn_005eaf58()
{
	tObjBase *pParent = field_58;
	tGauge *pGauge = 0;
	tObjBase *pChild = pParent->field_24;
	while (pChild && !pGauge) {
		pGauge = dynamic_cast<tGauge *>(pChild);
		pChild = pChild->field_04;
	}
	return pGauge;
}

// Loads the arrow's six animations, five images each, and starts them.
// MATCH-ONLY: the casts reach the sprite's members and the vector's push_back under the names they
// are claimed with.
// FUNCTION: STARFLEETOP 0x005eaf85
void tMovementArrow::fn_005eaf85()
{
	tAnimatingSprite sprite0;
	( (fn_005e1cfb_owner&)sprite0 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow0", 0 ) );
	( (fn_005e1cfb_owner&)sprite0 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow0", 1 ) );
	( (fn_005e1cfb_owner&)sprite0 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow0", 2 ) );
	( (fn_005e1cfb_owner&)sprite0 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow0", 3 ) );
	( (fn_005e1cfb_owner&)sprite0 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow0", 4 ) );
	( (fn_005eb438_owner&)field_4 ).fn_005eb438( (int)&sprite0 );

	tAnimatingSprite sprite1;
	( (fn_005e1cfb_owner&)sprite1 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow1", 0 ) );
	( (fn_005e1cfb_owner&)sprite1 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow1", 1 ) );
	( (fn_005e1cfb_owner&)sprite1 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow1", 2 ) );
	( (fn_005e1cfb_owner&)sprite1 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow1", 3 ) );
	( (fn_005e1cfb_owner&)sprite1 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow1", 4 ) );
	( (fn_005eb438_owner&)field_4 ).fn_005eb438( (int)&sprite1 );

	tAnimatingSprite sprite2;
	( (fn_005e1cfb_owner&)sprite2 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow2", 0 ) );
	( (fn_005e1cfb_owner&)sprite2 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow2", 1 ) );
	( (fn_005e1cfb_owner&)sprite2 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow2", 2 ) );
	( (fn_005e1cfb_owner&)sprite2 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow2", 3 ) );
	( (fn_005e1cfb_owner&)sprite2 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow2", 4 ) );
	( (fn_005eb438_owner&)field_4 ).fn_005eb438( (int)&sprite2 );

	tAnimatingSprite sprite3;
	( (fn_005e1cfb_owner&)sprite3 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow3", 0 ) );
	( (fn_005e1cfb_owner&)sprite3 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow3", 1 ) );
	( (fn_005e1cfb_owner&)sprite3 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow3", 2 ) );
	( (fn_005e1cfb_owner&)sprite3 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow3", 3 ) );
	( (fn_005e1cfb_owner&)sprite3 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow3", 4 ) );
	( (fn_005eb438_owner&)field_4 ).fn_005eb438( (int)&sprite3 );

	tAnimatingSprite sprite4;
	( (fn_005e1cfb_owner&)sprite4 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow4", 0 ) );
	( (fn_005e1cfb_owner&)sprite4 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow4", 1 ) );
	( (fn_005e1cfb_owner&)sprite4 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow4", 2 ) );
	( (fn_005e1cfb_owner&)sprite4 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow4", 3 ) );
	( (fn_005e1cfb_owner&)sprite4 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow4", 4 ) );
	( (fn_005eb438_owner&)field_4 ).fn_005eb438( (int)&sprite4 );

	tAnimatingSprite sprite5;
	( (fn_005e1cfb_owner&)sprite5 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow5", 0 ) );
	( (fn_005e1cfb_owner&)sprite5 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow5", 1 ) );
	( (fn_005e1cfb_owner&)sprite5 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow5", 2 ) );
	( (fn_005e1cfb_owner&)sprite5 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow5", 3 ) );
	( (fn_005e1cfb_owner&)sprite5 ).fn_005e1d82( (long)fn_005eb34a( "map_arrow5", 4 ) );
	( (fn_005eb438_owner&)field_4 ).fn_005eb438( (int)&sprite5 );

	for( std::vector<nDatabase::tDatabaseObjectUpdate>::iterator it = field_4.begin(); it != field_4.end(); ++it )
		( (fn_005e1cfb_owner*)it )->fn_005e1dc8();
}

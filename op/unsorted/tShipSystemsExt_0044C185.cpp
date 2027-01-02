// Functions with no unit or class evidence on page 0x0044c000; original file unknown.

#include <stdlib.h>
#include <string.h>

#include "Tiger/tvectormath.h"

// HYPOTHESIS: the callees below have no recovered class; declared by address.
class fn_0044c185_trait;
class fn_0044c185_object;

// HYPOTHESIS: a point and a direction, filled together by FUN_0044c276.
struct fn_0044c185_frame
{
	tPoint3 pos;
	tPoint3 dir;
};

extern void * FUN_0040fe6c(const char * name);
extern float frand();

extern float g_00797280;
extern float g_0079de70;

class fn_0044c185_trait
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4(int mode, fn_0044c185_frame * frame, float * scale);
};

// HYPOTHESIS: a named point set; slot 10 looks a point up by label.
class fn_0044c276_points
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual char vfunction10(tPoint3 * point, const char * label);
};

class fn_0044c185_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual float vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18(fn_0044c185_trait * trait);

	fn_0044c276_points * FUN_004b94dc();
};

char FUN_0044c276(tPoint3 * point, fn_0044c185_object * object, const char * name);

// FUNCTION: STARFLEETOP 0x0044c185
void FUN_0044c185(fn_0044c185_object * object)
{
	fn_0044c185_trait * trait = (fn_0044c185_trait *)FUN_0040fe6c("tETrait_PlasmaVent");
	if (trait != 0)
	{
		float scale = object->vfunction13() * g_00797280;
		fn_0044c185_frame frame;
		if (FUN_0044c276(&frame.pos, object, "HardPoint"))
		{
			frame.dir -= frame.pos;
			frame.dir.mNormalize();
			frame.dir = frame.dir * g_0079de70;
		}
		else
		{
			frame.pos = tPoint3(frand() * scale, frand() * scale, frand() * scale);
			frame.dir = frame.pos;
			frame.dir.mNormalize();
			frame.dir = frame.dir * g_0079de70;
		}
		trait->vfunction4(1, &frame, &scale);
		object->vfunction18(trait);
	}
}

// FUNCTION: STARFLEETOP 0x0044c276
char FUN_0044c276(tPoint3 * point, fn_0044c185_object * object, const char * name)
{
	fn_0044c276_points * points = object->FUN_004b94dc();
	if (points == 0)
	{
		return -1;
	}
	char label[80];
	strcpy(label, name);
	char * digits = label + strlen(label);
	int start = rand() % 20;
	tPoint3 * next = point;
	int found = 0;
	int index = start;
	do
	{
		_itoa(index, digits, 10);
		if (points->vfunction10(next, label))
		{
			found++;
			next++;
			if (found >= 2)
			{
				return 1;
			}
		}
		index++;
		if (index >= 20)
		{
			index = 0;
		}
	}
	while (index != start);
	return 0;
}

// FUNCTION: STARFLEETOP 0x0044c308
void FUN_0044c308(fn_0044c185_object * object)
{
	fn_0044c185_frame frame;
	if (FUN_0044c276(&frame.pos, object, "HardPoint"))
	{
		fn_0044c185_trait * trait = (fn_0044c185_trait *)FUN_0040fe6c("tETrait_ElectricSpark");
		if (trait != 0)
		{
			float scale = 1.0f;
			trait->vfunction4(1, &frame, &scale);
			object->vfunction18(trait);
		}
	}
}

#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/fn_0090be9c_type.h"

extern double g_0079de48;
extern float g_0079de40;
extern double g_00799f68;
extern double g_0079a148;

#include "unsorted/tShipSystemsExt.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: the records m584 + 0x48 points at and vfunction85 returns, as far as the function
// below reads them; vfunction59 to vfunction63 return the first five members.
class fn_0044c35d_group
{
public:
	char pad00[0x58];
	tRepairableShipSystem * field_58;
	tRepairableShipSystem * field_5c;
	tRepairableShipSystem * field_60;
	tRepairableShipSystem * field_64;
	tRepairableShipSystem * field_68;
	char pad6c[0x80 - 0x6c];
	tRepairableShipSystem * field_80;
	tRepairableShipSystem * field_84;
};

// FUNCTION: STARFLEETOP 0x0044c35d
char tShipSystemsExt::fn_0044c35d( int param_1, short param_2, char param_3 )
{
	char result = 0;
	if (param_1 == 0x4d)
	{
		float scaled;
		if ((scaled = (float)((double)param_2 * g_0079de48)) < g_0079de40)
		{
			if (vfunction60() && ((tRepairableShipSystem *)vfunction60())->vfunction10() > 2)
			{
				((tRepairableShipSystem *)vfunction60())->vfunction53(param_3);
				result = 1;
			}
			else if (vfunction61() && ((tRepairableShipSystem *)vfunction61())->vfunction10() > 2)
			{
				((tRepairableShipSystem *)vfunction61())->vfunction53(param_3);
				result = 1;
			}
			else if (vfunction59() && ((tRepairableShipSystem *)vfunction59())->vfunction10() > 2)
			{
				((tRepairableShipSystem *)vfunction59())->vfunction53(param_3);
				result = 1;
			}
		}
		else
		{
			if (vfunction59() && ((tRepairableShipSystem *)vfunction59())->vfunction10() > 2)
			{
				((tRepairableShipSystem *)vfunction59())->vfunction53(param_3);
				static tObject_0040ce21 marker("Boing!");
				result = 1;
			}
			else
			{
				// MATCH-ONLY: one shared result and the jump past it, here and for 0x50 below; with
				// a result per branch the compiler keeps other copies of the merged tails.
				if (vfunction61() && ((tRepairableShipSystem *)vfunction61())->vfunction10() > 2)
					((tRepairableShipSystem *)vfunction61())->vfunction53(param_3);
				else if (vfunction60() && ((tRepairableShipSystem *)vfunction60())->vfunction10() > 2)
					((tRepairableShipSystem *)vfunction60())->vfunction53(param_3);
				else
					goto done;
				result = 1;
			}
		}
	}
	else if (param_1 == 0x4a)
	{
		fn_0090be9c_type * first = g_0090be9c;
		int high = (int)((double)first->vfunction7() * g_00799f68 / (double)first->field_20);
		fn_0090be9c_type * second = g_0090be9c;
		int low = (int)((double)second->vfunction7() * g_0079a148 / (double)second->field_20);
		int roll = high - low + 2;
		if (roll >= 4 && roll <= 6)
			result = fn_0044d8fe(param_3);
		else if (roll >= 8 && roll <= 10)
			result = fn_0044dd86(param_3);
		else
			result = fn_0044d50b(param_2, param_3);
	}
	else if (param_1 == 0x52)
	{
		fn_0044c35d_group * group = *(fn_0044c35d_group **)(m584 + 0x48);
		if (group)
		{
			tRepairableShipSystem * system = group->field_58;
			if (system && system->vfunction10() > 2)
			{
				system->vfunction53(param_3);
				result = 1;
			}
		}
	}
	else if (param_1 == 0x53)
	{
		fn_0044c35d_group * group = *(fn_0044c35d_group **)(m584 + 0x48);
		if (group)
		{
			tRepairableShipSystem * system = group->field_5c;
			if (system && system->vfunction10() > 2)
			{
				system->vfunction53(param_3);
				result = 1;
			}
		}
	}
	else if (param_1 == 0x54)
	{
		fn_0044c35d_group * group = *(fn_0044c35d_group **)(m584 + 0x48);
		if (group)
		{
			tRepairableShipSystem * system = group->field_60;
			if (system && system->vfunction10() > 2)
			{
				system->vfunction53(param_3);
				result = 1;
			}
		}
	}
	else if (param_1 == 0x56)
	{
		fn_0044c35d_group * group = *(fn_0044c35d_group **)(m584 + 0x48);
		if (group)
		{
			tRepairableShipSystem * system = group->field_64;
			if (system && system->vfunction56() > 0)
			{
				system->vfunction53(param_3);
				result = 1;
			}
		}
	}
	else if (param_1 == 0x55)
	{
		fn_0044c35d_group * group = *(fn_0044c35d_group **)(m584 + 0x48);
		if (group)
		{
			tRepairableShipSystem * system = group->field_68;
			if (system && system->vfunction56() > 0)
			{
				system->vfunction53(param_3);
				result = 1;
			}
		}
	}
	else if (param_1 == 0x57)
	{
		tRepairableShipSystem * system = (tRepairableShipSystem *)vfunction64();
		if (system && system->vfunction56() > 0)
		{
			system->vfunction53(param_3);
			result = 1;
		}
	}
	else if (param_1 == 0x58)
	{
		tRepairableShipSystem * system = (tRepairableShipSystem *)vfunction64();
		if (system && system->vfunction56() > 0)
		{
			system->vfunction53(param_3);
			result = 1;
		}
	}
	else if (param_1 == 0x59)
	{
		tRepairableShipSystem * system = (tRepairableShipSystem *)vfunction64();
		if (system && system->vfunction56() > 0)
		{
			system->vfunction53(param_3);
			result = 1;
		}
	}
	else if (param_1 == 0x5f)
	{
		tRepairableShipSystem * system = (tRepairableShipSystem *)vfunction64();
		if (system && system->vfunction56() > 0)
		{
			system->vfunction53(param_3);
			result = 1;
		}
	}
	else if (param_1 == 0x60)
	{
		tRepairableShipSystem * system = (tRepairableShipSystem *)vfunction76();
		if (system && system->vfunction56() > 0 && !system->vfunction97())
		{
			system->vfunction53(param_3);
			result = 1;
		}
	}
	else if (param_1 == 0x5a)
	{
		fn_0044c35d_group * group = (fn_0044c35d_group *)vfunction85();
		if (group)
		{
			tRepairableShipSystem * system = group->field_80;
			if (system && system->vfunction56() > 0 && !system->vfunction97())
			{
				system->vfunction53(param_3);
				result = 1;
			}
		}
	}
	else if (param_1 == 0x5b)
	{
		fn_0044c35d_group * group = (fn_0044c35d_group *)vfunction85();
		if (group)
		{
			tRepairableShipSystem * system = group->field_84;
			if (system && system->vfunction56() > 0 && !system->vfunction97())
			{
				system->vfunction53(param_3);
				result = 1;
			}
		}
	}
	else if (param_1 == 0x5c)
	{
		tRepairableShipSystem * system = (tRepairableShipSystem *)vfunction70();
		if (system && system->vfunction56() > 0 && !system->vfunction97())
		{
			system->vfunction53(param_3);
			result = 1;
		}
	}
	else if (param_1 == 0x4f)
	{
		tRepairableShipSystem * system = (tRepairableShipSystem *)vfunction73();
		if (system && system->vfunction56() > 0)
		{
			system->vfunction53(param_3);
			result = 1;
		}
		else
		{
			system = (tRepairableShipSystem *)vfunction75();
			if (system && system->vfunction56() > 0)
			{
				system->vfunction53(param_3);
				result = 1;
			}
			else
			{
				system = (tRepairableShipSystem *)vfunction100();
				if (system && system->vfunction56() > 0)
				{
					system->vfunction53(param_3);
					result = 1;
				}
				else
				{
					system = (tRepairableShipSystem *)vfunction72();
					if (system && system->vfunction56() > 0)
					{
						system->vfunction53(param_3);
						result = 1;
					}
				}
			}
		}
	}
	else if (param_1 == 0x50)
	{
		// MATCH-ONLY: as for 0x4d above.
		tRepairableShipSystem * system = (tRepairableShipSystem *)vfunction75();
		if (system && system->vfunction56() > 0)
			system->vfunction53(param_3);
		else
		{
			system = (tRepairableShipSystem *)vfunction100();
			if (system && system->vfunction56() > 0)
				system->vfunction53(param_3);
			else
			{
				system = (tRepairableShipSystem *)vfunction72();
				if (system && system->vfunction56() > 0)
					system->vfunction53(param_3);
				else
					goto done;
			}
		}
		result = 1;
	}
	else if (param_1 == 0x51)
	{
		tRepairableShipSystem * system = (tRepairableShipSystem *)vfunction74();
		if (system && system->vfunction56() > 0)
		{
			system->vfunction53(param_3);
			result = 1;
			static tObject_0040ce21 marker("Plink!");
		}
		else
		{
			system = (tRepairableShipSystem *)vfunction75();
			if (system && system->vfunction56() > 0)
			{
				system->vfunction53(param_3);
				result = 1;
			}
			else
			{
				system = (tRepairableShipSystem *)vfunction100();
				if (system && system->vfunction56() > 0)
				{
					system->vfunction53(param_3);
					result = 1;
				}
				else
				{
					system = (tRepairableShipSystem *)vfunction72();
					if (system && system->vfunction56() > 0)
					{
						system->vfunction53(param_3);
						result = 1;
					}
				}
			}
		}
	}
	else if (param_1 == 0x5d)
	{
		tRepairableShipSystem * system = (tRepairableShipSystem *)vfunction71();
		if (system && system->vfunction56() > 0)
		{
			system->vfunction53(param_3);
			result = 1;
		}
	}
	else if (param_1 == 0x5e)
	{
		tRepairableShipSystem * system = (tRepairableShipSystem *)vfunction72();
		if (system && system->vfunction56() > 0)
		{
			system->vfunction53(param_3);
			result = 1;
		}
	}
	else if (param_1 == 0xc)
	{
		tRepairableShipSystem * system = (tRepairableShipSystem *)vfunction93();
		if (system && system->vfunction56() > 0)
		{
			system->vfunction53(param_3);
			result = 1;
		}
		else
		{
			system = (tRepairableShipSystem *)vfunction87();
			if (system && system->vfunction56() > 0)
			{
				if (((tEntityShip *)m6ac)->field_870 != 0x18 && ((tEntityShip *)m6ac)->field_870 != 0x1a)
				{
					system->vfunction53(param_3);
					result = 1;
					if (((tEntityShip *)m6ac)->fn_00414f41() < 10)
						system->vfunction53(param_3 * 4);
				}
			}
		}
	}
	else
	{
		if (param_1 >= 0 && param_1 < 0x4a)
		{
			if (((tRepairableShipSystem **)m584)[param_1] && ((tRepairableShipSystem **)m584)[param_1]->vfunction56() > 0)
			{
				((tRepairableShipSystem **)m584)[param_1]->vfunction53(param_3);
				result = 1;
			}
		}
		if (param_1 == 0x4e)
			result = fn_0044d50b(param_2, param_3);
		else if (param_1 == 0x4c)
			result = fn_0044d8fe(param_3);
		else if (param_1 == 0x4b)
			result = fn_0044dd86(param_3);
	}
done:
	return result;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0044c94f _$E16

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0044c950 _$E15

// FUNCTION: STARFLEETOP 0x0044c951
tIndividualShipSystemList* tShipSystemsExt::vfunction171()
{
	static fn_0040ce21_type marker("Ask Beck!");
	return &m04;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0044c983 _$E18

// HYPOTHESIS: the block at m584 is a table of 0x4a dwords indexed by slot.
// FUNCTION: STARFLEETOP 0x0044c984
int tShipSystemsExt::vfunction149( int param_1 )
{
	if ( param_1 < 0 || param_1 >= 0x4a )
		return 0;
	return ( (int*)m584 )[param_1];
}

// HYPOTHESIS: the same table as vfunction149, read only for slots 0x31..0x48.
// FUNCTION: STARFLEETOP 0x0044c99f
int tShipSystemsExt::vfunction148( int param_1 )
{
	if ( param_1 < 0x31 || param_1 >= 0x49 )
		return 0;
	return ( (int*)m584 )[param_1];
}

// FUNCTION: STARFLEETOP 0x0044c9bb
float tShipSystemsExt::vfunction124()
{
	float total = 0.0f;
	for ( int i = 0x3b; i < 0x49; i++ )
	{
		tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ( (tIndividualShipSystem**)m584 )[i] );
		if ( weapon )
		{
			if ( weapon->vfunction64() == true )
			{
				if ( weapon->vfunction27() == true )
				{
					total += weapon->vfunction68() * weapon->vfunction106();
				}
			}
		}
	}
	return total;
}

// HYPOTHESIS: slots 0x31..0x48 of the table at m584 (vfunction148's range) hold weapons; the
// original reads them without a cast check.
// FUNCTION: STARFLEETOP 0x0044ca3f
float tShipSystemsExt::vfunction125()
{
	float total = 0.0f;
	for ( int i = 0x31; i < 0x49; i++ )
	{
		tBaseWeapon* weapon = ( (tBaseWeapon**)m584 )[i];
		if ( weapon )
		{
			if ( weapon->vfunction64() == true )
			{
				if ( weapon->vfunction27() == true )
				{
					if ( weapon->vfunction134() == false )
					{
						total += weapon->vfunction68() * weapon->vfunction106();
					}
				}
			}
		}
	}
	return total;
}

// FUNCTION: STARFLEETOP 0x0044cab9
float tShipSystemsExt::vfunction138()
{
	float total = 0.0f;
	for ( int i = 0x31; i < 0x49; i++ )
	{
		tBaseWeapon* weapon = ( (tBaseWeapon**)m584 )[i];
		if ( weapon )
		{
			if ( weapon->vfunction64() == true )
			{
				if ( weapon->vfunction28() == true )
				{
					total += weapon->vfunction68() * weapon->vfunction106();
				}
			}
		}
	}
	return total;
}

// FUNCTION: STARFLEETOP 0x0044cb25
int tShipSystemsExt::vfunction139()
{
	int count = 0;
	for ( int i = 0x31; i < 0x49; i++ )
	{
		tBaseWeapon* weapon = ( (tBaseWeapon**)m584 )[i];
		if ( weapon )
		{
			if ( weapon->vfunction64() == true )
			{
				if ( weapon->vfunction28() == true )
				{
					count += weapon->vfunction106();
				}
			}
		}
	}
	return count;
}

#include "unsorted/tESG2.h"

// FUNCTION: STARFLEETOP 0x0044cb6f
int tShipSystemsExt::vfunction140()
{
	int count = 0;
	for ( int i = 0x31; i < 0x49; i++ )
	{
		tBaseWeapon* weapon = ( (tBaseWeapon**)m584 )[i];
		if ( weapon )
		{
			if ( weapon->vfunction64() == true )
			{
				if ( weapon->vfunction28() == true )
				{
					weapon->vfunction106();
					tESG2* esg = dynamic_cast<tESG2*>( weapon );
					if ( esg )
					{
						count += esg->fn_004dd414();
					}
				}
			}
		}
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x0044cbd8
float tShipSystemsExt::vfunction113()
{
	return m6c8;
}

// FUNCTION: STARFLEETOP 0x0044cbdf
void tShipSystemsExt::vfunction114( float param_1 )
{
	tMinMaxFloat* value = &m6c8;
	value->vfunction3( param_1 );
}

// FUNCTION: STARFLEETOP 0x0044cbf9
tMinMaxFloat* tShipSystemsExt::vfunction126()
{
	return &m6f4;
}

// FUNCTION: STARFLEETOP 0x0044cc00
void tShipSystemsExt::vfunction127( float param_1 )
{
	tMinMaxFloat* value = &m6f4;
	value->vfunction3( param_1 );
}

// FUNCTION: STARFLEETOP 0x0044cc1a
void tShipSystemsExt::vfunction154( int param_1 )
{
	// HYPOTHESIS: the constructor clears +0x9a4..+0x9af as one block; this is its first int.
	m9a4[0] += param_1;
}

// FUNCTION: STARFLEETOP 0x0044cc27
void tShipSystemsExt::vfunction153()
{
	// HYPOTHESIS: m9a4 holds a three-entry history that shifts when m944 changes.
	if ( m948 != m944 )
	{
		m948 = m944;
		m9a4[2] = m9a4[1];
		m9a4[1] = m9a4[0];
		m9a4[0] = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0044cc5d
void tShipSystemsExt::vfunction115( float param_1 )
{
	// HYPOTHESIS: m6f0 caps m6ec.
	m6ec += param_1;
	if ( m6ec > m6f0 )
	{
		m6ec = m6f0;
	}
}

// FUNCTION: STARFLEETOP 0x0044cc85
void tShipSystemsExt::vfunction116( float param_1 )
{
	m6ec -= param_1;
	if ( m6ec < 0.0f )
	{
		m6ec = 0.0f;
	}
}

// FUNCTION: STARFLEETOP 0x0044ccab
void tShipSystemsExt::vfunction117( float param_1 )
{
	m6ec = param_1;
	if ( param_1 > m6f0 )
	{
		m6ec = m6f0;
	}
	if ( m6ec < 0.0f )
	{
		m6ec = 0.0f;
	}
}

// FUNCTION: STARFLEETOP 0x0044cce6
float tShipSystemsExt::vfunction118()
{
	return m6ec;
}

// HYPOTHESIS: +0x648 holds 24 system pointers; m6f0 becomes the sum over the active ones of
// slot 10 times slot 67.
// FUNCTION: STARFLEETOP 0x0044cced
void tShipSystemsExt::vfunction119()
{
	m6f0 = 0.0f;
	for ( int i = 0; i < 24; i++ )
	{
		tIndividualShipSystem* system = ( (tIndividualShipSystem**)( m584 + 0xc4 ) )[i];
		if ( system != 0 )
		{
			if ( system->vfunction27() == true )
			{
				m6f0 += system->vfunction11() * system->vfunction68();
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x0044cd53
float tShipSystemsExt::vfunction120()
{
	return m6f0;
}

// FUNCTION: STARFLEETOP 0x0044cd5a
void tShipSystemsExt::vfunction128( float param_1 )
{
	tMinMaxFloat* value = &m718;
	value->vfunction3( param_1 + value->m18 );
}

// FUNCTION: STARFLEETOP 0x0044cd7a
void tShipSystemsExt::vfunction129( float param_1 )
{
	tMinMaxFloat* value = &m718;
	value->vfunction3( value->m18 - param_1 );
	if ( m718.m18 < 0.0f )
	{
		value->vfunction3( 0.0f );
	}
}

// MATCH-ONLY: vfunction130's upper limit, read through an inline and a view of the float at
// m6f0; the plain test loads the limit first and does not read it again for the call. The
// original has no body for either.
struct fn_0044cdbc_bound
{
	float value;
	float get() const { return value; }
};

static inline void fn_0044cdbc_limit( tMinMaxFloat* value, const tMinMaxFloat& current, const fn_0044cdbc_bound* maximum )
{
	if ( current > maximum->value )
	{
		value->vfunction3( maximum->get() );
	}
}

// FUNCTION: STARFLEETOP 0x0044cdbc
void tShipSystemsExt::vfunction130( float param_1 )
{
	tMinMaxFloat* value = &m718;
	value->vfunction3( param_1 );
	fn_0044cdbc_limit( value, m718, (const fn_0044cdbc_bound*)&m6f0 );
	// HYPOTHESIS: the exe tests m6ec here, not m718's value.
	if ( m6ec < 0.0f )
	{
		value->vfunction3( 0.0f );
	}
}

// FUNCTION: STARFLEETOP 0x0044ce1c
tMinMaxFloat* tShipSystemsExt::vfunction131()
{
	return &m718;
}

// FUNCTION: STARFLEETOP 0x0044ce23
float tShipSystemsExt::vfunction132()
{
	return m718;
}

// FUNCTION: STARFLEETOP 0x0044ce2a
void tShipSystemsExt::vfunction133()
{
	m73c = 0.0f;
	for ( int i = 0; i < 24; i++ )
	{
		tIndividualShipSystem* system = ( (tIndividualShipSystem**)( m584 + 0xc4 ) )[i];
		if ( system != 0 )
		{
			if ( system->vfunction28() == true )
			{
				m73c += system->vfunction11() * system->vfunction68();
			}
		}
	}
	m718.vfunction4( m73c );
}

// FUNCTION: STARFLEETOP 0x0044cea9
float tShipSystemsExt::vfunction134()
{
	return m73c;
}

// HYPOTHESIS: slot 85 returns a pointer to an object with a bool flag at +0x18c; its type is
// not recovered, so the flag is read through the int the slot is declared with.
// FUNCTION: STARFLEETOP 0x0044ceb0
bool tShipSystemsExt::vfunction43()
{
	int system = vfunction85();
	if ( system == 0 )
	{
		return false;
	}
	return *(bool*)( system + 0x18c );
}

#include "unsorted/tEntity.h"
#include "unsorted/tCloakSystem.h"
#include "unsorted/tSensorGroupSystem.h"

// HYPOTHESIS: the entity the ship's ID names; slot 31 asks whether it carries a cloak and
// slot 32 returns that cloak. tPhysicalEntity's shared declaration types neither slot.
class fn_0044cec6_entity
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual void vfunction19();
	virtual void vfunction20();
	virtual void vfunction21();
	virtual void vfunction22();
	virtual void vfunction23();
	virtual void vfunction24();
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
	virtual void vfunction28();
	virtual void vfunction29();
	virtual void vfunction30();
	virtual void vfunction31();
	virtual bool vfunction32();
	virtual tCloakSystem* vfunction33();
};

// HYPOTHESIS: a weapon range: the sensor group's (slot 85) unless the ship's entity carries
// a cloak, which then decides it; m6ac is the ship's entity.
// FUNCTION: STARFLEETOP 0x0044cec6
float tShipSystemsExt::vfunction109( float param_1, int param_2 )
{
	tSensorGroupSystem* sensors = (tSensorGroupSystem*)vfunction85();
	if ( sensors == 0 )
	{
		return param_1 + param_1 + 90.0;
	}
	fn_0044cec6_entity* entity = (fn_0044cec6_entity*)gObject_008e1060.fn_004249d3( ( (tEntity*)m6ac )->vfunction12() );
	if ( entity != 0 && entity->vfunction32() )
	{
		tCloakSystem* cloak = entity->vfunction33();
		return cloak->mDetermineCloakWeaponRange( param_1, param_2 );
	}
	return sensors->fn_0043e870( param_1, param_2 );
}

// FUNCTION: STARFLEETOP 0x0044cf43
float tShipSystemsExt::vfunction110( int param_1, int param_2 )
{
	tSensorGroupSystem* sensors = (tSensorGroupSystem*)vfunction85();
	if ( sensors == 0 )
	{
		return 0.0;
	}
	return sensors->fn_0043ed38( param_1, param_2 );
}

// FUNCTION: STARFLEETOP 0x0044cf69
void tShipSystemsExt::vfunction111( int param_1 )
{
	tSensorGroupSystem* sensors = (tSensorGroupSystem*)vfunction85();
	if ( sensors != 0 )
	{
		sensors->fn_0043eca6( param_1 );
	}
}

// FUNCTION: STARFLEETOP 0x0044cf83
int tShipSystemsExt::vfunction112( int param_1, int param_2 )
{
	tSensorGroupSystem* sensors = (tSensorGroupSystem*)vfunction85();
	if ( sensors != 0 )
	{
		return sensors->fn_0043f71b( param_1, param_2 );
	}
}

// FUNCTION: STARFLEETOP 0x0044cfa1
void tShipSystemsExt::vfunction39()
{
	vfunction174();
	vfunction173();
	vfunction177();
}

#include <stdio.h>

extern char g_0090b4c5;

// A member that does not use this: 0x0044b6cc loads its own this into ecx
// for both calls.
// FUNCTION: STARFLEETOP 0x0044cfc2
void tShipSystemsExt::FUN_0044cfc2( int param_1, int param_2, char param_3 )
{
	if( !g_0090b4c5 )
		return;

	FILE* file = fopen( "msDamage.txt", "a+" );
	if( !file )
		return;

	const char* name;
	switch( param_1 )
	{
	case 0x00: name = "kBridgeGroupHardPoint"; break;
	case 0x05: name = "kSensorGroupHardPoint"; break;
	case 0x08: name = "kHullGroupHardPoint"; break;
	case 0x0c: name = "kExcessDamageHardPoint"; break;
	case 0x0d: name = "kTransporterHardPoint"; break;
	case 0x0e: name = "kTractorHardPoint"; break;
	case 0x10: name = "kShuttleBayHardPoint"; break;
	case 0x11: name = "kFighterBayHardPoint"; break;
	case 0x12: name = "kEngineGroupHardPoint"; break;
	case 0x18: name = "kBatteryHardPoint"; break;
	case 0x19: name = "kLabHardPoint"; break;
	case 0x1a: name = "kBarracksHardPoint"; break;
	case 0x1b: name = "kCargoHardPoint"; break;
	case 0x1c: name = "kShieldGroupHardPoint"; break;
	case 0x23: name = "kArmorHardPoint"; break;
	case 0x24: name = "kCloakHardPoint"; break;
	case 0x25: name = "kDamageControlGroupHardPoint"; break;
	case 0x28: name = "kOfficerGroupHardPoint"; break;
	case 0x30: name = "kProbeHardPoint"; break;
	case 0x4a: name = "kAnyWeapon_ForDamageOnly "; break;
	case 0x4b: name = "kDrone_ForDamageOnly"; break;
	case 0x4c: name = "kHvyWpn_ForDamageOnly"; break;
	case 0x4d: name = "kAnyWarp_ForDamageOnly"; break;
	case 0x4e: name = "kPhaser_ForDamageOnly"; break;
	case 0x4f: name = "kForwardHull_ForDamageOnly"; break;
	case 0x50: name = "kCenterHull_ForDamageOnly"; break;
	case 0x51: name = "kAftHull_ForDamageOnly"; break;
	case 0x52: name = "kLeftWarp_ForDamageOnly"; break;
	case 0x53: name = "kRightWarp_ForDamageOnly"; break;
	case 0x54: name = "kCenterWarp_ForDamageOnly"; break;
	case 0x55: name = "kAPR_ForDamageOnly"; break;
	case 0x56: name = "kImpulse_ForDamageOnly"; break;
	case 0x57: name = "kBridge_ForDamageOnly"; break;
	case 0x58: name = "kFlagBridge_ForDamageOnly"; break;
	case 0x59: name = "kEmergencyBridge_ForDamageOnly"; break;
	case 0x5a: name = "kSensor_ForDamageOnly"; break;
	case 0x5b: name = "kScanner_ForDamageOnly"; break;
	case 0x5d: name = "kDamageControl_ForDamageOnly"; break;
	case 0x5f: name = "kAuxilliaryControl_ForDamageOnly"; break;
	case 0x60: name = "kTractor_ForDamageOnly"; break;
	default: name = "No System (Error)"; break;
	}

	fprintf( file, "System: %s, Die Roll:%d\n", name, param_2 + 2 );
	if( param_3 )
		fprintf( file, "Ship destroyed (You sank my BattleShip!)\n" );
	fclose( file );
}

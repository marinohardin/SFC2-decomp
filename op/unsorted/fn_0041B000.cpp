// Unit:      unsorted/fn_0041B000.cpp
// Functions: 0x0041b232 to 0x0041b528, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <locale>

#include "unsorted/fn_00406887_Base.h"
#include "unsorted/fn_00402b90_Obj.h"
#include <stdio.h>
#include <string.h>
#include "unsorted/tEntity_ShipPiece.h"
#include "unsorted/tETrait_ElectricSpark.h"

extern "C" int atexit(void (*func)(void));

extern fn_00402b90_Obj* g_008e0dc0;
void fn_0041b2a1();

// Defined in fn_00404000.cpp (0x00404ece).
template<> std::streambuf::int_type std::streambuf::sputc( char _C );

// The library's ostreambuf_iterator<char>::operator=. MATCH-ONLY: written as a specialization.
// FUNCTION: STARFLEETOP 0x0041b232
template<> inline std::ostreambuf_iterator<char, std::char_traits<char> >& std::ostreambuf_iterator<char, std::char_traits<char> >::operator=( char _X )
{
	if ( !_Sbuf || std::char_traits<char>::eq_int_type( std::char_traits<char>::eof(), _Sbuf->sputc( _X ) ) )
		_Failed = true;
	return *this;
}
// MATCH-ONLY: never called; taking its address makes this unit emit the operator above.
typedef std::ostreambuf_iterator<char, std::char_traits<char> > fn_0041b232_Iter;
typedef fn_0041b232_Iter& ( fn_0041b232_Iter::*fn_0041b232_Assignment )( char );
fn_0041b232_Assignment fn_emit_0041b232()
{
	return &fn_0041b232_Iter::operator=;
}

// HYPOTHESIS: the facet registration of 0x0040678d, for another library-owned facet.
// FUNCTION: STARFLEETOP 0x0041b253
fn_00402b90_Obj* fn_0041b253(fn_00402b90_Obj* p)
{
	std::_Lockit lock;
	g_008e0dc0 = p;
	p->fn_00402b90();
	atexit(fn_0041b2a1);
	return p;
}

// HYPOTHESIS: the release of the object at g_008e0dc0, as 0x0040696e.
// FUNCTION: STARFLEETOP 0x0041b2a1
void fn_0041b2a1()
{
	std::_Lockit lock;
	fn_00406887_Base* p = g_008e0dc0->fn_00402b3a();
	delete p;
	g_008e0dc0 = 0;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0041b33f
void fn_0041b33f()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0041b34b
void fn_0041b34b()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0041b357
void fn_0041b357()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0041b363
void fn_0041b363()
{
	atexit(fn_004bd431);
}

extern const float g_0079727c;
int fn_0040fe6c(const char *name);
// HYPOTHESIS: the callback the spark trait takes its matrix from; it is given the piece.
tMatrix *fn_0041b51e(void *aPiece);

// HYPOTHESIS: a global matrix at 0x008e0dc8; its name is not known.
// FUNCTION: STARFLEETOP 0x0041b374
tMatrix g_008e0dc8;

// HYPOTHESIS: a 0x1c-byte corner of a mesh; the first member is the number of its point.
struct tCorner_0041b386
{
	unsigned short	mPoint;
	char	m02[0x1a];
};

// HYPOTHESIS: a mesh of a visual's piece, by the two members used here.
struct tMesh_0041b386
{
	unsigned int	mCount;
	char	m04[0x14];
	tCorner_0041b386	*mCorners;
};

// HYPOTHESIS: gives the piece a spark between two named points of its visual or, when it lacks one
// of them, between the two points found farthest apart.
// FUNCTION: STARFLEETOP 0x0041b386
void tEntity_ShipPiece::fn_0041b386()
{
	tPoint3 ends[2];
	char name[40];
	sprintf(name, "Arc%da", field_0xa0);
	bool foundA = field_0x9c->vfunction10(&ends[0], name);
	name[strlen(name) - 1] = 'b';
	bool foundB = field_0x9c->vfunction10(&ends[1], name);
	if (!(foundA & foundB))
	{
		tMesh_0041b386 **meshes = 0;
		int unused = 0;
		unsigned int count = 0;
		tPoint3 *points = 0;
		float longest = 0.0f;
		tPoint3 *from = 0;
		tPoint3 *to = 0;
		if (field_0x9c->vfunction24(field_0xa0, &meshes, &count, &points, &unused))
		{
			for (unsigned int i = 0; i < count; i++)
			{
				tCorner_0041b386 *corners = meshes[i]->mCorners;
				unsigned int cornerCount = meshes[i]->mCount;
				tPoint3 *last = &points[corners[cornerCount - 1].mPoint];
				for (unsigned int j = 0; j < cornerCount; j++)
				{
					tPoint3 *point = &points[corners[j].mPoint];
					tPoint3 delta = *point - *last;
					float length = delta * delta;
					if (length > longest)
					{
						longest = length;
						from = point;
						to = last;
					}
				}
			}
			if (from)
			{
				ends[0] = *from;
				ends[1] = *to;
			}
		}
	}
	tETrait_ElectricSpark *trait = (tETrait_ElectricSpark *)fn_0040fe6c("tETrait_ElectricSpark");
	if (trait)
	{
		trait->vfunction5(1, ends, (float *)&g_0079727c);
		trait->vfunction5(0x1000, (tPoint3 *)fn_0041b51e, (float *)this);
		vfunction19(trait);
	}
}

// FUNCTION: STARFLEETOP 0x0041b51e
tMatrix *fn_0041b51e(void *aPiece)
{
	return &((tEntity_ShipPiece *)aPiece)->field_0xe8;
}

#include "unsorted/tETrait_PlasmaVent.h"

// HYPOTHESIS: gives the piece a plasma vent at one of the points of its visual.
// FUNCTION: STARFLEETOP 0x0041b528
void tEntity_ShipPiece::fn_0041b528()
{
	tMesh_0041b386 **meshes = 0;
	int unused = 0;
	unsigned int count = 0;
	tPoint3 *points = 0;
	float shortest = 1000000.0f;
	tPoint3 *nearest = 0;
	if (field_0x9c->vfunction24(field_0xa0, &meshes, &count, &points, &unused))
	{
		for (unsigned int i = 0; i < count; i++)
		{
			tCorner_0041b386 *corners = meshes[i]->mCorners;
			unsigned int cornerCount = meshes[i]->mCount;
			for (unsigned int j = 0; j < cornerCount; j++)
			{
				tPoint3 *point = &points[corners[j].mPoint];
				// The original subtracts the point from itself, so the first one always wins; kept.
				tPoint3 delta = *point - *point;
				float length = delta * delta;
				if (length < shortest)
				{
					shortest = length;
					nearest = point;
				}
			}
		}
		if (nearest)
		{
			tETrait_PlasmaVent *trait = (tETrait_PlasmaVent *)fn_0040fe6c("tETrait_PlasmaVent");
			if (trait)
			{
				float size = fRadius * 0.075f;
				tPoint3 ends[2];
				ends[0] = *nearest;
				ends[1].mSet(0.0f, 0.0f, 0.0f);
				trait->vfunction5(1, ends, &size);
				trait->vfunction5(0x1000, (tPoint3 *)fn_0041b51e, (float *)this);
				vfunction19(trait);
			}
		}
	}
}

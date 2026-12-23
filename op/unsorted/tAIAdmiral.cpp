#include "unsorted/tAIAdmiral.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include <algorithm>
#include <functional>

extern tEntityMgr g_008e1060;
extern tEntity *g_008e1090[];

// FUNCTION: STARFLEETOP 0x0051bf1a
int tAIAdmiral::vfunction18()
{
	return 0x12;
}

// MATCH-ONLY: the original body only runs the member destructors (m_listb8, m_vector98, m_list8c)
// and the tEntity destructor; it is exact (100%) with an empty written body.
// FUNCTION: STARFLEETOP 0x0051bf1e
// MATCH-ONLY: same empty written body; exact (100%).
// FUNCTION: STARFLEETOP 0x0051bf3a
tAIAdmiral::~tAIAdmiral()
{
	// MATCH-ONLY: empty written body; the member destructors are the original's whole body.
}

// FUNCTION: STARFLEETOP 0x0051bf99
bool tAIAdmiral::fn_0051bf99(int aTeam, int aValue)
{
	if (gObject_0090be60->fn_00427581(field_88, aTeam) == 6) {
		field_c4[aTeam] = aValue;
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0051bfce
int tAIAdmiral::fn_0051bfce(int aTeam)
{
	return field_c4[aTeam];
}

// HYPOTHESIS: the order the records are sorted in, highest score first.
inline bool operator>(const fn_0051bfdc_Record &a, const fn_0051bfdc_Record &b)
{
	return a.field_19c > b.field_19c;
}

// HYPOTHESIS: picks one of the best records at random. Each record within a fixed distance of the
// best score is weighted by the square of its lead over that limit.
// FUNCTION: STARFLEETOP 0x0051bfdc
void tAIAdmiral::fn_0051bfdc()
{
	if (m_pb0 && m_pb0->size())
	{
		field_b4 = -1;
		std::vector<fn_0051bfdc_Record> records;
		records.assign(m_pb0->begin(), m_pb0->end());
		std::sort(records.begin(), records.end(), std::greater<fn_0051bfdc_Record>());

		float limit = records[0].field_19c - 100.0f;
		int total = 0;
		unsigned int i;
		for (i = 0; i < records.size(); i++)
		{
			if (records[i].field_19c >= limit)
			{
				int lead = (int)(records[i].field_19c - limit);
				records[i].field_19c = lead * lead;
				total += records[i].field_19c;
			}
		}

		fn_0090be9c_type *source = g_0090be9c;
		int pick = (int)((double)source->vfunction7() * total / (double)source->field_20);
		for (i = 0; i < records.size(); i++)
		{
			if (pick <= records[i].field_19c)
			{
				field_b4 = i;
				break;
			}
			pick -= records[i].field_19c;
		}
		fn_0051c18a();
	}
}

// FUNCTION: STARFLEETOP 0x0051c1f3
void tAIAdmiral::fn_0051c1f3(long aID)
{
	fn_0051c210(g_008e1060.fn_0042496f(aID));
}

// FUNCTION: STARFLEETOP 0x0051c257
tEntity *tAIAdmiral::fn_0051c257(long aID)
{
	tEntity *entity = (aID < 0 || aID >= 0x4000) ? 0 : g_008e1090[aID];
	return (entity != 0 && (entity->fClassification & 0x1000)) ? entity : 0;
}

// FUNCTION: STARFLEETOP 0x0051c5b6
void tAIAdmiral::vfunction3()
{
	if (m_p114 != 0) {
		m_p114->fn_005257b2();
	}
	fn_0051c2a0();
}

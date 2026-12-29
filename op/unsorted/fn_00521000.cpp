// HYPOTHESIS: layouts guessed from the accesses; no header holds these classes yet
class tAIEntry {
public:
	int m_id;
	int pad4;
	int pad8;
	int padc;
	float m_10;
	float m_14;
	int pad18;
	int pad1c;
	float m_20;
	float m_24;
	int m_28;
	float m_2c;
	int pad30;
	char m_34;
	char pad35[3];
	int m_38;
	int m_3c;
};

// HYPOTHESIS: 0x00521450 is a member of an unknown class (the original spills ecx and reloads it for its call)
class tAIEntryTable;
class tAIIdList;

class tAIEntryOwner {
public:
	int fn_00521450(tAIEntryTable* t, tAIIdList* a, tAIIdList* b);
};

class tAIIdList {
public:
	int m_ids[50];
	int m_count;
};

class tAIEntryTable {
public:
	tAIEntry m_entries[50];
	int m_count;
};

#include "unsorted/fn_005717f7_vector.h"

// The default constructor closure of the vector: VC6 generates it, with no source line, and hands
// it to the vector constructor iterator for an array of vectors (0x00521149, 0x00521c58,
// 0x00521cfb).
// FUNCTION: STARFLEETOP 0x0052132e ??_Ffn_005717f7_vector@@QAEXXZ

// MATCH-ONLY: never called; it makes VC6 emit 0x0052132e, which nothing else in this unit uses.
fn_005717f7_vector* fn_0052132e_emitter()
{
	return new fn_005717f7_vector[2];
}

// HYPOTHESIS: the classes of the owner and of the second argument are unknown; only the offsets used are known
struct fn_0052197e_node {
	char pad0[0xc];
	float field_c;
	char pad10[4];
	float field_14;
	float field_18;
	char pad1c[0x10];
	float field_2c;
	float field_30;
	char pad34[8];
	int field_3c;
};

class fn_0052197e_owner {
public:
	char fn_00521342(tAIEntryTable* t, char param_2);
	float fn_0052197e(float* amount, int mode, fn_0052197e_node* n);
	char pad[0x14c0];
	int m_counts[50];
};

extern float g_007b01dc;
extern float g_007b01e0;

// HYPOTHESIS: a table entry is the node 0x0052197e takes (0x40 bytes, the same offsets), hence the casts.
// FUNCTION: STARFLEETOP 0x00521342
char fn_0052197e_owner::fn_00521342(tAIEntryTable* t, char param_2)
{
	char result = 0;
	for (int i = 0; i < t->m_count; i++) {
		tAIEntry* e = &t->m_entries[i];
		if (e->m_3c != -1) {
			if (param_2) {
				if (e->m_24 != 0.0f) {
					float amount = e->m_24;
					result = 1;
					e->m_20 += fn_0052197e(&amount, 2, (fn_0052197e_node*)&t->m_entries[e->m_3c]);
					e->m_24 = amount;
				}
			} else if (e->m_28 == 0) {
				tAIEntry* target = &t->m_entries[e->m_3c];
				float amount;
				result = 1;
				if (m_counts[e->m_3c] >= 2) {
					amount = (e->m_2c + e->m_10) * g_007b01dc;
				} else {
					amount = g_007b01dc * e->m_10;
				}
				e->m_20 += fn_0052197e(&amount, 2, (fn_0052197e_node*)target);
				e->m_24 = amount;
				if (target->m_34) {
					amount = g_007b01e0 * e->m_10;
					target->m_20 += fn_0052197e(&amount, 2, (fn_0052197e_node*)e);
				}
			}
		}
	}
	return result;
}

bool __stdcall fn_00521965(const float* p);

// MATCH-ONLY: the original loads this into ecx for the call to 0x00521965, which is claimed as a
// free function.
union fn_00521965_call {
	bool (__stdcall *plain)(const float*);
	bool (tAIEntryOwner::*member)(const float*);
};

// HYPOTHESIS: same instructions as the original, other registers: it keeps t in edi, the first loop's
// entry pointer and the id in esi, and the list in ebx; here they are esi, edi, ebx and edx.
// Tried with the same registers: an inline append on the list (count++ apart or in the index), an entry
// pointer in both loops, one or two counters, the list chosen by an assignment. Inline accessors on
// the table: 35.80%.
// FUNCTION: STARFLEETOP 0x00521450
int tAIEntryOwner::fn_00521450(tAIEntryTable* t, tAIIdList* a, tAIIdList* b)
{
	fn_00521965_call full;
	full.plain = fn_00521965;
	int i;
	for (i = 0; i < t->m_count; i++) {
		if (t->m_entries[i].m_id != -1) {
			t->m_entries[i].m_10 = t->m_entries[i].m_14;
			if ((this->*full.member)((const float*)&t->m_entries[i])) {
				t->m_entries[i].m_28 = 2;
			}
		}
	}
	int counts[2];
	counts[0] = 0;
	counts[1] = 0;
	tAIEntry* e = t->m_entries;
	for (i = 0; i < t->m_count; i++, e++) {
		int id = e->m_id;
		if (id == -1) {
			continue;
		}
		if (e->m_28 != 0 && e->m_24 == 0.0f) {
			continue;
		}
		if (e->m_28 == 0) {
			counts[e->m_38]++;
		}
		if (t->m_entries[e->m_3c].m_28 != 0) {
			tAIIdList* l = (e->m_38 == 0) ? a : b;
			int& n = l->m_count;
			if (n < 50) {
				l->m_ids[n] = id;
				n++;
			}
		}
	}
	return counts[0] == 0 || counts[1] == 0;
}

// FUNCTION: STARFLEETOP 0x00521530
unsigned int __stdcall fn_00521530(unsigned int v)
{
	if (v == 0) {
		return 1;
	}
	return (v == 1) ? 0 : v;
}

// HYPOTHESIS: layouts guessed from the accesses
class fn_005218f9_pair {
public:
	int m_index;
	int m_value;
};

class fn_005218f9_node {
public:
	int pad0;
	int pad4;
	int pad8;
	int padc;
	fn_005218f9_pair* m_begin;
	fn_005218f9_pair* m_end;
	int pad18;
	int pad1c;
	int pad20;
	fn_005218f9_node* m_next;
};

class fn_005218f9_owner {
public:
	void fn_005218f9(tAIEntryTable* t, fn_005218f9_node* n);
	char pad[0x14c0];
	int m_counts[50];
};

#include "unsorted/tAIDesignateTargetsCalc.h"
#include "unsorted/tX.h"
#include "unsorted/fn_00488e86_owner.h"
#include "unsorted/fn_00521db5_owner.h"
#include "unsorted/fn_0052203a_vector.h"
#include "unsorted/fn_00522077_list.h"

void __stdcall fn_00521b5d(tAIEntryTable* t, float* sums);

// MATCH-ONLY: the list's push_back, inline; the insert it calls (0x00522077) is claimed on this class.
inline void fn_00522077_push_back(fn_00522077_list* list, const tX& value)
{
	fn_00522077_node* end = (fn_00522077_node*)list->field_4;
	fn_00522077_node* inserted;
	list->fn_00522077(&inserted, end, (int)&value);
}

// MATCH-ONLY: the vector's range assign, inline; 0x00521db5 is claimed on this class.
inline void fn_00521db5_assign(fn_005717f7_vector& pairs, void** first, void** last)
{
	((fn_00521db5_owner*)&pairs)->fn_00521db5((int)first, (int)last);
}

// MATCH-ONLY: the original loads this into ecx for the calls to 0x00521530 and 0x00521b5d, which
// are claimed as free functions.
union fn_00521530_call {
	unsigned int (__stdcall *plain)(unsigned int);
	unsigned int (tAIDesignateTargetsCalc::*member)(unsigned int);
};
union fn_00521b5d_call {
	void (__stdcall *plain)(tAIEntryTable*, float*);
	void (tAIDesignateTargetsCalc::*member)(tAIEntryTable*, float*);
};

// The casts reach the callees through the classes they are claimed on: this calculation's members
// (0x005218f9, 0x00521342, 0x00521450), its lists' insert and the pair vectors' members.
// FUNCTION: STARFLEETOP 0x00521549
void tAIDesignateTargetsCalc::fn_00521549( long param_1, long param_2, long param_3, tAIUnitData::IdList* param_4,
	tAIUnitData::CommandList* param_5, tAIUnitData::IdList* param_6,
	tAIUnitData::CommandList* param_7, tAIUnitData::tList* param_8,
	fn_005717f7_vector* param_9, long param_10 )
{
	fn_00521530_call other;
	other.plain = fn_00521530;

	fn_0051da47();
	if (param_4->Count() == 0) {
		if (param_6->Count() > 0) {
			fn_00521549((this->*other.member)(param_1), 0, param_3, param_6, param_7, param_4, param_5, param_8, param_9, param_10);
		}
		return;
	}
	if (param_2 >= param_4->Count()) {
		tX node(param_1, param_3, field_1498++, param_10);
		fn_00521db5_assign(node.fc, param_9->m_first, param_9->m_last);
		fn_00522077_push_back((fn_00522077_list*)&field_149c[param_1], node);
		tX* added = (tX*)&field_149c[param_1].back();
		if (param_10) {
			((tX*)param_10)->fn_00520f16((char)(int)added);
		}
		if (param_1 == 0 && param_6->Count() != 0) {
			fn_005717f7_vector targets;
			fn_00521549((this->*other.member)(0), 0, param_3, param_6, param_7, param_4, param_5, param_8, &targets, (long)added);
			return;
		}
		tAIUnitData::tList units(*param_8);
		for (int i = 0; i < units.field_c80; i++) {
			units.field_0[i].field_3c = -1;
		}
		((fn_005218f9_owner*)this)->fn_005218f9((tAIEntryTable*)&units, (fn_005218f9_node*)added);
		char done = 0;
		tAIUnitData::IdList first;
		tAIUnitData::IdList second;
		if (((fn_0052197e_owner*)this)->fn_00521342((tAIEntryTable*)&units, 1)) {
			done = ((tAIEntryOwner*)this)->fn_00521450((tAIEntryTable*)&units, (tAIIdList*)&first, (tAIIdList*)&second);
		}
		while (!done && first.Count() == 0 && second.Count() == 0) {
			((fn_0052197e_owner*)this)->fn_00521342((tAIEntryTable*)&units, 0);
			done = ((tAIEntryOwner*)this)->fn_00521450((tAIEntryTable*)&units, (tAIIdList*)&first, (tAIIdList*)&second);
			if (param_3 >= field_1588) {
				done = 1;
			}
			param_3 += 6;
		}
		added->f8 = param_3;
		if (done) {
			fn_00521b5d_call total;
			total.plain = fn_00521b5d;
			(this->*total.member)((tAIEntryTable*)&units, (float*)added->f1c);
		} else {
			fn_005717f7_vector targets;
			if (param_1 == 0) {
				fn_00521549(0, 0, param_3, &first, param_5, &second, param_7, &units, &targets, (long)added);
			} else {
				fn_00521549(0, 0, param_3, &first, param_7, &second, param_5, &units, &targets, (long)added);
			}
		}
		return;
	}
	tAIUnitData::Entry* unit = &param_8->field_0[param_4->field_0[param_2]];
	for (int i = 0; i < param_5->Count(); i++) {
		int target = param_5->field_0[i].field_0;
		if (param_8->field_0[target].field_28 == 0) {
			TargetPair pair;
			pair.field_0 = unit->field_0;
			pair.field_4 = target;
			((fn_00488e86_owner*)param_9)->fn_00488e86((int)&pair);
			fn_00521549(param_1, param_2 + 1, param_3, param_4, param_5, param_6, param_7, param_8, param_9, param_10);
			((std::vector<fn_00522441_elem>*)param_9)->erase((fn_00522441_elem*)param_9->m_last - 1);
		}
	}
}

#include "unsorted/fn_005717f7_vector.h"
// HYPOTHESIS: a class of unknown name; only the two vectors destroyed here are known
#include "unsorted/fn_005218c3_owner.h"












// FUNCTION: STARFLEETOP 0x005218c3
fn_005218c3_owner::~fn_005218c3_owner()
{
	// The body is empty in the original: the two vectors (field_28, then field_c) are destroyed by
	// the compiler-generated epilogue, under the EH frame; the bytes (54) are exact without more code.
}

// FUNCTION: STARFLEETOP 0x005218f9
void fn_005218f9_owner::fn_005218f9(tAIEntryTable* t, fn_005218f9_node* n)
{
	int i = 0;
	if (0 < t->m_count) {
		int* p = m_counts;
		do {
			*p = 0;
			i++;
			p++;
		} while (i < t->m_count);
	}
	do {
		for (fn_005218f9_pair* q = n->m_begin; q != n->m_end; q++) {
			if (t->m_entries[q->m_index].m_3c == -1) {
				t->m_entries[q->m_index].m_3c = q->m_value;
				m_counts[q->m_value]++;
			}
		}
		n = n->m_next;
	} while (n != 0);
}

// HYPOTHESIS: the argument's class is unknown; only the two floats at +0x14 and +0x18 are known
// FUNCTION: STARFLEETOP 0x00521965
bool __stdcall fn_00521965(const float* p)
{
	return p[5] <= p[6];
}

float __stdcall fn_00521a15(float amount, fn_0052197e_node* n);

// FUNCTION: STARFLEETOP 0x0052197e
float fn_0052197e_owner::fn_0052197e(float* amount, int mode, fn_0052197e_node* n)
{
	float avail = 0.0f;
	if (m_counts[n->field_3c] >= 2) {
		if (*amount > n->field_2c) {
			*amount -= n->field_2c;
			n->field_2c = 0.0f;
		} else {
			n->field_2c -= *amount;
			*amount = 0.0f;
			return avail;
		}
	}
	if (mode == 2) {
		avail = n->field_14 - n->field_18;
	} else if (mode == 3) {
		avail = n->field_14;
	}
	float used;
	if (avail > *amount) {
		used = *amount;
	} else {
		used = avail;
	}
	float r = fn_00521a15(used, n);
	n->field_14 -= used;
	*amount -= used;
	return r;
}

extern float g_007b01ec;
extern float g_007b01f0;
extern float g_007b01f4;
extern float g_007b01f8;
extern float g_007b01fc;
extern float g_007b0200;

// FUNCTION: STARFLEETOP 0x00521a15
float __stdcall fn_00521a15(float amount, fn_0052197e_node* n)
{
	float result = 0.0f;
	float total = n->field_14;
	float quarterA = g_007b0200 * n->field_c;
	float partA = (total > quarterA) ? quarterA : total;
	float rest;
	float left = total - partA;
	float quarterB = g_007b01fc * n->field_c;
	float partB = (left > quarterB) ? quarterB : left;
	float left2 = left - partB;
	float half = g_007b01f8 * n->field_c;
	rest = (left2 > half) ? half : left2;
	if (amount > 0.0f) {
		if (rest > 0.0f) {
			float use = (amount > rest) ? rest : amount;
			result = (g_007b01ec * n->field_c / half) * use;
			amount = amount - use;
		}
		if (amount > 0.0f) {
			if (partB > 0.0f) {
				float t = (amount > partB) ? partB : amount;
				result = (g_007b01f0 * n->field_c / quarterB) * t + result;
				amount = amount - t;
			}
			if (amount > 0.0f && partA > 0.0f) {
				float u = (amount > partA) ? partA : amount;
				result = (g_007b01f4 * n->field_c / quarterA) * u + result;
			}
		}
	}
	return result * n->field_30;
}

// HYPOTHESIS: a free function; the second argument is a float array indexed by m_38
// FUNCTION: STARFLEETOP 0x00521b5d
void __stdcall fn_00521b5d(tAIEntryTable* t, float* sums)
{
	int i = 0;
	if (0 < t->m_count) {
		tAIEntry* p = t->m_entries;
		do {
			if (p->m_id != -1) {
				sums[p->m_38] = p->m_20 +sums[p->m_38];
			}
			i++;
			p++;
		} while (i < t->m_count);
	}
}

// The list and its payload are in unsorted/fn_00521b98_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_00521b98_owner.h"
























// FUNCTION: STARFLEETOP 0x00521b98
void fn_00521b98_owner::fn_00521b98(fn_00521b98_owner* o)
{
	fn_00521b98_node* n = o->head->next;
	if (n != o->head) {
		do {
			fn_00521b98_payload* p = &n->payload;
			if (p->field_24 == 0) {
				fn_00521bc8(p);
			}
			n = n->next;
		} while (n != o->head);
	}
}

// HYPOTHESIS: the payload with the library vector that its field_2c and field_30 belong to.
struct fn_00521bc8_payload {
	char pad0[0x28];
	std::vector<fn_00521b98_payload*> field_28;
};

// FUNCTION: STARFLEETOP 0x00521bc8
void fn_00521b98_owner::fn_00521bc8(fn_00521b98_payload* p)
{
	if (((fn_00521bc8_payload*)p)->field_28.size() != 0) {
		std::vector<fn_00521b98_payload*>::iterator best = ((fn_00521bc8_payload*)p)->field_28.end();
		float bestDiff = 0.0f;
		for (std::vector<fn_00521b98_payload*>::iterator it = ((fn_00521bc8_payload*)p)->field_28.begin(); it != ((fn_00521bc8_payload*)p)->field_28.end(); it++) {
			fn_00521bc8(*it);
			float diff = (*it)->field_1c - (*it)->field_20;
			if (best == ((fn_00521bc8_payload*)p)->field_28.end() || ((*it)->field_4 == 0 && diff > bestDiff) || ((*it)->field_4 == 1 && diff < bestDiff)) {
				bestDiff = diff;
				best = it;
			}
		}
		if (best != ((fn_00521bc8_payload*)p)->field_28.end()) {
			p->field_1c = (*best)->field_1c;
			p->field_20 = (*best)->field_20;
		}
	}
}

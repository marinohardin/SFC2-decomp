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

// HYPOTHESIS: both functions are members of one unknown class (the original spills ecx and reloads it for the call)
class tAIEntryTable;
class tAIIdList;

class tAIEntryOwner {
public:
	int fn_00521450(tAIEntryTable* t, tAIIdList* a, tAIIdList* b);
	bool fn_00521965(tAIEntry* e);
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

// HYPOTHESIS: same instructions as the original, other registers: it keeps t in edi, the first loop's
// entry pointer and the id in esi, and the list in ebx; here they are esi, edi, ebx and edx.
// FUNCTION: STARFLEETOP 0x00521450
int tAIEntryOwner::fn_00521450(tAIEntryTable* t, tAIIdList* a, tAIIdList* b)
{
	int i;
	for (i = 0; i < t->m_count; i++) {
		if (t->m_entries[i].m_id != -1) {
			t->m_entries[i].m_10 = t->m_entries[i].m_14;
			if (this->fn_00521965(&t->m_entries[i])) {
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

#include "unsorted/fn_005717f7_vector.h"
// HYPOTHESIS: a class of unknown name; only the two vectors destroyed here are known
class fn_005218c3_owner {
public:
	~fn_005218c3_owner();
	int field_0;
	int field_4;
	int field_8;
	fn_005717f7_vector field_c;
	int field_1c;
	int field_20;
	int field_24;
	fn_005717f7_vector field_28;
};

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

// MATCH-ONLY: helper the original inlined (a container's size())
inline unsigned int fn_00521bc8_size(fn_00521b98_payload** first, fn_00521b98_payload** last)
{
	if (first == 0) {
		return 0;
	}
	return ((unsigned int)((char*)last - (char*)first) & 0xfffffffc);
}

// FUNCTION: STARFLEETOP 0x00521bc8
void fn_00521b98_owner::fn_00521bc8(fn_00521b98_payload* p)
{
	if (fn_00521bc8_size(p->field_2c, p->field_30)) {
		fn_00521b98_payload** it = p->field_2c;
		fn_00521b98_payload** best = p->field_30;
		float bestDiff = 0.0f;
		if (it != best) {
			do {
				fn_00521bc8(*it);
				fn_00521b98_payload* c = *it;
				float diff = c->field_1c - c->field_20;
				if (best == p->field_30 || (c->field_4 == 0 && bestDiff < diff) || (c->field_4 == 1 && diff < bestDiff)) {
					best = it;
					bestDiff = diff;
				}
				it++;
			} while (it != p->field_30);
		}
		if (best != p->field_30) {
			p->field_1c = (*best)->field_1c;
			p->field_20 = (*best)->field_20;
		}
	}
}

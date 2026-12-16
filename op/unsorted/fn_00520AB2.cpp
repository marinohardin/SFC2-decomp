#include "Common/BaseTypes.h"

#include "unsorted/tAIUnitData.h"
// The unit record is tAIUnitData::Entry, in unsorted/tAIUnitData.h; empty lines keep the line
// numbers.























// HYPOTHESIS: the two scale factors are constants at fixed exe addresses.
extern float g_007b01e0;
extern float g_007b01e4;

// FUNCTION: STARFLEETOP 0x00520ab2
tAIUnitData::Entry::Entry(int a, int b, int c, float d, float e, char f)
{
	field_c = d;
	field_10 = d;
	field_14 = d;
	field_0 = a;
	field_4 = b;
	field_1c = 0;
	field_28 = 0;
	field_3c = -1;
	field_8 = e;
	field_20 = 0.0f;
	field_34 = f;
	field_24 = 0.0f;
	field_38 = c;
	field_18 = d * g_007b01e0;
	field_2c = d * g_007b01e4;
	field_30 = e / d;
}

// FUNCTION: STARFLEETOP 0x00520b1a
// HYPOTHESIS: the default constructor of the unit record (same -1 sentinels as the other one).
tAIUnitData::Entry::Entry()
{
	field_0 = -1;
	field_4 = -1;
	field_c = 0;
	field_3c = -1;
	field_10 = 0;
	field_1c = 0;
	field_28 = 0;
	field_14 = 0;
	field_34 = 0;
	field_38 = 0;
	field_18 = 0;
	field_20 = 0;
	field_24 = 0;
	field_2c = 0;
	field_30 = 0;
}

// The class with vtable 0x007b0208 is tAIUnitData (RTTI), in unsorted/tAIUnitData.h; empty
// lines keep the line numbers.


























































// FUNCTION: STARFLEETOP 0x00520cba
int tAIUnitData::fn_00520cba(int a, int b, float c, char d)
{
	if (field_8.field_c80 < 0x32) {
		Entry data(field_8.field_c80, a, b, c, c, d);
		Entry* p = fn_00520d38(a);
		if (p == 0) {
			field_8.Append(data);
		} else {
			*p = data;
		}
		return data.field_0;
	}
	return -1;
}

// FUNCTION: STARFLEETOP 0x00520d38
tAIUnitData::Entry* tAIUnitData::fn_00520d38(int a)
{
	for (int i = 0; i < field_8.field_c80; i++) {
		if (field_8.field_0[i].field_4 == a) {
			return &field_8.field_0[i];
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00520d69
void tAIUnitData::fn_00520d69(int a, int b)
{
	Entry* p = fn_00520d38(a);
	if (p != 0 && p->field_0 != -1) {
		IdList* list = &field_c8c[b];
		if (list->field_c8 < 0x32) {
			list->field_0[list->field_c8] = p->field_0;
			list->field_c8++;
		}
	}
}

// FUNCTION: STARFLEETOP 0x00520dad
void tAIUnitData::fn_00520dad(int a, int b, int c, int d)
{
	for (int i = 0; i < field_e24[a].field_320; i++) {
		if (field_e24[a].field_0[i].field_4 == b) {
			return;
		}
	}
	Entry* p = fn_00520d38(b);
	if (p != 0 && p->field_0 != -1) {
		CommandEntry e;
		e.field_0 = p->field_0;
		e.field_8 = c;
		e.field_c = d;
		e.field_4 = b;
		field_e24[a].Append(e);
	}
}

// FUNCTION: STARFLEETOP 0x00520e30
void tAIUnitData::fn_00520e30()
{
	for (int i = 0; i < 2; i++) {
		field_c8c[i].field_c8 = 0;
		field_e24[i].field_320 = 0;
		field_8.field_c80 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00520e5d
char tAIUnitData::fn_00520e5d()
{
	char result = 1;
	for (int i = 0; i < 2; i++) {
		if (field_c8c[i].field_c8 == 0 || field_e24[i].field_320 == 0) {
			result = 0;
			break;
		}
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x0052238b
// HYPOTHESIS: the constructor of the array holder; it default-constructs the 0x32 entries and clears the count.
tAIUnitData::tList::tList()
{
	field_c80 = 0;
}

// HYPOTHESIS: the 0x38-byte list value; its one-argument constructor is at 0x005223dc.
struct fn_005223dc_value
{
	char field_0[0x38];
	fn_005223dc_value(int arg);
};

inline void* operator new(unsigned int, void* p) { return p; }
inline void operator delete(void*, void*) {}

// FUNCTION: STARFLEETOP 0x005223af
void fn_005223af(int* dest, int value)
{
	new (dest) fn_005223dc_value(value);
}

// HYPOTHESIS: copy constructor of a vector of 8-byte elements (allocator flag byte, first, last, end).
struct fn_00522441_elem
{
	int field_0;
	int field_4;
};

struct fn_00522441_vector
{
	char field_0;
	fn_00522441_elem* field_4;
	fn_00522441_elem* field_8;
	fn_00522441_elem* field_c;

	fn_00522441_vector(const fn_00522441_vector& other);

	// MATCH-ONLY: inlined helper; the original's name is unknown.
	int size() const
	{
		if (field_4 == 0) {
			return 0;
		}
		return field_8 - field_4;
	}
};

// MATCH-ONLY: inlined helper; the original's name is unknown.
inline fn_00522441_elem* fn_00522441_allocate(int count)
{
	if (count < 0) {
		count = 0;
	}
	return (fn_00522441_elem*)operator new(count * sizeof(fn_00522441_elem));
}

// MATCH-ONLY: inlined helper; the original's name is unknown.
inline fn_00522441_elem* fn_00522441_copy(fn_00522441_elem* first, fn_00522441_elem* last, fn_00522441_elem* dst)
{
	for (; first != last; first++) {
		if (dst != 0) {
			new (dst) fn_00522441_elem(*first);
		}
		dst++;
	}
	return dst;
}

// FUNCTION: STARFLEETOP 0x00522441
fn_00522441_vector::fn_00522441_vector(const fn_00522441_vector& other)
{
	field_0 = other.field_0;
	field_4 = fn_00522441_allocate(other.size());
	fn_00522441_elem* dst = fn_00522441_copy(other.field_4, other.field_8, field_4);
	field_8 = dst;
	field_c = dst;
}

// HYPOTHESIS: constructor of a holder: a value, an unused slot, and a cleared 8-byte pair.
struct fn_005224d8_holder
{
	int field_0;
	int field_4;
	double field_8;

	fn_005224d8_holder();
	fn_005224d8_holder(int value);
};

// FUNCTION: STARFLEETOP 0x005224d8
fn_005224d8_holder::fn_005224d8_holder(int value)
{
	field_0 = value;
	field_8 = 0.0;
}

// HYPOTHESIS: default constructor of the same holder: clears the value and the 8-byte pair.
// FUNCTION: STARFLEETOP 0x005224e8
fn_005224d8_holder::fn_005224d8_holder()
{
	field_0 = 0;
	field_8 = 0.0;
}

// HYPOTHESIS: the index lookup is a member of the owner object (class not declared yet);
// a fastcall with an unused edx pushes the same arguments as its thiscall.
int __fastcall fn_00522e1b(char *self, int, int param_1);

// FUNCTION: STARFLEETOP 0x00522da1
// HYPOTHESIS: a member of the owner object; its tAIUnitData sits at +0x218.
void __fastcall fn_00522da1(char *self, int, int param_1, int param_2)
{
	int index = fn_00522e1b(self, 0, param_2);
	if (index != -1) {
		((tAIUnitData *)(self + 0x218))->fn_00520d69(param_1, index);
	}
}

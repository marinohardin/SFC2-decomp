//	fn_005580fe_Container.h: a container the exe does not name. Its functions are in
//	unsorted/fn_00558000.cpp; a panel holds one at +0x150 inside a tSingleAccessWrapper.

#ifndef fn_005580fe_Container_h
#define fn_005580fe_Container_h 1

// HYPOTHESIS: owning class unknown; a container holding two heap blocks
struct fn_005580fe_Node
{
	fn_005580fe_Node* next;
};

struct fn_005580fe_Iterator
{
	fn_005580fe_Node* ptr;
};

class fn_005580fe_Container
{
public:
	int field_00;
	fn_005580fe_Node* field_04;
	int* field_08;
	int field_0c;
	int field_10;
	void fn_005580fe();
	void fn_00558136(fn_005580fe_Iterator* result, fn_005580fe_Iterator first, fn_005580fe_Iterator last);
	void fn_005586d9();
};

#endif	// fn_005580fe_Container_h

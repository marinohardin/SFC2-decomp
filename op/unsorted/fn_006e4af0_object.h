//	fn_006e4af0_object.h: the critical section and the trees WONAPI::AsyncOpWithTracker holds, as the
//	library's own code destroys them (0x006e4af0).
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e4af0_object_h
#define fn_006e4af0_object_h 1

#include "unsorted/fn_0046de63_Object.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_005d90f6_section.h"
#include "unsorted/fn_005d9200_object.h"
#include "unsorted/fn_006e7d90_object.h"

// HYPOTHESIS: the value a node of the first tree points to, as 0x005d9200 deletes it: a counted
// pointer.
class fn_006e4af0_value
{
public:
	~fn_006e4af0_value()
	{
		if ( field_00 )
			field_00->fn_0046de63();
	}

	fn_0046de63_Object *field_00;
};

// HYPOTHESIS: the first tree of fn_005d9200_object.
// MATCH-ONLY: with its destructor (0x005d9281) inline, which the original expanded here.
struct fn_006e4af0_tree
{
	~fn_006e4af0_tree()
	{
		( (fn_005d9281_tree *)this )->fn_005d9329( ( (fn_005d9281_tree *)this )->begin(), ( (fn_005d9281_tree *)this )->end() );
		operator delete( head );
		head = 0, size = 0;
		operator delete( nil );
		nil = 0;
	}
	fn_0052e144_Iterator begin() { return fn_0052e144_Iterator( head->left ); }
	fn_0052e144_Iterator end() { return fn_0052e144_Iterator( head ); }

	char field_00[ 0x04 ];
	fn_0052e144_Node *head;
	fn_0052e144_Node *nil;
	char field_0c[ 0x04 ];
	long size;
};

// HYPOTHESIS: fn_005d9200_object.
// MATCH-ONLY: with its destructor (0x005d9200) inline, which the original expanded here.
class fn_006e4af0_trees
{
public:
	// MATCH-ONLY: the constructor the original calls (0x006e7d90), claimed on a class of its own.
	fn_006e4af0_trees() { ( (fn_006e7d90_object*)this )->fn_006e7d90_object::fn_006e7d90_object(); }
	~fn_006e4af0_trees()
	{
		for ( fn_0052e144_Iterator it = field_00.begin(); it.ptr != field_00.end().ptr; it.fn_0052e144() )
			delete (fn_006e4af0_value *)it.ptr->value.m_04;
	}

	fn_006e4af0_tree field_00;
	fn_005d92b9_object field_14;
};

// HYPOTHESIS: a critical section and the trees it guards, as WONAPI::AsyncOpWithTracker holds them;
// the original name is not known.
class fn_006e4af0_object
{
public:
	~fn_006e4af0_object();

	fn_005d90f6_section field_00;
	fn_006e4af0_trees field_18;
};

#endif	// fn_006e4af0_object_h

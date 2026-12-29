//	fn_004bc976_Node.h: a node of the list at 0x0091a1e0, the tactical sub-states.
// Evidence:  marker (original class unknown)

#ifndef fn_004bc976_Node_h
#define fn_004bc976_Node_h 1

// HYPOTHESIS: a node of the list at 0x0091a1e0: its fourth virtual returns its name and the word
// after the vtable pointer links the next node. Slots 1 and 2 return a truth value in al
// (0x0040c74d tests them).
class fn_004bc976_Node
{
public:
	virtual void vfunction1();
	virtual bool vfunction2();
	virtual bool vfunction3();
	virtual const char *vfunction4();

	// Puts the node on the list that starts at *head.
	void fn_0040c78e(fn_004bc976_Node **head);

	// Takes the node off the list that starts at *head.
	void fn_0040c79c(fn_004bc976_Node **head);

	fn_004bc976_Node *field_04;
};

#endif	// fn_004bc976_Node_h

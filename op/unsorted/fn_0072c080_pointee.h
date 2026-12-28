//	fn_0072c080_pointee.h: the class whose pointer the wrapper at 0x0072c080 holds.
// Evidence:  that wrapper's destructor and its call in 0x00727d20

#pragma once

// HYPOTHESIS: a library tree (map or set); 0x0072c210 is its destructor. Its key and value types
// are not known, so its members are not declared.
class fn_0072c210_tree
{
public:
	void fn_0072c210();
};

// MATCH-ONLY: the class whose pointer the wrapper at 0x0072c080 holds; its destructor is the call
// to 0x0072c210, by the name the symbol table gives that function.
class fn_0072c080_pointee : public fn_0072c210_tree
{
public:
	~fn_0072c080_pointee() { fn_0072c210(); }
};

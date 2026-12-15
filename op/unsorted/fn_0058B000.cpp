// Unit:      unsorted/fn_0058B000.cpp
// Functions: 0x0058b23f to 0x0058b29b, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the slots are virtual and return members at +0x34 and +0x44; the other slots are not declared.
class tServerWatchdog {
public:
	virtual char* vfunction6();
	virtual char* vfunction7();
	char field_4[0x30];
	char field_34[0x10];
	char field_44[1];
};

// FUNCTION: STARFLEETOP 0x0058b23f
char* tServerWatchdog::vfunction6()
{
	return field_34;
}

// HYPOTHESIS: one class whose methods return the address of embedded 0x20-byte sub-objects; its name and the sub-object types are not recovered.
class fn_0058b243_owner {
public:
	char* fn_0058b243();
	char* fn_0058b247();
	char* fn_0058b24e();
	char* fn_0058b255();
	char* fn_0058b25c();
	char* fn_0058b263();
	char* fn_0058b26a();
	char* fn_0058b271();
	char* fn_0058b278();
	char* fn_0058b27f();
	char* fn_0058b286();
	char* fn_0058b28d();
	char* fn_0058b294();
	char* fn_0058b29b();
	char fn_0058b243_data[0x234];
};

// FUNCTION: STARFLEETOP 0x0058b243
char* fn_0058b243_owner::fn_0058b243()
{
	return &fn_0058b243_data[0x74];
}

// FUNCTION: STARFLEETOP 0x0058b247
char* fn_0058b243_owner::fn_0058b247()
{
	return &fn_0058b243_data[0x94];
}

// FUNCTION: STARFLEETOP 0x0058b24e
char* fn_0058b243_owner::fn_0058b24e()
{
	return &fn_0058b243_data[0xb4];
}

// FUNCTION: STARFLEETOP 0x0058b255
char* fn_0058b243_owner::fn_0058b255()
{
	return &fn_0058b243_data[0xd4];
}

// FUNCTION: STARFLEETOP 0x0058b25c
char* fn_0058b243_owner::fn_0058b25c()
{
	return &fn_0058b243_data[0xf4];
}

// FUNCTION: STARFLEETOP 0x0058b263
char* fn_0058b243_owner::fn_0058b263()
{
	return &fn_0058b243_data[0x114];
}

// FUNCTION: STARFLEETOP 0x0058b26a
char* fn_0058b243_owner::fn_0058b26a()
{
	return &fn_0058b243_data[0x134];
}

// FUNCTION: STARFLEETOP 0x0058b271
char* fn_0058b243_owner::fn_0058b271()
{
	return &fn_0058b243_data[0x154];
}

// FUNCTION: STARFLEETOP 0x0058b278
char* fn_0058b243_owner::fn_0058b278()
{
	return &fn_0058b243_data[0x174];
}

// FUNCTION: STARFLEETOP 0x0058b27f
char* fn_0058b243_owner::fn_0058b27f()
{
	return &fn_0058b243_data[0x194];
}

// FUNCTION: STARFLEETOP 0x0058b286
char* fn_0058b243_owner::fn_0058b286()
{
	return &fn_0058b243_data[0x1b4];
}

// FUNCTION: STARFLEETOP 0x0058b28d
char* fn_0058b243_owner::fn_0058b28d()
{
	return &fn_0058b243_data[0x1d4];
}

// FUNCTION: STARFLEETOP 0x0058b294
char* fn_0058b243_owner::fn_0058b294()
{
	return &fn_0058b243_data[0x1f4];
}

// FUNCTION: STARFLEETOP 0x0058b29b
char* fn_0058b243_owner::fn_0058b29b()
{
	return &fn_0058b243_data[0x214];
}

// FUNCTION: STARFLEETOP 0x00591768
char* tServerWatchdog::vfunction7()
{
	return field_44;
}

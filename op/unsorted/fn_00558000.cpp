// HYPOTHESIS: the owning class is unknown; a plain record with a vtable-sized first field
class fn_0055809f_Record
{
public:
	int field_00;
	int field_04;
	char field_08;
	int field_0c;
	int field_10;
	int field_14;
	int field_18;
	int field_1c;
	int field_20;
	fn_0055809f_Record& fn_0055809f(const fn_0055809f_Record* other);
};

// FUNCTION: STARFLEETOP 0x0055809f
fn_0055809f_Record& fn_0055809f_Record::fn_0055809f(const fn_0055809f_Record* other)
{
	field_04 = other->field_04;
	field_08 = other->field_08;
	field_0c = other->field_0c;
	field_10 = other->field_10;
	field_14 = other->field_14;
	field_18 = other->field_18;
	field_1c = other->field_1c;
	field_20 = other->field_20;
	return *this;
}

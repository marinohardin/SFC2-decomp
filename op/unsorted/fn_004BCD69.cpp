// HYPOTHESIS: layout inferred from the stores in 0x004bcd69.
class fn_004bcd69_class
{
public:
    fn_004bcd69_class();
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
};

// FUNCTION: STARFLEETOP 0x004bcd69
fn_004bcd69_class::fn_004bcd69_class()
{
    field_10 = 0;
    field_00 = 1;
    field_04 = 25;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004bcf06_objm58
{
public:
	int fn_004cf594(int);
};

class fn_004bcf06_owner
{
public:
	int fn_004bcf06(int a1);

	char	pad00[0x58];
	fn_004bcf06_objm58	m_58;
};

// FUNCTION: STARFLEETOP 0x004bcf06
int fn_004bcf06_owner::fn_004bcf06(int a1)
{
	return m_58.fn_004cf594(a1);
}

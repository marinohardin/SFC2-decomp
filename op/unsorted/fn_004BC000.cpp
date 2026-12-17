#include <new>

// HYPOTHESIS: the object holds a count and two separately allocated buffers.
struct fn_004bc256_fields
{
    int field_00;
    void *field_04;
    void *field_08;
};

// FUNCTION: STARFLEETOP 0x004bc256
void __fastcall fn_004bc256(void *self)
{
    fn_004bc256_fields *p = (fn_004bc256_fields *)self;
    p->field_00 = 0;
    if (p->field_04) {
        operator delete(p->field_04);
        p->field_04 = 0;
    }
    if (p->field_08) {
        operator delete(p->field_08);
        p->field_08 = 0;
    }
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bc550 is not defined in a unit yet.
void fn_004bc550();

// FUNCTION: STARFLEETOP 0x004bc544
void fn_004bc544()
{
	atexit(fn_004bc550);
}

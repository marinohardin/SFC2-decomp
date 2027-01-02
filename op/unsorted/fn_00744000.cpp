// Unit:      unsorted/fn_00744000.cpp
// Functions: 0x00744016 to 0x00744fd4, 33 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00744a09_pool.h"

// HYPOTHESIS: the non-member concatenation builds a character then appends the name.
inline DName operator+(char lead, const DName &name)
{
	return DName(lead) + name;
}

inline DName operator+(int status, const DName &name)
{
	return DName(status) + name;
}

// FUNCTION: STARFLEETOP 0x00744016
DName fn_00744016(const DName &prefix, const DName &name,
	int pointer)
{
	if (*g_00c800fc) {
		if ((*g_00c800fc >= '6' && *g_00c800fc <= '9') || *g_00c800fc == '_') {
			DName result(pointer ? '*' : '&');
			if (!prefix.fn_00744d09() && (name.fn_00744d09() || !name.flag4))
				result += prefix;
			if (!name.fn_00744d09())
				result += name;
			return fn_00743cb0(result);
		} else {
			DName indirect = fn_0074414b(name, pointer ? '*' : '&', prefix, 0);
			return fn_0074454d(indirect, pointer);
		}
	} else {
		DName result(2);
		result.fn_00744f6f(pointer ? '*' : '&');
		if (!prefix.fn_00744d09())
			result += prefix;
		if (!name.fn_00744d09()) {
			if (!prefix.fn_00744d09())
				result.fn_00744f6f(' ');
			result += name;
		}
		return result;
	}
}

// FUNCTION: STARFLEETOP 0x0074414b
DName fn_0074414b(const DName &name, char symbol,
	const DName &prefix, int ignoreNames)
{
	if (*g_00c800fc) {
		unsigned code = *g_00c800fc - (*g_00c800fc >= 'A' ? 'A' : 22);
		DName qualifier;
		if ((~g_00c8010c & 2)) {
			for (;;) {
				switch (code & 12) {
				case 4:
					if (!qualifier.fn_00744d09())
						qualifier = qualifier + ' ' + fn_007449f0(7);
					else
						qualifier.fn_00745172(fn_007449f0(7));
					++g_00c800fc;
					code = *g_00c800fc - (*g_00c800fc >= 'A' ? 'A' : 22);
					continue;
				case 8:
					if (!qualifier.fn_00744d09())
						qualifier = qualifier + ' ' + fn_007449f0(8);
					else
						qualifier.fn_00745172(fn_007449f0(8));
					break;
				default:
					goto done;
				}
				++g_00c800fc;
				code = *g_00c800fc - (*g_00c800fc >= 'A' ? 'A' : 22);
			}
		}
done:
		++g_00c800fc;
		if (code <= 31) {
			DName result(symbol);
			if (!qualifier.fn_00744d09())
				result = result + ' ' + qualifier;
			if (code & 16) {
				if (ignoreNames)
					goto invalid;
				if (symbol) {
					{
						DName qualified = DName("::") + result;
						result = qualified;
					}
					if (*g_00c800fc)
						result = fn_00741bbb() + result;
					else
						{
							DName qualified = DName(2) + result;
							result = qualified;
						}
				} else if (*g_00c800fc)
					result.fn_0074511d(fn_00741bbb());
				if (!*g_00c800fc)
					result.fn_007450a4(2);
				else if (*g_00c800fc++ != '@')
					goto invalid;
			}
			if ((~g_00c8010c & 2)) {
				if ((code & 12) == 12) {
					if (!ignoreNames)
						result = fn_00743166() + result;
					else
						goto invalid;
				}
			} else if ((code & 12) == 12)
				result.fn_0074511d(fn_00743166());
			if (code & 2)
				{
					DName qualified = DName("volatile ") + result;
					result = qualified;
				}
			if (code & 1)
				{
					DName qualified = DName("const ") + result;
					result = qualified;
				}
			if (!ignoreNames) {
				if (!name.fn_00744d09()) {
					if (!name.flag4 && !prefix.fn_00744d09())
						{
							result += (' ' + prefix) + ' ' + name;
						}
					else
						{
							DName text = DName(' ') + name;
							result += text;
						}
				} else if (!prefix.fn_00744d09())
					{
						DName text = DName(' ') + prefix;
						result += text;
					}
			}
			result.flag4 = 1;
			return result;
		} else {
invalid:
			return DName(1);
		}
	}
	if (!ignoreNames) {
		if (!name.fn_00744d09()) {
			if (!name.flag4 && !prefix.fn_00744d09()) {
				return (2 + prefix) + ' ' + name;
			}
			return DName(2) + name;
		}
		if (!prefix.fn_00744d09())
			return DName(2) + prefix;
	}
	return DName(2);
}

// FUNCTION: STARFLEETOP 0x0074454d
DName fn_0074454d(const DName &name, int pointer)
{
	if (*g_00c800fc) {
		if (pointer && *g_00c800fc == 'X') {
			++g_00c800fc;
			if (name.fn_00744d09())
				return DName("void");
			return DName("void ") + name;
		}
		if (*g_00c800fc == 'Y') {
			++g_00c800fc;
			return fn_007445df(name);
		}
		return fn_0074379d(name);
	}
	return DName(2) + name;
}

// FUNCTION: STARFLEETOP 0x007445df
DName fn_007445df(const DName &name)
{
	if (*g_00c800fc) {
		int count = static_cast<int>(fn_00741f07());
		if (count < 0)
			count = 0;
		if (!count)
			return fn_0074379d(DName('[') + 2 + ']');
		else {
			DName dimensions;
			do {
				DName start = DName('[') + fn_00741e8c();
				dimensions += start + ']';
			} while (--count);
			if (!name.fn_00744d09()) {
				dimensions = ('(' + name) + ')' + dimensions;
			}
			return fn_00743455(dimensions);
		}
	}
	if (!name.fn_00744d09()) {
		return fn_0074379d(('(' + name) + ")[" + 2 + ']');
	}
	return fn_0074379d(DName('[') + 2 + ']');
}

// FUNCTION: STARFLEETOP 0x0074472d
DName fn_0074472d()
{
	DName quoted = DName('`') + fn_00741e8c();
	return quoted + '\'';
}

// FUNCTION: STARFLEETOP 0x00744765
DName fn_00744765()
{
	return fn_0074414b(DName(), 0, DName(), 1);
}

// FUNCTION: STARFLEETOP 0x00744791
DName fn_00744791()
{
	switch (*g_00c800fc) {
	case 0:
		return DName(2);
	case 'A':
		++g_00c800fc;
		return DName("{flat}");
	default:
		return DName(1);
	}
}

// FUNCTION: STARFLEETOP 0x007447cb
DName fn_007447cb(const DName &name)
{
	DName result(name);
	if (result.fn_00744cf5() && *g_00c800fc) {
		{
			DName prefix = fn_00744955();
			result = prefix + ' ' + result;
		}
		if (result.fn_00744cf5()) {
			if (*g_00c800fc != '@') {
				result.fn_00744fd4("{for ");
				while (result.fn_00744cf5() && *g_00c800fc && *g_00c800fc != '@') {
					DName member = DName('`') + fn_00741bbb();
					result += member + '\'';
					if (*g_00c800fc == '@')
						++g_00c800fc;
					if (result.fn_00744cf5() && *g_00c800fc != '@')
						result.fn_00744fd4("s ");
				}
				if (result.fn_00744cf5()) {
					if (!*g_00c800fc)
						result.fn_007450a4(2);
					result.fn_00744f6f('}');
				}
			}
			if (*g_00c800fc == '@')
				++g_00c800fc;
		}
	} else if (result.fn_00744cf5()) {
		DName truncated = DName(2) + result;
		result = truncated;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x00744955
DName fn_00744955()
{
	return fn_0074414b(DName(), 0, DName(), 0);
}

// FUNCTION: STARFLEETOP 0x00744981
DName fn_00744981(const DName &other)
{
	void *storage = g_00c800e0.fn_00744a09(sizeof(DName), 0);
	DName *name = storage ? ::new (storage) DName : 0;
	DName result = fn_007433a1(name);
	DName prefix = fn_00744955();
	*name = prefix + ' ' + other;
	return result;
}

// FUNCTION: STARFLEETOP 0x007449f0
const char *fn_007449f0(int index)
{
	return (~g_00c8010c & 1) ? g_007bc0b4[index] : g_007bc0b4[index] + 2;
}

// FUNCTION: STARFLEETOP 0x00744a09
void *fn_00744a09_pool::fn_00744a09(unsigned int size, int direct)
{
	size = (size + 7) & ~7U;
	if (direct)
		return allocate(size);
	if (!size)
		size = 1;
	if (remaining < size) {
		// MATCH-ONLY: a separate oversize exit puts the null return before
		// the allocation. With two early returns VC6 emits it after the call.
		if (size > 508)
			goto tooLarge;
		void *storage = g_00c800e0.fn_00744a09(sizeof(Block), 1);
		Block *block = storage ? ::new (storage) Block : 0;
		if (block == 0)
			return 0;
		if (last) {
			last->next = block;
			last = block;
		} else
			first = last = block;
		remaining = 508 - size;
	} else
		remaining -= size;
	return last->bytes + remaining;

tooLarge:
	return 0;
}

// FUNCTION: STARFLEETOP 0x00744a90
DName::DName() throw()
{
	node = 0;
	status = flag4 = flag5 = flag6 = 0;
}

// FUNCTION: STARFLEETOP 0x00744a9a
DName::DName(char ch)
{
	status = flag4 = flag5 = flag6 = 0;
	node = 0;
	if (ch)
		fn_00745266(&ch, 1);
}

// FUNCTION: STARFLEETOP 0x00744abd
DName::DName(const DName &other)
{
	status = other.status;
	flag4 = other.flag4;
	flag5 = other.flag5;
	flag6 = other.flag6;
	node = other.node;
}

// FUNCTION: STARFLEETOP 0x00744b09
DName::DName(DName *other)
{
	if (other) {
		void *storage = g_00c800e0.fn_00744a09(sizeof(fn_00745500_ref), 0);
		node = storage ? ::new (storage) fn_00745500_ref(other) : 0;
		status = node ? 0 : 3;
	} else {
		status = 0;
		node = 0;
	}
	flag4 = flag5 = flag6 = 0;
}

// FUNCTION: STARFLEETOP 0x00744b5f
DName::DName(const char *text)
{
	node = 0;
	status = flag4 = flag5 = flag6 = 0;
	if (text)
		fn_00745266(text, fn_007455e3(text));
}

// FUNCTION: STARFLEETOP 0x00744b89
DName::DName(const char *&src, char delimiter)
{
	int length = 0;
	status = flag4 = flag5 = flag6 = 0;
	node = 0;
	if (src) {
		if (!*src) {
			status = 2;
			return;
		} else {
			const char *start = src;
			while (*src && *src != delimiter) {
				char c = *src;
				if (c != '_' && c != '$' && !(c >= 'a' && c <= 'z') &&
				    !(c >= 'A' && c <= 'Z') && !(c >= '0' && c <= '9') &&
				    !(g_00c8010c & 0x10000)) {
					status = 1;
					return;
				}
				++length;
				++src;
			}
			fn_00745266(start, length);
			if (*src) {
				if (*src++ != delimiter) {
					status = 3;
					node = 0;
				} else
					status = 0;
				return;
			}
		}
		if (!status)
			status = 2;
	} else
		status = 1;
}

// FUNCTION: STARFLEETOP 0x00744c43
DName::DName(unsigned int number)
{
	char buffer[11];
	char *end = buffer + 10;
	node = 0;
	status = flag4 = flag5 = flag6 = 0;
	char *p = end;
	*p = 0;
	do {
		*--p = (char)('0' + number % 10);
		number /= 10;
	} while (number);
	fn_00745266(p, end - p);
}

// FUNCTION: STARFLEETOP 0x00744c93
DName::DName(int code)
{
	status = code == 1 || code == 3 ? code : 0;
	void *storage = g_00c800e0.fn_00744a09(sizeof(fn_00745576_status), 0);
	node = storage ? ::new (storage) fn_00745576_status(code) : 0;
	flag4 = flag5 = flag6 = 0;
	if (!node)
		status = 3;
}

// FUNCTION: STARFLEETOP 0x00744cf5
int DName::fn_00744cf5() const
{
	return !status || status == 2;
}

// FUNCTION: STARFLEETOP 0x00744d09
int DName::fn_00744d09() const
{
	return !node || !fn_00744cf5();
}

// FUNCTION: STARFLEETOP 0x00744d1e
int DName::fn_00744d1e() const
{
	return !fn_00744d09() && flag5;
}

// FUNCTION: STARFLEETOP 0x00744d39
int DName::fn_00744d39() const
{
	return !fn_00744d09() && flag6;
}

// FUNCTION: STARFLEETOP 0x00744d54
int DName::fn_00744d54() const
{
	int count = 0;
	if (!fn_00744d09())
		for (fn_0074538f_node *p = node; p; p = p->next)
			count += p->length();
	return count;
}

// FUNCTION: STARFLEETOP 0x00744d7b
char DName::fn_00744d7b() const
{
	fn_0074538f_node *last = 0;
	if (!fn_00744d09())
		for (fn_0074538f_node *p = node; p; p = p->next)
			if (p->length())
				last = p;
	if (last)
		return last->lastChar();
	return 0;
}

// FUNCTION: STARFLEETOP 0x00744db5
char *DName::fn_00744db5(char *buffer, int count) const
{
	if (!fn_00744d09()) {
		if (!buffer) {
			count = fn_00744d54() + 1;
			buffer = (char *)g_00c800e0.fn_00744a09(count, 0);
			if (!buffer)
				goto done;
		}
		char *out = buffer;
		int remaining = count;
		for (fn_0074538f_node *p = node; p && remaining > 0; p = p->next) {
			int length = p->length();
			if (length) {
				if (remaining - length < 0)
					length = remaining;
				if (p->copy(out, length)) {
					remaining -= length;
					out += length;
				}
			}
		}
		*out = 0;
	} else if (buffer)
		*buffer = 0;
	done:
	return buffer;
}

// FUNCTION: STARFLEETOP 0x00744e4b
DName DName::operator+(char other) const
{
	DName result(*this);
	if (result.fn_00744d09())
		result.fn_00745159(other);
	else
		result.fn_00744f6f(other);
	return result;
}

// FUNCTION: STARFLEETOP 0x00744e8a
DName DName::operator+(const char * other) const
{
	DName result(*this);
	if (result.fn_00744d09())
		result.fn_00745172(other);
	else
		result.fn_00744fd4(other);
	return result;
}

// FUNCTION: STARFLEETOP 0x00744ec9
DName DName::operator+(const DName & other) const
{
	DName result(*this);
	if (result.fn_00744d09())
		result = other;
	else if (other.fn_00744d09())
		result.fn_007450a4(other.status);
	else
		result += other;
	return result;
}

// FUNCTION: STARFLEETOP 0x00744f30
DName DName::operator+(int other) const
{
	DName result(*this);
	if (result.fn_00744d09())
		result.fn_007451ed(other);
	else
		result.fn_007450a4(other);
	return result;
}

// FUNCTION: STARFLEETOP 0x00744f6f
DName &DName::fn_00744f6f(char value)
{
	if (value) {
		if (fn_00744d09())
			fn_00745159(value);
		else if (node = node->fn_0074539c()) {
			void *storage = g_00c800e0.fn_00744a09(sizeof(fn_0074541a_char), 0);
			node->fn_007453f1(storage ? ::new (storage) fn_0074541a_char(value) : 0);
		}
		else
			status = 3;
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x00744fd4
DName &DName::fn_00744fd4(const char * value)
{
	if (value && *value) {
		if (fn_00744d09())
			fn_00745172(value);
		else if (node = node->fn_0074539c())
			node->fn_007453f1(new (0) fn_00745454_text(value, 0));
		else
			status = 3;
	}
	return *this;
}

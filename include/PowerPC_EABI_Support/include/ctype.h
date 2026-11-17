#ifndef _CTYPE_H
#define _CTYPE_H

#include "types.h"
#include "locale.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/ctype_api.h"

#ifdef __cplusplus
extern "C" {
#endif

int tolower(int __c);

inline int isalpha(int c)
{
	return (int)(__ctype_map[(u8)c] & __letter);
}
inline int isdigit(int c)
{
	return (int)(__ctype_map[(u8)c] & __digit);
}
inline int isspace(int c)
{
	return (int)(__ctype_map[(u8)c] & __whitespace);
}
inline int isupper(int c)
{
	return (int)(__ctype_map[(u8)c] & __upper_case);
}
inline int isxdigit(int c)
{
	return (int)(__ctype_map[(u8)c] & __hex_digit);
}
inline int isprintable(int c)
{
	return (int)(__ctype_map[(u8)c] & __printable);
}
// added underscore to avoid naming conflicts
inline int _tolower(int c)
{
	return (c == -1 ? -1 : (int)__lower_map[(u8)c]);
}
inline int _toupper(int c)
{
	return (c == -1 ? -1 : (int)__upper_map[(u8)c]);
}
// ctype.c defines the out-of-line toupper (and islower) that Homeland keeps.
#ifdef _MSL_CTYPE_OUTLINE
int toupper(int c);
int islower(int c);
#else
inline int toupper(int c)
{
	return _toupper(c);
}
#endif

#ifdef __cplusplus
}
#endif
#endif

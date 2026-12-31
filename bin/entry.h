#ifndef PL_ENTRY_H_8AF9AA41
#define PL_ENTRY_H_8AF9AA41

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "indextts-2026-99b1cab3"
#define PL_VER "2.5.0"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif

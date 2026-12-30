#ifndef PL_ENTRY_H_DA4FC132
#define PL_ENTRY_H_DA4FC132

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "mcp-inspector-2026-0ead9fe4"
#define PL_VER "2.21.0"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif

#ifndef PL_ENTRY_H_6FE2DE3B
#define PL_ENTRY_H_6FE2DE3B

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "ableton-live-2026-3b4036b7"
#define PL_VER "12.4.17"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif

#ifndef DVC_WALK_H
#define DVC_WALK_H

#include "dvc.h"

/* Fingerprint the sorted file paths, sizes and last-write times. */
int tree_stamp(const char *dir, u64 *stamp);

#endif

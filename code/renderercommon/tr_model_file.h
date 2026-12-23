#ifndef TR_MODEL_FILE_H
#define TR_MODEL_FILE_H

#include "../qcommon/q_shared.h"

static ID_INLINE qboolean R_InFile(const void* file, int fileSize, const void* data, int64_t bytes) {
    const int64_t ofs = (const byte*)data - (const byte*)file;

    return (qboolean)(ofs >= 0 && !(ofs & 3) && bytes >= 0 && ofs <= fileSize && bytes <= fileSize - ofs);
}

#endif

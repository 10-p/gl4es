#ifndef _GL4ES_FPE_STANDIN_H_
#define _GL4ES_FPE_STANDIN_H_

#include <stdint.h>

// Stand-in programs (LIBGL_ASYNCPROGRAMS): a draw whose fixed-function program is being built is made with one of the
// last ready programs its identity drew with; with none it is skipped. The identity is the application's name for the
// draw (gl4es_drawName), else the one gl4es infers: the textures on the units in use, plus the drawn range of static
// buffers. Textures and buffers enter it by serial, so a name used again after a delete is another identity.

#define STANDIN_SLOTS   (1<<15)     // a power of two, in sets of STANDIN_WAYS slots
#define STANDIN_WAYS    4
#define STANDIN_KEEP    4           // the distinct ready programs kept per identity

typedef struct standin_slot_s {
    uint64_t    key;
    void*       fpe[STANDIN_KEEP];  // the most recent first; NULL past the last
    uint32_t    used;               // the table's clock when the key last drew
} standin_slot_t;

typedef struct standin_s {
    standin_slot_t  tab[STANDIN_SLOTS];
    uint32_t        clock;          // counts the draws recorded
} standin_t;

static inline uint64_t standin_mix(uint64_t h, uint64_t v)
{
    h ^= v + 0x9E3779B97F4A7C15ULL + (h<<6) + (h>>2);
    h *= 0xFF51AFD7ED558CCDULL;
    return h ^ (h>>33);
}

standin_t* standin_new(void);
void standin_free(standin_t* s);
// the ready programs recorded for key (STANDIN_KEEP entries, the most recent first); NULL: none
void** standin_find(standin_t* s, uint64_t key);
void standin_put(standin_t* s, uint64_t key, void* fpe);
// a new texture's or buffer's serial: never 0, unique per object made
unsigned int standin_serial(void);

#endif // _GL4ES_FPE_STANDIN_H_

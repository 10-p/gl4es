#include <stdlib.h>

#include "fpe_standin.h"

standin_t* standin_new(void)
{
    return (standin_t*)calloc(1, sizeof(standin_t));
}

void standin_free(standin_t* s)
{
    free(s);
}

void** standin_find(standin_t* s, uint64_t key)
{
    standin_slot_t* set = &s->tab[(uint32_t)key & (STANDIN_SLOTS-STANDIN_WAYS)];
    for(int i=0; i<STANDIN_WAYS; ++i)
        if(set[i].key==key)
            return set[i].fpe;
    return NULL;
}

// The key's slot in its set, else an empty one, else the one that drew longest ago; fpe goes first in its list.
void standin_put(standin_t* s, uint64_t key, void* fpe)
{
    standin_slot_t* set = &s->tab[(uint32_t)key & (STANDIN_SLOTS-STANDIN_WAYS)];
    standin_slot_t* slot = NULL;
    for(int i=0; i<STANDIN_WAYS && !slot; ++i)
        if(set[i].key==key)
            slot = &set[i];
    if(!slot) {
        slot = &set[0];
        for(int i=0; i<STANDIN_WAYS; ++i) {
            if(!set[i].key) {
                slot = &set[i];
                break;
            }
            if(s->clock-set[i].used > s->clock-slot->used)
                slot = &set[i];
        }
        if(slot->key!=key)
            for(int i=0; i<STANDIN_KEEP; ++i)
                slot->fpe[i] = NULL;
    }
    slot->key = key;
    slot->used = ++s->clock;
    if(slot->fpe[0]==fpe)
        return;
    int i = 1;
    while(i<STANDIN_KEEP-1 && slot->fpe[i] && slot->fpe[i]!=fpe)
        ++i;
    for(; i>0; --i)
        slot->fpe[i] = slot->fpe[i-1];
    slot->fpe[0] = fpe;
}

unsigned int standin_serial(void)
{
    static unsigned int serial = 0;
    if(!++serial)
        ++serial;
    return serial;
}

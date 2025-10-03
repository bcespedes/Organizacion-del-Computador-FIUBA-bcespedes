#ifndef CACHE_H 
#define CACHE_H 


typedef struct CacheLine {
    unsigned    tag;
    bool        isValid;
    bool        isDirty;
    unsigned    lastUsed;
} CacheLine_t;

typedef struct Cache {
    unsigned    cacheSizeBytes;
    unsigned    amountOfSets;
    unsigned    linesPerSet;
    unsigned    bytesPerBlock;
    CacheLine_t ***table;
} Cache_t;


Cache_t *newCache(unsigned cacheSizeBytes, unsigned amountOfSets, unsigned linesPerSet);

int cacheFindLine(Cache_t *cache, unsigned setIndex, unsigned tag);

void destroyCache(Cache_t *cache);


#endif
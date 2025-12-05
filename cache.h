/*
 * cache.h - Cache mechanism for message system
 * 
 * Design Strategy:
 * - Fixed-size message slots (MESSAGE_SIZE bytes each)
 * - Simple array-based cache with linear search
 * - Track usage order for LIFO replacement
 * - Track validity of each cache slot
 * 
 * Alternative designs considered but not used:
 * - Hash table: More complex, overkill for small cache (16 slots)
 * - LRU: Would need more tracking, assignment only asks for LIFO
 */

#ifndef CACHE_H
#define CACHE_H

#include "message.h"
#include "config.h"

// Cache slot structure
typedef struct {
    message_t message;          // The cached message
    int valid;                  // 1 if slot contains valid data, 0 otherwise
    int order;                  // Order of insertion for LIFO tracking
} cache_slot_t;

// Cache structure
typedef struct {
    cache_slot_t slots[CACHE_SIZE];     // Array of cache slots
    int next_order;                      // Counter for tracking insertion order
    replacement_policy_t policy;         // Current replacement policy
} cache_t;

// Cache statistics
typedef struct {
    int hits;                   // Number of cache hits
    int misses;                 // Number of cache misses
    int accesses;               // Total accesses
} cache_stats_t;

// Function prototypes
void cache_init(cache_t* cache, replacement_policy_t policy);
message_t* cache_lookup(cache_t* cache, const char* id, cache_stats_t* stats);
int cache_insert(cache_t* cache, const message_t* msg);
void cache_clear(cache_t* cache);
void cache_print_stats(const cache_stats_t* stats);
double cache_hit_ratio(const cache_stats_t* stats);

#endif // CACHE_H


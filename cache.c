/*
 * cache.c - Cache implementation for message system
 */

#include "cache.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Initialize cache
void cache_init(cache_t* cache, replacement_policy_t policy) {
    if (!cache) return;
    
    // Mark all slots as invalid
    for (int i = 0; i < CACHE_SIZE; i++) {
        cache->slots[i].valid = 0;
        cache->slots[i].order = 0;
    }
    
    cache->next_order = 1;
    cache->policy = policy;
    
    // Seed random number generator for random replacement
    srand(time(NULL));
}

// Look up a message in cache
message_t* cache_lookup(cache_t* cache, const char* id, cache_stats_t* stats) {
    if (!cache || !id) return NULL;
    
    // Update statistics
    if (stats) {
        stats->accesses++;
    }
    
    // Search cache for message
    for (int i = 0; i < CACHE_SIZE; i++) {
        if (cache->slots[i].valid && 
            strcmp(cache->slots[i].message.id, id) == 0) {
            // Cache hit!
            if (stats) {
                stats->hits++;
            }
            return &cache->slots[i].message;
        }
    }
    
    // Cache miss
    if (stats) {
        stats->misses++;
    }
    return NULL;
}

// Find victim slot for replacement
static int find_victim_slot(cache_t* cache) {
    // First, try to find an empty slot
    for (int i = 0; i < CACHE_SIZE; i++) {
        if (!cache->slots[i].valid) {
            return i;
        }
    }
    
    // No empty slots, need to replace
    if (cache->policy == REPLACEMENT_RANDOM) {
        // Random replacement
        return rand() % CACHE_SIZE;
    } else {
        // LIFO replacement - find most recently inserted (highest order)
        int max_order = cache->slots[0].order;
        int victim_idx = 0;
        
        for (int i = 1; i < CACHE_SIZE; i++) {
            if (cache->slots[i].order > max_order) {
                max_order = cache->slots[i].order;
                victim_idx = i;
            }
        }
        
        return victim_idx;
    }
}

// Insert message into cache
int cache_insert(cache_t* cache, const message_t* msg) {
    if (!cache || !msg) return -1;
    
    // Check if message already in cache (update it)
    for (int i = 0; i < CACHE_SIZE; i++) {
        if (cache->slots[i].valid && 
            strcmp(cache->slots[i].message.id, msg->id) == 0) {
            // Update existing entry
            memcpy(&cache->slots[i].message, msg, sizeof(message_t));
            cache->slots[i].order = cache->next_order++;
            return 0;
        }
    }
    
    // Find victim slot
    int victim = find_victim_slot(cache);
    
    // Insert message
    memcpy(&cache->slots[victim].message, msg, sizeof(message_t));
    cache->slots[victim].valid = 1;
    cache->slots[victim].order = cache->next_order++;
    
    return 0;
}

// Clear entire cache
void cache_clear(cache_t* cache) {
    if (!cache) return;
    
    for (int i = 0; i < CACHE_SIZE; i++) {
        cache->slots[i].valid = 0;
        cache->slots[i].order = 0;
    }
    
    cache->next_order = 1;
}

// Print cache statistics
void cache_print_stats(const cache_stats_t* stats) {
    if (!stats) return;
    
    printf("\nCache Statistics:\n");
    printf("  Total Accesses: %d\n", stats->accesses);
    printf("  Cache Hits:     %d\n", stats->hits);
    printf("  Cache Misses:   %d\n", stats->misses);
    printf("  Hit Ratio:      %.2f%%\n", cache_hit_ratio(stats) * 100);
}

// Calculate cache hit ratio
double cache_hit_ratio(const cache_stats_t* stats) {
    if (!stats || stats->accesses == 0) return 0.0;
    return (double)stats->hits / stats->accesses;
}


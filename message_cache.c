/*
 * message_cache.c - Message system with cache integration
 */

#include "message_cache.h"

// Global cache and statistics
cache_t global_cache;
cache_stats_t global_stats = {0, 0, 0};

// Initialize message system with cache
void msg_cache_init(replacement_policy_t policy) {
    cache_init(&global_cache, policy);
    global_stats.hits = 0;
    global_stats.misses = 0;
    global_stats.accesses = 0;
}

// Store message (writes to both cache and disk)
int msg_cache_store(message_t* msg) {
    if (!msg) return -1;
    
    // Store to disk first
    if (store_msg(msg) != 0) {
        return -1;
    }
    
    // Then insert into cache
    cache_insert(&global_cache, msg);
    
    return 0;
}

// Retrieve message (checks cache first, then disk)
message_t* msg_cache_retrieve(const char* id) {
    if (!id) return NULL;
    
    // First, try cache
    message_t* cached = cache_lookup(&global_cache, id, &global_stats);
    if (cached) {
        // Cache hit! Return a copy
        message_t* result = malloc(sizeof(message_t));
        if (result) {
            memcpy(result, cached, sizeof(message_t));
        }
        return result;
    }
    
    // Cache miss - load from disk
    message_t* msg = retrieve_msg(id);
    if (msg) {
        // Insert into cache for future access
        cache_insert(&global_cache, msg);
    }
    
    return msg;
}

// Get cache statistics
cache_stats_t* msg_cache_get_stats(void) {
    return &global_stats;
}

// Reset cache statistics
void msg_cache_reset_stats(void) {
    global_stats.hits = 0;
    global_stats.misses = 0;
    global_stats.accesses = 0;
}

// Clear cache
void msg_cache_clear(void) {
    cache_clear(&global_cache);
}


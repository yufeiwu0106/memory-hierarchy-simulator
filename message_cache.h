/*
 * message_cache.h - Message system with cache integration
 * 
 * This module integrates the cache with the message storage system.
 * It provides the same interface as message.h but with caching enabled.
 */

#ifndef MESSAGE_CACHE_H
#define MESSAGE_CACHE_H

#include "message.h"
#include "cache.h"
#include "config.h"

// Global cache and statistics
extern cache_t global_cache;
extern cache_stats_t global_stats;

// Initialize message system with cache
void msg_cache_init(replacement_policy_t policy);

// Store message (writes to both cache and disk)
int msg_cache_store(message_t* msg);

// Retrieve message (checks cache first, then disk)
message_t* msg_cache_retrieve(const char* id);

// Get cache statistics
cache_stats_t* msg_cache_get_stats(void);

// Reset cache statistics
void msg_cache_reset_stats(void);

// Clear cache
void msg_cache_clear(void);

#endif // MESSAGE_CACHE_H


/*
 * config.h - Configuration for message cache system
 */

#ifndef CONFIG_H
#define CONFIG_H

// Message configuration
#define MESSAGE_SIZE 512        // Fixed size for each message (power of 2)
#define CACHE_SIZE 16           // Number of messages that can be cached

// Page replacement algorithms
typedef enum {
    REPLACEMENT_RANDOM,         // Random replacement
    REPLACEMENT_LIFO           // Last In First Out
} replacement_policy_t;

#endif // CONFIG_H


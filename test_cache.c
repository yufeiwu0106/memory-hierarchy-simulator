/*
 * test_cache.c - Test program for cache functionality
 * 
 * Tests cache mechanisms and page replacement algorithms.
 */

#include "message_cache.h"

void test_basic_cache() {
    printf("=== Test 1: Basic Cache Functionality ===\n");
    
    // Initialize cache with random replacement
    msg_cache_init(REPLACEMENT_RANDOM);
    msg_cache_reset_stats();
    
    // Create and store some messages
    printf("Storing 5 messages...\n");
    for (int i = 0; i < 5; i++) {
        char id[32], content[64];
        snprintf(id, sizeof(id), "test%03d", i);
        snprintf(content, sizeof(content), "Test message number %d", i);
        
        message_t* msg = create_msg(id, "sender", "receiver", content, 0);
        if (msg) {
            msg_cache_store(msg);
            free_msg(msg);
        }
    }
    
    // Retrieve them (should be cache hits)
    printf("Retrieving 5 messages (expect cache hits)...\n");
    for (int i = 0; i < 5; i++) {
        char id[32];
        snprintf(id, sizeof(id), "test%03d", i);
        
        message_t* retrieved = msg_cache_retrieve(id);
        if (retrieved) {
            printf("  Retrieved: %s\n", retrieved->id);
            free_msg(retrieved);
        }
    }
    
    cache_print_stats(msg_cache_get_stats());
    printf("\n");
}

void test_cache_overflow() {
    printf("=== Test 2: Cache Overflow (triggers replacement) ===\n");
    
    // Initialize cache with LIFO replacement
    msg_cache_init(REPLACEMENT_LIFO);
    msg_cache_reset_stats();
    
    // Create more messages than cache can hold
    int num_messages = CACHE_SIZE + 5;
    printf("Storing %d messages (cache size = %d)...\n", num_messages, CACHE_SIZE);
    
    for (int i = 0; i < num_messages; i++) {
        char id[32], content[64];
        snprintf(id, sizeof(id), "overflow%03d", i);
        snprintf(content, sizeof(content), "Message %d", i);
        
        message_t* msg = create_msg(id, "sender", "receiver", content, 0);
        if (msg) {
            msg_cache_store(msg);
            free_msg(msg);
        }
    }
    
    // Access all messages
    printf("Accessing all %d messages...\n", num_messages);
    for (int i = 0; i < num_messages; i++) {
        char id[32];
        snprintf(id, sizeof(id), "overflow%03d", i);
        
        message_t* retrieved = msg_cache_retrieve(id);
        if (retrieved) {
            free_msg(retrieved);
        }
    }
    
    cache_print_stats(msg_cache_get_stats());
    printf("Note: Some messages had to be loaded from disk (cache misses)\n");
    printf("\n");
}

void test_replacement_policies() {
    printf("=== Test 3: Comparing Replacement Policies ===\n");
    
    int num_messages = CACHE_SIZE * 2;
    
    // Test with RANDOM replacement
    printf("\n--- Testing RANDOM replacement ---\n");
    msg_cache_init(REPLACEMENT_RANDOM);
    msg_cache_reset_stats();
    
    for (int i = 0; i < num_messages; i++) {
        char id[32], content[64];
        snprintf(id, sizeof(id), "policy%03d", i);
        snprintf(content, sizeof(content), "Message %d", i);
        
        message_t* msg = create_msg(id, "sender", "receiver", content, 0);
        if (msg) {
            msg_cache_store(msg);
            free_msg(msg);
        }
    }
    
    // Access messages in order
    for (int i = 0; i < num_messages; i++) {
        char id[32];
        snprintf(id, sizeof(id), "policy%03d", i);
        message_t* retrieved = msg_cache_retrieve(id);
        if (retrieved) free_msg(retrieved);
    }
    
    cache_stats_t* random_stats = msg_cache_get_stats();
    printf("RANDOM policy results:\n");
    cache_print_stats(random_stats);
    
    // Test with LIFO replacement
    printf("\n--- Testing LIFO replacement ---\n");
    msg_cache_clear();
    msg_cache_init(REPLACEMENT_LIFO);
    msg_cache_reset_stats();
    
    for (int i = 0; i < num_messages; i++) {
        char id[32], content[64];
        snprintf(id, sizeof(id), "lifo%03d", i);
        snprintf(content, sizeof(content), "Message %d", i);
        
        message_t* msg = create_msg(id, "sender", "receiver", content, 0);
        if (msg) {
            msg_cache_store(msg);
            free_msg(msg);
        }
    }
    
    // Access messages in order
    for (int i = 0; i < num_messages; i++) {
        char id[32];
        snprintf(id, sizeof(id), "lifo%03d", i);
        message_t* retrieved = msg_cache_retrieve(id);
        if (retrieved) free_msg(retrieved);
    }
    
    cache_stats_t* lifo_stats = msg_cache_get_stats();
    printf("LIFO policy results:\n");
    cache_print_stats(lifo_stats);
    
    printf("\n");
}

void test_repeated_access() {
    printf("=== Test 4: Repeated Access Pattern ===\n");
    
    msg_cache_init(REPLACEMENT_RANDOM);
    msg_cache_reset_stats();
    
    // Store a few messages
    printf("Storing 3 messages...\n");
    for (int i = 0; i < 3; i++) {
        char id[32], content[64];
        snprintf(id, sizeof(id), "repeat%d", i);
        snprintf(content, sizeof(content), "Repeated message %d", i);
        
        message_t* msg = create_msg(id, "sender", "receiver", content, 0);
        if (msg) {
            msg_cache_store(msg);
            free_msg(msg);
        }
    }
    
    // Access them multiple times
    printf("Accessing each message 5 times...\n");
    for (int round = 0; round < 5; round++) {
        for (int i = 0; i < 3; i++) {
            char id[32];
            snprintf(id, sizeof(id), "repeat%d", i);
            message_t* retrieved = msg_cache_retrieve(id);
            if (retrieved) free_msg(retrieved);
        }
    }
    
    printf("Expected: High cache hit ratio (messages stay in cache)\n");
    cache_print_stats(msg_cache_get_stats());
    printf("\n");
}

int main() {
    printf("Cache System Test Suite\n");
    printf("=======================\n");
    printf("Cache Size: %d messages\n", CACHE_SIZE);
    printf("Message Size: %d bytes\n\n", MESSAGE_SIZE);
    
    // Run all tests
    test_basic_cache();
    test_cache_overflow();
    test_replacement_policies();
    test_repeated_access();
    
    printf("=== All Cache Tests Complete ===\n");
    return 0;
}


/*
 * benchmark.c - Performance benchmark for cache system
 * 
 * Performs 1000 random message accesses and measures cache performance
 * for both RANDOM and LIFO replacement policies.
 */

#include "message_cache.h"

#define NUM_TEST_MESSAGES 100    // Total messages to create
#define NUM_ACCESSES 1000         // Number of random accesses to perform

// Run benchmark with specified policy
void run_benchmark(replacement_policy_t policy, const char* policy_name) {
    printf("\n========================================\n");
    printf("Benchmark: %s Replacement Policy\n", policy_name);
    printf("========================================\n");
    
    // Initialize cache
    msg_cache_init(policy);
    msg_cache_reset_stats();
    
    // Create test messages
    printf("Creating %d test messages...\n", NUM_TEST_MESSAGES);
    for (int i = 0; i < NUM_TEST_MESSAGES; i++) {
        char id[32], sender[64], receiver[64], content[128];
        snprintf(id, sizeof(id), "MSG%05d", i);
        snprintf(sender, sizeof(sender), "sender%d", i % 10);
        snprintf(receiver, sizeof(receiver), "receiver%d", i % 10);
        snprintf(content, sizeof(content), 
                "This is benchmark message number %d with some content", i);
        
        message_t* msg = create_msg(id, sender, receiver, content, i % 2);
        if (msg) {
            msg_cache_store(msg);
            free_msg(msg);
        }
    }
    
    printf("Messages stored to disk.\n");
    
    // Clear cache to start fresh
    msg_cache_clear();
    msg_cache_reset_stats();
    
    printf("Performing %d random accesses...\n", NUM_ACCESSES);
    
    // Seed random number generator
    srand(time(NULL));
    
    // Perform random accesses
    for (int i = 0; i < NUM_ACCESSES; i++) {
        // Pick a random message ID
        int random_msg = rand() % NUM_TEST_MESSAGES;
        char id[32];
        snprintf(id, sizeof(id), "MSG%05d", random_msg);
        
        // Retrieve the message
        message_t* retrieved = msg_cache_retrieve(id);
        if (retrieved) {
            free_msg(retrieved);
        }
        
        // Print progress every 100 accesses
        if ((i + 1) % 100 == 0) {
            printf("  Progress: %d/%d accesses\n", i + 1, NUM_ACCESSES);
        }
    }
    
    // Print results
    printf("\n--- Results for %s ---\n", policy_name);
    cache_stats_t* stats = msg_cache_get_stats();
    cache_print_stats(stats);
    
    // Calculate per-1000 metrics
    printf("\nMetrics per 1000 accesses:\n");
    double scale = 1000.0 / stats->accesses;
    printf("  Cache hits per 1000:   %.1f\n", stats->hits * scale);
    printf("  Cache misses per 1000: %.1f\n", stats->misses * scale);
    printf("  Hit ratio:             %.2f%%\n", cache_hit_ratio(stats) * 100);
}

// Compare two policies side by side
void compare_policies() {
    printf("\n========================================\n");
    printf("Policy Comparison Summary\n");
    printf("========================================\n");
    printf("Test Configuration:\n");
    printf("  Total messages:     %d\n", NUM_TEST_MESSAGES);
    printf("  Cache size:         %d messages\n", CACHE_SIZE);
    printf("  Message size:       %d bytes\n", MESSAGE_SIZE);
    printf("  Random accesses:    %d\n", NUM_ACCESSES);
    printf("  Cache/Total ratio:  %.1f%%\n", 
           (double)CACHE_SIZE / NUM_TEST_MESSAGES * 100);
    
    printf("\nInterpretation:\n");
    printf("- Higher hit ratio = better performance\n");
    printf("- Cache misses require disk access (slower)\n");
    printf("- With cache size << total messages, we expect misses\n");
}

int main() {
    printf("Cache Performance Benchmark\n");
    printf("===========================\n");
    
    // Show configuration
    compare_policies();
    
    // Run benchmarks for both policies
    run_benchmark(REPLACEMENT_RANDOM, "RANDOM");
    run_benchmark(REPLACEMENT_LIFO, "LIFO");
    
    printf("\n========================================\n");
    printf("Benchmark Complete\n");
    printf("========================================\n");
    printf("\nNotes:\n");
    printf("- RANDOM: Evicts random cache entry when full\n");
    printf("- LIFO: Evicts most recently inserted entry when full\n");
    printf("- Performance depends on access pattern\n");
    printf("- Random access pattern tested here\n");
    
    return 0;
}


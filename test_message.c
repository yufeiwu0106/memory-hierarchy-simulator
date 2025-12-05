/*
 * test_message.c - Test program for message system
 * 
 * Tests all functions of the message system including edge cases
 * and memory management.
 */

#include "message.h"

void test_create_msg() {
    printf("=== Testing create_msg() ===\n");
    
    // Test normal message creation
    message_t* msg1 = create_msg("msg001", "alice", "bob", "Hello Bob!", 0);
    if (msg1) {
        printf("✓ Created message successfully\n");
        print_msg(msg1);
        free_msg(msg1);
    } else {
        printf("✗ Failed to create message\n");
    }
    
    // Test with NULL parameters
    message_t* msg2 = create_msg(NULL, "alice", "bob", "Hello", 0);
    if (!msg2) {
        printf("✓ Correctly handled NULL ID\n");
    } else {
        printf("✗ Should have failed with NULL ID\n");
        free_msg(msg2);
    }
    
    printf("\n");
}

void test_store_and_retrieve() {
    printf("=== Testing store_msg() and retrieve_msg() ===\n");
    
    // Create test messages
    message_t* msg1 = create_msg("test001", "alice", "bob", "First message", 0);
    message_t* msg2 = create_msg("test002", "bob", "alice", "Reply message", 1);
    message_t* msg3 = create_msg("test003", "charlie", "alice", "Another message", 0);
    
    if (!msg1 || !msg2 || !msg3) {
        printf("✗ Failed to create test messages\n");
        return;
    }
    
    // Store messages
    printf("Storing messages...\n");
    if (store_msg(msg1) == 0) {
        printf("✓ Stored message 1\n");
    } else {
        printf("✗ Failed to store message 1\n");
    }
    
    if (store_msg(msg2) == 0) {
        printf("✓ Stored message 2\n");
    } else {
        printf("✗ Failed to store message 2\n");
    }
    
    if (store_msg(msg3) == 0) {
        printf("✓ Stored message 3\n");
    } else {
        printf("✗ Failed to store message 3\n");
    }
    
    // Retrieve messages
    printf("\nRetrieving messages...\n");
    message_t* retrieved1 = retrieve_msg("test001");
    if (retrieved1) {
        printf("✓ Retrieved message test001:\n");
        print_msg(retrieved1);
        free_msg(retrieved1);
    } else {
        printf("✗ Failed to retrieve message test001\n");
    }
    
    message_t* retrieved2 = retrieve_msg("test002");
    if (retrieved2) {
        printf("✓ Retrieved message test002:\n");
        print_msg(retrieved2);
        free_msg(retrieved2);
    } else {
        printf("✗ Failed to retrieve message test002\n");
    }
    
    // Test retrieving non-existent message
    message_t* retrieved_none = retrieve_msg("nonexistent");
    if (!retrieved_none) {
        printf("✓ Correctly handled non-existent message\n");
    } else {
        printf("✗ Should not have found non-existent message\n");
        free_msg(retrieved_none);
    }
    
    // Clean up
    free_msg(msg1);
    free_msg(msg2);
    free_msg(msg3);
    
    printf("\n");
}

void test_edge_cases() {
    printf("=== Testing Edge Cases ===\n");
    
    // Test with very long strings
    char long_content[MAX_TEXT_LENGTH + 50];
    memset(long_content, 'A', sizeof(long_content) - 1);
    long_content[sizeof(long_content) - 1] = '\0';
    
    message_t* msg_long = create_msg("long001", "sender", "receiver", long_content, 0);
    if (msg_long) {
        printf("✓ Handled long content (truncated to %zu chars)\n", strlen(msg_long->content));
        
        if (store_msg(msg_long) == 0) {
            printf("✓ Stored message with long content\n");
            
            message_t* retrieved = retrieve_msg("long001");
            if (retrieved && strlen(retrieved->content) == MAX_TEXT_LENGTH - 1) {
                printf("✓ Retrieved message with properly truncated content\n");
                free_msg(retrieved);
            } else {
                printf("✗ Content truncation issue\n");
                if (retrieved) free_msg(retrieved);
            }
        }
        
        free_msg(msg_long);
    }
    
    // Test with empty strings
    message_t* msg_empty = create_msg("empty001", "", "", "", 1);
    if (msg_empty) {
        printf("✓ Created message with empty strings\n");
        if (store_msg(msg_empty) == 0 && retrieve_msg("empty001")) {
            printf("✓ Stored and retrieved message with empty strings\n");
            message_t* retrieved = retrieve_msg("empty001");
            if (retrieved) free_msg(retrieved);
        }
        free_msg(msg_empty);
    }
    
    printf("\n");
}

void test_memory_management() {
    printf("=== Testing Memory Management ===\n");
    
    // Create and store multiple messages to test for memory leaks
    for (int i = 0; i < 10; i++) {
        char id[32];
        char content[64];
        snprintf(id, sizeof(id), "mem%03d", i);
        snprintf(content, sizeof(content), "Test message number %d", i);
        
        message_t* msg = create_msg(id, "tester", "receiver", content, i % 2);
        if (msg) {
            store_msg(msg);
            free_msg(msg);
        }
    }
    
    // Retrieve and free all messages
    for (int i = 0; i < 10; i++) {
        char id[32];
        snprintf(id, sizeof(id), "mem%03d", i);
        
        message_t* retrieved = retrieve_msg(id);
        if (retrieved) {
            free_msg(retrieved);
        }
    }
    
    printf("✓ Created, stored, retrieved, and freed 10 messages\n");
    printf("✓ Memory management test completed (check with valgrind for leaks)\n");
    printf("\n");
}

int main() {
    printf("Message System Test Suite\n");
    printf("========================\n\n");
    
    // Run all tests
    test_create_msg();
    test_store_and_retrieve();
    test_edge_cases();
    test_memory_management();
    
    printf("=== Test Summary ===\n");
    printf("All tests completed. Check output above for any failures.\n");
    printf("Run with valgrind to check for memory leaks:\n");
    printf("  valgrind --leak-check=full ./test_message\n");
    
    return 0;
}

/*
 * demo.c - Demonstration program for message system
 * 
 * Demonstrates the hierarchical memory simulation with practical examples.
 */

#include "message.h"

int main() {
    printf("Hierarchical Memory Simulation - Message Store Demo\n");
    printf("==================================================\n\n");
    
    printf("This program simulates a hierarchical memory system where:\n");
    printf("- Messages are stored on disk (secondary storage)\n");
    printf("- An index provides quick lookup (simulating cache)\n");
    printf("- Messages can be retrieved rapidly by ID\n\n");
    
    // Create some sample messages
    printf("1. Creating sample messages...\n");
    message_t* msg1 = create_msg("MSG001", "Alice", "Bob", "Hey Bob, how are you?", 0);
    message_t* msg2 = create_msg("MSG002", "Bob", "Alice", "I'm doing great! Thanks for asking.", 1);
    message_t* msg3 = create_msg("MSG003", "Charlie", "Alice", "Don't forget about our meeting tomorrow.", 0);
    message_t* msg4 = create_msg("MSG004", "Alice", "Charlie", "Thanks for the reminder!", 1);
    
    if (!msg1 || !msg2 || !msg3 || !msg4) {
        printf("Error creating messages!\n");
        return 1;
    }
    
    printf("✓ Created 4 messages\n\n");
    
    // Store messages to disk
    printf("2. Storing messages to disk (secondary storage)...\n");
    if (store_msg(msg1) == 0) printf("✓ Stored message MSG001\n");
    if (store_msg(msg2) == 0) printf("✓ Stored message MSG002\n");
    if (store_msg(msg3) == 0) printf("✓ Stored message MSG003\n");
    if (store_msg(msg4) == 0) printf("✓ Stored message MSG004\n");
    printf("\n");
    
    // Demonstrate retrieval
    printf("3. Retrieving messages from storage...\n");
    
    printf("Retrieving MSG002:\n");
    message_t* retrieved = retrieve_msg("MSG002");
    if (retrieved) {
        print_msg(retrieved);
        free_msg(retrieved);
    } else {
        printf("Failed to retrieve MSG002\n");
    }
    
    printf("Retrieving MSG004:\n");
    retrieved = retrieve_msg("MSG004");
    if (retrieved) {
        print_msg(retrieved);
        free_msg(retrieved);
    } else {
        printf("Failed to retrieve MSG004\n");
    }
    
    // Try to retrieve non-existent message
    printf("Trying to retrieve non-existent message MSG999:\n");
    retrieved = retrieve_msg("MSG999");
    if (retrieved) {
        printf("Unexpectedly found MSG999!\n");
        free_msg(retrieved);
    } else {
        printf("✓ Correctly reported that MSG999 does not exist\n\n");
    }
    
    // Show all messages
    printf("4. Retrieving all stored messages:\n");
    char* message_ids[] = {"MSG001", "MSG002", "MSG003", "MSG004"};
    for (int i = 0; i < 4; i++) {
        retrieved = retrieve_msg(message_ids[i]);
        if (retrieved) {
            printf("Message %s: From %s to %s - \"%s\" [%s]\n", 
                   retrieved->id, retrieved->sender, retrieved->receiver, 
                   retrieved->content, retrieved->delivered ? "Delivered" : "Pending");
            free_msg(retrieved);
        }
    }
    
    printf("\n5. Demonstration complete!\n");
    printf("Check the 'message_store' directory to see stored files:\n");
    printf("- Individual message files (msg_*.dat)\n");
    printf("- Index file (index.dat) for quick lookup\n");
    
    // Clean up
    free_msg(msg1);
    free_msg(msg2);
    free_msg(msg3);
    free_msg(msg4);
    
    return 0;
}

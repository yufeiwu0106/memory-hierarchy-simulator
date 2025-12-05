/*
 * message.h - Message data structure and function declarations
 * 
 * Defines the message structure and functions for a hierarchical memory
 * simulation with disk-based message storage.
 */

#ifndef MESSAGE_H
#define MESSAGE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEXT_LENGTH 256
#define MAX_ID_LENGTH 32
#define MESSAGE_STORE_DIR "message_store"
#define INDEX_FILE "message_store/index.dat"

/*
 * Message structure
 * Contains all required fields for the message system
 */
typedef struct {
    char id[MAX_ID_LENGTH];           // unique identifier
    time_t time_sent;                 // time when message was sent
    char sender[MAX_TEXT_LENGTH];     // sender name/info
    char receiver[MAX_TEXT_LENGTH];   // receiver name/info
    char content[MAX_TEXT_LENGTH];    // message content
    int delivered;                    // delivery flag (0 = not delivered, 1 = delivered)
} message_t;

/*
 * Index entry for quick message lookup
 * Maps message ID to its file location
 */
typedef struct {
    char id[MAX_ID_LENGTH];
    char filename[64];
} index_entry_t;

/* Function declarations */

/*
 * create_msg - Create a new message with given parameters
 * Returns: pointer to newly allocated message, NULL on error
 */
message_t* create_msg(const char* id, const char* sender, const char* receiver, 
                      const char* content, int delivered);

/*
 * store_msg - Store message to disk
 * Returns: 0 on success, -1 on error
 */
int store_msg(message_t* msg);

/*
 * retrieve_msg - Retrieve message by ID from disk
 * Returns: pointer to message if found, NULL if not found or error
 */
message_t* retrieve_msg(const char* id);

/*
 * free_msg - Free memory allocated for a message
 */
void free_msg(message_t* msg);

/*
 * print_msg - Print message details (for testing)
 */
void print_msg(message_t* msg);

/*
 * init_message_store - Initialize the message store directory and index
 * Returns: 0 on success, -1 on error
 */
int init_message_store(void);

#endif /* MESSAGE_H */

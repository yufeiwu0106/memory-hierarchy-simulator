/*
 * message.c - Message system implementation
 * 
 * Implements a hierarchical memory simulation with disk-based message storage.
 * Messages are stored on disk and can be quickly retrieved using an index.
 */

#include "message.h"
#include <sys/stat.h>

/*
 * create_msg - Create a new message with given parameters
 */
message_t* create_msg(const char* id, const char* sender, const char* receiver, 
                      const char* content, int delivered) {
    if (!id || !sender || !receiver || !content) {
        return NULL;
    }
    
    // Allocate memory for new message
    message_t* msg = malloc(sizeof(message_t));
    if (!msg) {
        return NULL;
    }
    
    // Copy data into message structure
    strncpy(msg->id, id, MAX_ID_LENGTH - 1);
    msg->id[MAX_ID_LENGTH - 1] = '\0';
    
    strncpy(msg->sender, sender, MAX_TEXT_LENGTH - 1);
    msg->sender[MAX_TEXT_LENGTH - 1] = '\0';
    
    strncpy(msg->receiver, receiver, MAX_TEXT_LENGTH - 1);
    msg->receiver[MAX_TEXT_LENGTH - 1] = '\0';
    
    strncpy(msg->content, content, MAX_TEXT_LENGTH - 1);
    msg->content[MAX_TEXT_LENGTH - 1] = '\0';
    
    msg->delivered = delivered;
    msg->time_sent = time(NULL);
    
    return msg;
}

/*
 * init_message_store - Initialize the message store directory and index
 */
int init_message_store(void) {
    struct stat st = {0};
    
    // Create message store directory if it doesn't exist
    if (stat(MESSAGE_STORE_DIR, &st) == -1) {
        if (mkdir(MESSAGE_STORE_DIR, 0700) != 0) {
            perror("mkdir");
            return -1;
        }
    }
    
    return 0;
}

/*
 * store_msg - Store message to disk with index for quick retrieval
 */
int store_msg(message_t* msg) {
    if (!msg) {
        return -1;
    }
    
    // Initialize message store if needed
    if (init_message_store() != 0) {
        return -1;
    }
    
    // Create filename based on message ID
    char filename[128];
    snprintf(filename, sizeof(filename), "%s/msg_%s.dat", MESSAGE_STORE_DIR, msg->id);
    
    // Write message to file
    FILE* file = fopen(filename, "wb");
    if (!file) {
        perror("fopen");
        return -1;
    }
    
    if (fwrite(msg, sizeof(message_t), 1, file) != 1) {
        perror("fwrite");
        fclose(file);
        return -1;
    }
    
    fclose(file);
    
    // Update index file for quick lookup
    FILE* index_file = fopen(INDEX_FILE, "a");
    if (!index_file) {
        perror("fopen index");
        return -1;
    }
    
    index_entry_t entry;
    strncpy(entry.id, msg->id, MAX_ID_LENGTH - 1);
    entry.id[MAX_ID_LENGTH - 1] = '\0';
    snprintf(entry.filename, sizeof(entry.filename), "msg_%s.dat", msg->id);
    
    if (fwrite(&entry, sizeof(index_entry_t), 1, index_file) != 1) {
        perror("fwrite index");
        fclose(index_file);
        return -1;
    }
    
    fclose(index_file);
    return 0;
}

/*
 * retrieve_msg - Retrieve message by ID from disk using index
 */
message_t* retrieve_msg(const char* id) {
    if (!id) {
        return NULL;
    }
    
    // First, look up the message in the index
    FILE* index_file = fopen(INDEX_FILE, "rb");
    if (!index_file) {
        // Index file doesn't exist, no messages stored yet
        return NULL;
    }
    
    index_entry_t entry;
    char target_filename[128] = {0};
    int found = 0;
    
    // Search through index for matching ID
    while (fread(&entry, sizeof(index_entry_t), 1, index_file) == 1) {
        if (strcmp(entry.id, id) == 0) {
            snprintf(target_filename, sizeof(target_filename), "%s/%s", 
                    MESSAGE_STORE_DIR, entry.filename);
            found = 1;
            break;
        }
    }
    
    fclose(index_file);
    
    if (!found) {
        return NULL;
    }
    
    // Read message from the found file
    FILE* msg_file = fopen(target_filename, "rb");
    if (!msg_file) {
        perror("fopen message file");
        return NULL;
    }
    
    message_t* msg = malloc(sizeof(message_t));
    if (!msg) {
        fclose(msg_file);
        return NULL;
    }
    
    if (fread(msg, sizeof(message_t), 1, msg_file) != 1) {
        perror("fread message");
        free(msg);
        fclose(msg_file);
        return NULL;
    }
    
    fclose(msg_file);
    return msg;
}

/*
 * free_msg - Free memory allocated for a message
 */
void free_msg(message_t* msg) {
    if (msg) {
        free(msg);
    }
}

/*
 * print_msg - Print message details (for testing)
 */
void print_msg(message_t* msg) {
    if (!msg) {
        printf("Message is NULL\n");
        return;
    }
    
    printf("Message Details:\n");
    printf("  ID: %s\n", msg->id);
    printf("  From: %s\n", msg->sender);
    printf("  To: %s\n", msg->receiver);
    printf("  Content: %s\n", msg->content);
    printf("  Time sent: %s", ctime(&msg->time_sent));
    printf("  Delivered: %s\n", msg->delivered ? "Yes" : "No");
    printf("\n");
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mcoderv.h"

// Global AI instance
MCODERV ai_system;

void print_welcome() {
    printf("\n");
    printf("╔════════════════════════════════════════════════════════╗\n");
    printf("║           MCODERV AI SYSTEM v1.0                       ║\n");
    printf("║     Pure C/C++ AI - No External Libraries              ║\n");
    printf("║     20 Neural Networks | Virtual Processor A200        ║\n");
    printf("╚════════════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("Commands:\n");
    printf("  mcoderv activate          - Activate the AI\n");
    printf("  open new chat             - Start a new chat session\n");
    printf("  list saved chat           - List all saved chats\n");
    printf("  open saved chat <number>  - Open a specific saved chat\n");
    printf("  create file <path>        - Create a new file\n");
    printf("  edit file <path>          - Edit an existing file\n");
    printf("  create zip <name>         - Create ZIP of output files\n");
    printf("  run <command>             - Execute a safe command\n");
    printf("  help                      - Show this help message\n");
    printf("  exit                      - Exit MCODERV\n");
    printf("\n");
}

void print_chat_history() {
    if (ai_system.current_chat.entry_count == 0) {
        return;
    }
    
    printf("\n");
    printf("┌─────────────────────────────────────────────────────────┐\n");
    printf("│                    CHAT HISTORY                         │\n");
    printf("└─────────────────────────────────────────────────────────┘\n");
    
    for (int i = 0; i < ai_system.current_chat.entry_count; i++) {
        printf("\n[You] %s\n", ai_system.current_chat.entries[i].user_input);
        printf("[MCODERV] %s\n", ai_system.current_chat.entries[i].ai_response);
        printf("┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈┈\n");
    }
    
    printf("\nScroll: Use terminal scroll to view older messages\n");
    printf("Total entries: %d\n", ai_system.current_chat.entry_count);
}

void interactive_mode() {
    char input[MAX_TOKEN_LENGTH * 4];
    char output[MAX_TOKEN_LENGTH * 4];
    
    printf("\n[MCODERV] Interactive mode started. Type your message:\n");
    printf("(Type 'exit' to quit, 'history' to see chat history)\n\n");
    
    while (1) {
        printf("You> ");
        
        // Read input
        if (!fgets(input, sizeof(input), stdin)) {
            break;
        }
        
        // Remove newline
        input[strcspn(input, "\n")] = '\0';
        
        // Skip empty input
        if (strlen(trim(input)) == 0) {
            continue;
        }
        
        // Check for special commands
        if (strcmp(input, "exit") == 0 || strcmp(input, "quit") == 0) {
            break;
        }
        
        if (strcmp(input, "history") == 0) {
            print_chat_history();
            continue;
        }
        
        if (strcmp(input, "save chat") == 0) {
            mcoderv_save_chat(&ai_system);
            continue;
        }
        
        // Process input through AI
        mcoderv_process_input(&ai_system, input, output);
        
        // Display response
        printf("\nMCODERV> %s\n\n", output);
    }
}

int main(void) {
    char input_line[MAX_COMMAND_LENGTH];
    
    // Initialize the AI system
    mcoderv_init(&ai_system);
    
    // Print welcome message
    print_welcome();
    
    // Main command loop
    while (1) {
        printf("CMD> ");
        
        if (!fgets(input_line, sizeof(input_line), stdin)) {
            break;
        }
        
        // Remove newline
        input_line[strcspn(input_line, "\n")] = '\0';
        
        // Skip empty input
        char* trimmed = trim(input_line);
        if (strlen(trimmed) == 0) {
            continue;
        }
        
        // Convert to lowercase for comparison
        char cmd_lower[MAX_COMMAND_LENGTH];
        strncpy(cmd_lower, trimmed, sizeof(cmd_lower) - 1);
        cmd_lower[sizeof(cmd_lower) - 1] = '\0';
        to_lowercase(cmd_lower);
        
        // Process commands
        if (strcmp(cmd_lower, "mcoderv activate") == 0 || 
            strcmp(cmd_lower, "activate") == 0) {
            mcoderv_activate(&ai_system);
            interactive_mode();
        }
        else if (strcmp(cmd_lower, "open new chat") == 0 ||
                 strcmp(cmd_lower, "new chat") == 0) {
            if (!ai_system.is_active) {
                printf("[MCODERV] Please activate AI first with 'mcoderv activate'\n");
            } else {
                mcoderv_new_chat(&ai_system);
            }
        }
        else if (strcmp(cmd_lower, "list saved chat") == 0 ||
                 strcmp(cmd_lower, "list chat") == 0) {
            if (!ai_system.is_active) {
                printf("[MCODERV] Please activate AI first with 'mcoderv activate'\n");
            } else {
                mcoderv_list_chats(&ai_system);
            }
        }
        else if (strncmp(cmd_lower, "open saved chat ", 16) == 0) {
            if (!ai_system.is_active) {
                printf("[MCODERV] Please activate AI first with 'mcoderv activate'\n");
            } else {
                int chat_id = atoi(cmd_lower + 16);
                mcoderv_load_chat(&ai_system, chat_id);
            }
        }
        else if (strncmp(cmd_lower, "create file ", 12) == 0) {
            if (!ai_system.is_active) {
                printf("[MCODERV] Please activate AI first with 'mcoderv activate'\n");
            } else {
                char path[MAX_PATH_LENGTH];
                printf("Enter file path: ");
                if (fgets(path, sizeof(path), stdin)) {
                    path[strcspn(path, "\n")] = '\0';
                    
                    char content[MAX_FILE_SIZE];
                    printf("Enter file content (end with empty line):\n");
                    content[0] = '\0';
                    
                    while (fgets(input_line, sizeof(input_line), stdin)) {
                        input_line[strcspn(input_line, "\n")] = '\0';
                        if (strlen(trim(input_line)) == 0) break;
                        
                        strcat(content, input_line);
                        strcat(content, "\n");
                    }
                    
                    mcoderv_create_file(&ai_system, trim(path), content);
                }
            }
        }
        else if (strncmp(cmd_lower, "edit file ", 10) == 0) {
            if (!ai_system.is_active) {
                printf("[MCODERV] Please activate AI first with 'mcoderv activate'\n");
            } else {
                char path[MAX_PATH_LENGTH];
                strncpy(path, trimmed + 10, sizeof(path) - 1);
                
                char content[MAX_FILE_SIZE];
                printf("Enter new content (end with empty line):\n");
                content[0] = '\0';
                
                while (fgets(input_line, sizeof(input_line), stdin)) {
                    input_line[strcspn(input_line, "\n")] = '\0';
                    if (strlen(trim(input_line)) == 0) break;
                    
                    strcat(content, input_line);
                    strcat(content, "\n");
                }
                
                mcoderv_edit_file(&ai_system, trim(path), content);
            }
        }
        else if (strncmp(cmd_lower, "create zip ", 11) == 0) {
            if (!ai_system.is_active) {
                printf("[MCODERV] Please activate AI first with 'mcoderv activate'\n");
            } else {
                char zip_name[256];
                strncpy(zip_name, trimmed + 11, sizeof(zip_name) - 1);
                mcoderv_create_zip(&ai_system, trim(zip_name));
            }
        }
        else if (strncmp(cmd_lower, "run ", 4) == 0) {
            if (!ai_system.is_active) {
                printf("[MCODERV] Please activate AI first with 'mcoderv activate'\n");
            } else {
                char output[MAX_TOKEN_LENGTH * 4];
                mcoderv_execute_command(&ai_system, trimmed + 4, output);
                printf("%s\n", output);
            }
        }
        else if (strcmp(cmd_lower, "help") == 0) {
            print_welcome();
        }
        else if (strcmp(cmd_lower, "exit") == 0 || strcmp(cmd_lower, "quit") == 0) {
            mcoderv_cleanup(&ai_system);
            printf("\nGoodbye!\n");
            break;
        }
        else {
            // Try to process as AI input if activated
            if (ai_system.is_active) {
                char output[MAX_TOKEN_LENGTH * 4];
                mcoderv_process_input(&ai_system, trimmed, output);
                printf("\nMCODERV> %s\n\n", output);
            } else {
                printf("[MCODERV] Unknown command. Type 'help' for available commands.\n");
                printf("[MCODERV] Or type 'mcoderv activate' to start the AI.\n");
            }
        }
    }
    
    return 0;
}

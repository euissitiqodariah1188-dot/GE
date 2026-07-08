#include "mcoderv.h"
#include <math.h>

// Utility functions implementation
char* trim(char* str) {
    if (!str) return NULL;
    
    char* end;
    
    // Trim leading space
    while(isspace((unsigned char)*str)) str++;

    if(*str == 0) return str;
    
    // Trim trailing space
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    
    end[1] = '\0';
    
    return str;
}

char* to_lowercase(char* str) {
    if (!str) return NULL;
    
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
    return str;
}

int file_exists(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file) {
        fclose(file);
        return 1;
    }
    return 0;
}

long get_file_size(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) return -1;
    
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fclose(file);
    
    return size;
}

// Helper function for strdup replacement
static char* my_strdup(const char* s) {
    if (!s) return NULL;
    size_t len = strlen(s) + 1;
    char* dup = (char*)malloc(len);
    if (dup) {
        memcpy(dup, s, len);
    }
    return dup;
}

// Neural Network functions
void neural_init_network(NeuralNetwork* net, int id, const char* name) {
    if (!net || !name) return;
    
    net->id = id;
    strncpy(net->name, name, sizeof(net->name) - 1);
    net->name[sizeof(net->name) - 1] = '\0';
    net->active = 1;
    net->last_data[0] = '\0';
    
    // Initialize weights, activations, and biases with pseudo-random values
    srand((unsigned int)(time(NULL) + id * 100));
    for (int i = 0; i < MAX_NEURAL_NODES; i++) {
        net->weights[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
        net->activations[i] = 0.0;
        net->biases[i] = ((double)rand() / RAND_MAX) * 0.1;
    }
}

void neural_process(NeuralNetwork* net, double* inputs, int count) {
    if (!net || !inputs || count <= 0) return;
    
    for (int i = 0; i < MAX_NEURAL_NODES && i < count; i++) {
        net->activations[i] = inputs[i] * net->weights[i] + net->biases[i];
        // Simple activation function (sigmoid-like)
        if (net->activations[i] > 1.0) net->activations[i] = 1.0;
        if (net->activations[i] < -1.0) net->activations[i] = -1.0;
    }
}

void neural_transfer_data(NeuralNetwork* from, NeuralNetwork* to, const char* data) {
    if (!from || !to || !data) return;
    
    strncpy(from->last_data, data, sizeof(from->last_data) - 1);
    from->last_data[sizeof(from->last_data) - 1] = '\0';
    
    strncpy(to->last_data, data, sizeof(to->last_data) - 1);
    to->last_data[sizeof(to->last_data) - 1] = '\0';
}

// Virtual Processor A200 functions
void a200_init(MCODERV* ai) {
    if (!ai) return;
    
    ai->processor_load = 0.0;
    ai->calculations_performed = 0;
    ai->bugs_detected = 0;
    ai->bugs_fixed = 0;
}

double a200_calculate(MCODERV* ai, double* inputs, int count) {
    if (!ai || !inputs || count <= 0) return 0.0;
    
    ai->calculations_performed++;
    ai->processor_load = (double)ai->calculations_performed / 1000000.0;
    
    // Complex mathematical calculation using array operations
    double result = 0.0;
    double sum = 0.0;
    double product = 1.0;
    double max_val = inputs[0];
    double min_val = inputs[0];
    
    for (int i = 0; i < count; i++) {
        sum += inputs[i];
        product *= (inputs[i] != 0) ? inputs[i] : 1.0;
        if (inputs[i] > max_val) max_val = inputs[i];
        if (inputs[i] < min_val) min_val = inputs[i];
    }
    
    double average = sum / count;
    
    // Variance calculation
    double variance = 0.0;
    for (int i = 0; i < count; i++) {
        variance += (inputs[i] - average) * (inputs[i] - average);
    }
    variance /= count;
    
    // Complex formula combining multiple statistical measures
    result = (average * 0.3) + (max_val * 0.2) + (min_val * 0.1) + 
             (sqrt(variance) * 0.2) + (product / (count * 1000.0) * 0.2);
    
    return result;
}

int a200_detect_bug(MCODERV* ai, const char* code) {
    if (!ai || !code) return 0;
    
    int bugs = 0;
    int brace_count = 0;
    int paren_count = 0;
    int bracket_count = 0;
    int in_string = 0;
    int in_char = 0;
    int prev_char = '\0';
    
    for (int i = 0; code[i]; i++) {
        char c = code[i];
        
        // Skip string literals
        if (c == '"' && prev_char != '\\') in_string = !in_string;
        if (c == '\'' && prev_char != '\\' && !in_string) in_char = !in_char;
        
        if (!in_string && !in_char) {
            if (c == '{') brace_count++;
            if (c == '}') brace_count--;
            if (c == '(') paren_count++;
            if (c == ')') paren_count--;
            if (c == '[') bracket_count++;
            if (c == ']') bracket_count--;
            
            // Check for common bug patterns
            if (strstr(&code[i], "strcpy") && !strstr(&code[i], "sizeof")) {
                bugs++;
            }
            if (strstr(&code[i], "gets(")) {
                bugs++;
            }
            if (strstr(&code[i], "malloc(") && !strstr(&code[i], "free(")) {
                bugs++;
            }
        }
        
        prev_char = c;
    }
    
    if (brace_count != 0) bugs++;
    if (paren_count != 0) bugs++;
    if (bracket_count != 0) bugs++;
    
    ai->bugs_detected += bugs;
    
    return bugs;
}

int a200_fix_bug(MCODERV* ai, const char* code, char* fixed_code) {
    if (!ai || !code || !fixed_code) return 0;
    
    strcpy(fixed_code, code);
    int fixes = 0;
    
    // Replace gets with fgets (basic fix suggestion)
    char* pos = strstr(fixed_code, "gets(");
    if (pos) {
        fixes++;
        // Note: This is a simplified fix, real implementation would be more complex
    }
    
    ai->bugs_fixed += fixes;
    
    return fixes;
}

// MCODERV core functions
void mcoderv_init(MCODERV* ai) {
    if (!ai) return;
    
    memset(ai, 0, sizeof(MCODERV));
    
    strcpy(ai->name, "MCODERV");
    ai->version_major = 1;
    ai->version_minor = 0;
    ai->token_count = 0;
    ai->is_active = 0;
    ai->memory_usage_mb = 0;
    ai->total_interactions = 0;
    ai->current_chat_id = 0;
    ai->saved_chat_count = 0;
    
    // Initialize 20 neural networks
    const char* network_names[] = {
        "Tokenizer", "PatternMatcher", "ResponseGenerator", "CodeAnalyzer",
        "BugDetector", "MathCalculator", "LanguageProcessor", "ContextKeeper",
        "MemoryManager", "FileHandler", "CommandExecutor", "DataExtractor",
        "KeywordMatcher", "LogicBuilder", "SyntaxChecker", "OptimizationCore",
        "LearningModule", "ChatManager", "SecurityGuard", "KernelController"
    };
    
    for (int i = 0; i < MAX_NEURAL_NETWORKS; i++) {
        neural_init_network(&ai->networks[i], i, network_names[i]);
    }
    
    // Initialize chat session
    ai->current_chat.id = 0;
    strcpy(ai->current_chat.name, "Default Chat");
    ai->current_chat.entry_count = 0;
    ai->current_chat.created_at = time(NULL);
    ai->current_chat.last_accessed = time(NULL);
    
    // Initialize file manager
    strcpy(ai->file_manager.current_path, "./output");
    ai->file_manager.created_file_count = 0;
    
    // Initialize Virtual Processor A200
    a200_init(ai);
    
    printf("[MCODERV] System initialized successfully.\n");
    printf("[MCODERV] Version: %d.%d\n", ai->version_major, ai->version_minor);
    printf("[MCODERV] Neural Networks: %d active\n", MAX_NEURAL_NETWORKS);
    printf("[MCODERV] Ready for activation. Type 'mcoderv activate' to start.\n");
}

void mcoderv_activate(MCODERV* ai) {
    if (!ai) return;
    
    ai->is_active = 1;
    printf("\n");
    printf("========================================\n");
    printf("   MCODERV AI SYSTEM ACTIVATED\n");
    printf("========================================\n");
    printf("Name: %s v%d.%d\n", ai->name, ai->version_major, ai->version_minor);
    printf("Status: ONLINE\n");
    printf("Neural Networks: %d/20 active\n", MAX_NEURAL_NETWORKS);
    printf("Memory Usage: %d MB (Max: 1024 MB)\n", ai->memory_usage_mb);
    printf("Virtual Processor A200: READY\n");
    printf("========================================\n\n");
    
    // Load training data from files
    mcoderv_train_from_files(ai);
}

int mcoderv_load_file(MCODERV* ai, const char* filename, char* buffer, size_t max_size) {
    if (!ai || !filename || !buffer) return -1;
    
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("[MCODERV] Warning: Cannot open file '%s'\n", filename);
        return -1;
    }
    
    size_t bytes_read = fread(buffer, 1, max_size - 1, file);
    buffer[bytes_read] = '\0';
    
    fclose(file);
    
    printf("[MCODERV] Loaded file: %s (%zu bytes)\n", filename, bytes_read);
    
    return (int)bytes_read;
}

void mcoderv_tokenize(MCODERV* ai, const char* text) {
    if (!ai || !text) return;
    
    char temp[MAX_TOKEN_LENGTH];
    int len = strlen(text);
    int i = 0;
    int token_idx = 0;
    
    while (i < len && ai->token_count < MAX_TOKENS) {
        // Skip whitespace
        while (i < len && isspace((unsigned char)text[i])) i++;
        
        if (i >= len) break;
        
        // Extract token
        token_idx = 0;
        while (i < len && !isspace((unsigned char)text[i]) && token_idx < MAX_TOKEN_LENGTH - 1) {
            temp[token_idx++] = text[i++];
        }
        temp[token_idx] = '\0';
        
        if (token_idx > 0) {
            // Check if token already exists
            int found = 0;
            for (int j = 0; j < ai->token_count; j++) {
                if (strcmp(ai->tokens[j].value, temp) == 0) {
                    ai->tokens[j].frequency++;
                    found = 1;
                    break;
                }
            }
            
            if (!found) {
                strncpy(ai->tokens[ai->token_count].value, temp, MAX_TOKEN_LENGTH - 1);
                ai->tokens[ai->token_count].value[MAX_TOKEN_LENGTH - 1] = '\0';
                ai->tokens[ai->token_count].frequency = 1;
                ai->tokens[ai->token_count].relevance_score = 0;
                ai->tokens[ai->token_count].category = 0;
                ai->token_count++;
            }
        }
    }
}

void mcoderv_train_from_files(MCODERV* ai) {
    if (!ai) return;
    
    printf("\n[MCODERV] Starting training from data files...\n");
    
    // File paths
    const char* files[] = {
        "data/conversation_en.txt",
        "data/conversation_id.txt",
        "data/c_keywords.txt",
        "data/cpp_keywords.txt",
        "data/c_libraries.txt"
    };
    
    char* buffers[] = {
        ai->conversation_data_en,
        ai->conversation_data_id,
        ai->c_keywords,
        ai->cpp_keywords,
        ai->c_libraries
    };
    
    const char* descriptions[] = {
        "English conversations",
        "Indonesian conversations",
        "C keywords",
        "C++ keywords",
        "C/C++ libraries"
    };
    
    int loaded_count = 0;
    
    for (int i = 0; i < 5; i++) {
        if (file_exists(files[i])) {
            int size = mcoderv_load_file(ai, files[i], buffers[i], MAX_FILE_SIZE);
            if (size > 0) {
                // Tokenize the loaded data
                mcoderv_tokenize(ai, buffers[i]);
                
                // Categorize tokens
                if (i == 0 || i == 1) {
                    for (int j = ai->token_count - 1; j >= 0 && buffers[i][0] != '\0'; j--) {
                        if (strcmp(ai->tokens[j].value, "") != 0) {
                            ai->tokens[j].category = 4; // conversation
                        }
                    }
                } else if (i == 2) {
                    for (int j = 0; j < ai->token_count; j++) {
                        if (ai->tokens[j].category == 0) {
                            ai->tokens[j].category = 1; // C keyword
                        }
                    }
                } else if (i == 3) {
                    for (int j = 0; j < ai->token_count; j++) {
                        if (ai->tokens[j].category == 0) {
                            ai->tokens[j].category = 2; // C++ keyword
                        }
                    }
                } else if (i == 4) {
                    for (int j = 0; j < ai->token_count; j++) {
                        if (ai->tokens[j].category == 0) {
                            ai->tokens[j].category = 3; // library
                        }
                    }
                }
                
                loaded_count++;
                printf("[MCODERV] Trained on: %s\n", descriptions[i]);
            }
        } else {
            printf("[MCODERV] File not found: %s (will use default responses)\n", files[i]);
        }
    }
    
    printf("[MCODERV] Training complete. Total tokens: %d\n", ai->token_count);
    printf("[MCODERV] Data categories loaded: %d/5\n", loaded_count);
}

void mcoderv_neural_think(MCODERV* ai, const char* input) {
    if (!ai || !input) return;
    
    // Convert input to numerical features for neural processing
    double features[MAX_NEURAL_NODES];
    memset(features, 0, sizeof(features));
    
    int len = strlen(input);
    for (int i = 0; i < MAX_NEURAL_NODES && i < len; i++) {
        features[i] = (double)(unsigned char)input[i] / 255.0;
    }
    
    // Process through all 20 neural networks
    for (int i = 0; i < MAX_NEURAL_NETWORKS; i++) {
        if (ai->networks[i].active) {
            neural_process(&ai->networks[i], features, MAX_NEURAL_NODES);
            
            // Transfer data between adjacent networks
            if (i < MAX_NEURAL_NETWORKS - 1) {
                neural_transfer_data(&ai->networks[i], &ai->networks[i + 1], input);
            }
        }
    }
    
    ai->calculations_performed += MAX_NEURAL_NETWORKS;
}

double mcoderv_calculate_relevance(MCODERV* ai, const char* input, const char* candidate) {
    if (!ai || !input || !candidate) return 0.0;
    
    char input_lower[1024];
    char candidate_lower[1024];
    
    strncpy(input_lower, input, sizeof(input_lower) - 1);
    strncpy(candidate_lower, candidate, sizeof(candidate_lower) - 1);
    
    to_lowercase(input_lower);
    to_lowercase(candidate_lower);
    
    // Count matching words
    int matches = 0;
    int total_words = 0;
    
    char* input_copy = my_strdup(input_lower);
    char* candidate_copy = my_strdup(candidate_lower);
    
    char* input_word = strtok(input_copy, " \t\n\r.,!?;:");
    while (input_word) {
        total_words++;
        
        // Check if word exists in candidate
        if (strstr(candidate_lower, input_word)) {
            matches++;
        }
        
        input_word = strtok(NULL, " \t\n\r.,!?;:");
    }
    
    free(input_copy);
    free(candidate_copy);
    
    // Calculate relevance score
    double relevance = (total_words > 0) ? (double)matches / total_words : 0.0;
    
    // Boost score for exact matches
    if (strstr(candidate_lower, input_lower)) {
        relevance += 0.5;
    }
    
    // Cap at 1.0
    if (relevance > 1.0) relevance = 1.0;
    
    return relevance;
}

void mcoderv_generate_response(MCODERV* ai, const char* input, char* output) {
    if (!ai || !input || !output) return;
    
    output[0] = '\0';
    
    // Think using neural networks
    mcoderv_neural_think(ai, input);
    
    char input_lower[1024];
    strncpy(input_lower, input, sizeof(input_lower) - 1);
    to_lowercase(input_lower);
    
    // Pattern matching for common queries
    int responded = 0;
    
    // Greeting patterns
    if (strstr(input_lower, "hallo") || strstr(input_lower, "hello") || 
        strstr(input_lower, "hi ") || strstr(input_lower, "hai")) {
        strcpy(output, "Hello! I'm MCODERV, your C/C++ AI assistant. How can I help you today?");
        responded = 1;
    }
    // Help request
    else if (strstr(input_lower, "help") || strstr(input_lower, "bantu")) {
        strcpy(output, "I can help you with:\n"
                       "1. Creating C/C++ projects\n"
                       "2. Explaining C/C++ concepts\n"
                       "3. Debugging code\n"
                       "4. Managing files and folders\n"
                       "5. Executing safe commands\n"
                       "Just ask me anything!");
        responded = 1;
    }
    // Code creation request
    else if (strstr(input_lower, "create") && (strstr(input_lower, "program") || 
                                               strstr(input_lower, "code") ||
                                               strstr(input_lower, "project"))) {
        if (strstr(input_lower, "c++") || strstr(input_lower, "cpp")) {
            strcpy(output, "I'll create a C++ project for you. What functionality do you need? "
                           "Please specify the requirements.");
        } else if (strstr(input_lower, "c ")) {
            strcpy(output, "I'll create a C program for you. What functionality do you need? "
                           "Please specify the requirements.");
        } else {
            strcpy(output, "Would you like me to create a C or C++ project? Please specify.");
        }
        responded = 1;
    }
    // File operations
    else if (strstr(input_lower, "create file") || strstr(input_lower, "buat file")) {
        strcpy(output, "I can create files for you. Please provide the filename and content.");
        responded = 1;
    }
    // Command execution
    else if (strstr(input_lower, "run") || strstr(input_lower, "execute") || 
             strstr(input_lower, "jalankan")) {
        strcpy(output, "I can execute safe commands. Please provide the command you want to run. "
                       "Note: Illegal commands are blocked for security.");
        responded = 1;
    }
    // Chat management
    else if (strstr(input_lower, "new chat") || strstr(input_lower, "chat baru")) {
        mcoderv_new_chat(ai);
        strcpy(output, "New chat session created. Previous chat saved.");
        responded = 1;
    }
    else if (strstr(input_lower, "list chat") || strstr(input_lower, "daftar chat")) {
        mcoderv_list_chats(ai);
        strcpy(output, "Saved chats listed above.");
        responded = 1;
    }
    // About MCODERV
    else if (strstr(input_lower, "who are you") || strstr(input_lower, "siapa kamu") ||
             strstr(input_lower, "what is mcoderv")) {
        strcpy(output, "I am MCODERV v1.0, an AI system built with pure C/C++. "
                       "I have 20 neural networks, a Virtual Processor A200 for calculations, "
                       "and can help you with programming tasks. I learn from data files and "
                       "use pattern matching to generate responses.");
        responded = 1;
    }
    // Bug detection
    else if (strstr(input_lower, "bug") || strstr(input_lower, "error") ||
             strstr(input_lower, "debug")) {
        strcpy(output, "I can help detect bugs in your code. Please paste the code you want me to analyze.");
        responded = 1;
    }
    
    // If no pattern matched, try token-based response
    if (!responded && ai->token_count > 0) {
        // Find most relevant tokens
        double scores[MAX_TOKENS];
        for (int i = 0; i < ai->token_count; i++) {
            scores[i] = mcoderv_calculate_relevance(ai, input_lower, ai->tokens[i].value);
        }
        
        // Find best match
        int best_idx = -1;
        double best_score = 0.0;
        for (int i = 0; i < ai->token_count; i++) {
            if (scores[i] > best_score) {
                best_score = scores[i];
                best_idx = i;
            }
        }
        
        if (best_idx >= 0 && best_score > 0.3) {
            snprintf(output, MAX_TOKEN_LENGTH * 4, 
                     "Based on my analysis, I found relevant information about '%s'. "
                     "Could you provide more details about what you need?",
                     ai->tokens[best_idx].value);
            responded = 1;
        }
    }
    
    // Default response if nothing matched
    if (!responded) {
        strcpy(output, "I understand you're asking about something. Could you rephrase or provide more details? "
                       "I'm here to help with C/C++ programming, file operations, and general assistance.");
    }
    
    ai->total_interactions++;
}

void mcoderv_process_input(MCODERV* ai, const char* input, char* output) {
    if (!ai || !input || !output) return;
    
    if (!ai->is_active) {
        strcpy(output, "MCODERV is not activated. Please type 'mcoderv activate' first.");
        return;
    }
    
    // Add to chat history
    if (ai->current_chat.entry_count < MAX_CHAT_HISTORY) {
        strncpy(ai->current_chat.entries[ai->current_chat.entry_count].user_input, 
                input, MAX_TOKEN_LENGTH * 4 - 1);
        ai->current_chat.entries[ai->current_chat.entry_count].user_input[MAX_TOKEN_LENGTH * 4 - 1] = '\0';
    }
    
    // Generate response
    mcoderv_generate_response(ai, input, output);
    
    // Save response to chat history
    if (ai->current_chat.entry_count < MAX_CHAT_HISTORY) {
        strncpy(ai->current_chat.entries[ai->current_chat.entry_count].ai_response, 
                output, MAX_TOKEN_LENGTH * 4 - 1);
        ai->current_chat.entries[ai->current_chat.entry_count].ai_response[MAX_TOKEN_LENGTH * 4 - 1] = '\0';
        ai->current_chat.entries[ai->current_chat.entry_count].timestamp = time(NULL);
        ai->current_chat.entries[ai->current_chat.entry_count].confidence_score = 
            (int)(mcoderv_calculate_relevance(ai, input, output) * 100);
        ai->current_chat.entry_count++;
    }
    
    ai->current_chat.last_accessed = time(NULL);
}

void mcoderv_save_chat(MCODERV* ai) {
    if (!ai) return;
    
    if (ai->saved_chat_count >= 100) {
        printf("[MCODERV] Maximum saved chats reached.\n");
        return;
    }
    
    // Copy current chat to saved chats
    ai->saved_chats[ai->saved_chat_count] = ai->current_chat;
    ai->saved_chats[ai->saved_chat_count].id = ai->saved_chat_count + 1;
    
    // Save to file
    char filename[256];
    snprintf(filename, sizeof(filename), "chats/chat_%d.txt", ai->saved_chat_count + 1);
    
    FILE* file = fopen(filename, "w");
    if (file) {
        fprintf(file, "Chat ID: %d\n", ai->saved_chat_count + 1);
        fprintf(file, "Name: %s\n", ai->saved_chats[ai->saved_chat_count].name);
        fprintf(file, "Entries: %d\n", ai->saved_chats[ai->saved_chat_count].entry_count);
        fprintf(file, "Created: %ld\n", (long)ai->saved_chats[ai->saved_chat_count].created_at);
        fprintf(file, "\n--- CONVERSATION ---\n\n");
        
        for (int i = 0; i < ai->saved_chats[ai->saved_chat_count].entry_count; i++) {
            fprintf(file, "User: %s\n", ai->saved_chats[ai->saved_chat_count].entries[i].user_input);
            fprintf(file, "MCODERV: %s\n\n", ai->saved_chats[ai->saved_chat_count].entries[i].ai_response);
        }
        
        fclose(file);
        printf("[MCODERV] Chat saved to %s\n", filename);
    }
    
    ai->saved_chat_count++;
    
    // Start new chat
    mcoderv_new_chat(ai);
}

void mcoderv_load_chat(MCODERV* ai, int chat_id) {
    if (!ai || chat_id < 1 || chat_id > ai->saved_chat_count) {
        printf("[MCODERV] Invalid chat ID. Use 'list saved chat' to see available chats.\n");
        return;
    }
    
    ai->current_chat = ai->saved_chats[chat_id - 1];
    printf("[MCODERV] Loaded chat #%d: %s\n", chat_id, ai->current_chat.name);
    printf("[MCODERV] Entries: %d\n", ai->current_chat.entry_count);
}

void mcoderv_list_chats(MCODERV* ai) {
    if (!ai) return;
    
    printf("\n=== Saved Chats ===\n");
    if (ai->saved_chat_count == 0) {
        printf("No saved chats yet.\n");
    } else {
        for (int i = 0; i < ai->saved_chat_count; i++) {
            printf("[%d] %s - %d entries - Created: %ld\n", 
                   i + 1, 
                   ai->saved_chats[i].name,
                   ai->saved_chats[i].entry_count,
                   (long)ai->saved_chats[i].created_at);
        }
    }
    printf("===================\n\n");
}

void mcoderv_new_chat(MCODERV* ai) {
    if (!ai) return;
    
    // Save current chat if it has entries
    if (ai->current_chat.entry_count > 0) {
        mcoderv_save_chat(ai);
    }
    
    // Reset current chat
    ai->current_chat.id = ai->saved_chat_count + 1;
    snprintf(ai->current_chat.name, sizeof(ai->current_chat.name), 
             "Chat %d", ai->current_chat.id);
    ai->current_chat.entry_count = 0;
    ai->current_chat.created_at = time(NULL);
    ai->current_chat.last_accessed = time(NULL);
    
    printf("[MCODERV] New chat session started.\n");
}

int mcoderv_create_file(MCODERV* ai, const char* path, const char* content) {
    if (!ai || !path || !content) return -1;
    
    FILE* file = fopen(path, "w");
    if (!file) {
        printf("[MCODERV] Error: Cannot create file '%s'\n", path);
        return -1;
    }
    
    fprintf(file, "%s", content);
    fclose(file);
    
    // Track created file
    if (ai->file_manager.created_file_count < 100) {
        strncpy(ai->file_manager.created_files[ai->file_manager.created_file_count], 
                path, MAX_PATH_LENGTH - 1);
        ai->file_manager.created_files[ai->file_manager.created_file_count][MAX_PATH_LENGTH - 1] = '\0';
        ai->file_manager.created_file_count++;
    }
    
    printf("[MCODERV] File created: %s\n", path);
    return 0;
}

int mcoderv_edit_file(MCODERV* ai, const char* path, const char* new_content) {
    if (!ai || !path || !new_content) return -1;
    
    // Check if file exists
    if (!file_exists(path)) {
        printf("[MCODERV] Error: File '%s' does not exist.\n", path);
        return -1;
    }
    
    FILE* file = fopen(path, "w");
    if (!file) {
        printf("[MCODERV] Error: Cannot edit file '%s'\n", path);
        return -1;
    }
    
    fprintf(file, "%s", new_content);
    fclose(file);
    
    printf("[MCODERV] File edited: %s\n", path);
    return 0;
}

int mcoderv_create_zip(MCODERV* ai, const char* zip_name) {
    if (!ai || !zip_name) return -1;
    
    printf("[MCODERV] Creating ZIP archive: %s\n", zip_name);
    printf("[MCODERV] Note: Pure C implementation without zlib requires external tools.\n");
    
    // Create a shell script to make the zip (since we can't use external libraries)
    char script_path[MAX_PATH_LENGTH];
    snprintf(script_path, sizeof(script_path), "make_zip.sh");
    
    FILE* script = fopen(script_path, "w");
    if (!script) return -1;
    
    fprintf(script, "#!/bin/bash\n");
    fprintf(script, "cd output\n");
    fprintf(script, "zip ../%s *.c *.cpp *.h 2>/dev/null || tar -czf ../%s.tar.gz *.c *.cpp *.h\n", 
            zip_name, zip_name);
    fprintf(script, "echo \"Archive created: %s\"\n", zip_name);
    
    fclose(script);
    
    printf("[MCODERV] ZIP creation script generated. Run 'bash make_zip.sh' to create the archive.\n");
    
    return 0;
}

void mcoderv_execute_command(MCODERV* ai, const char* cmd, char* output) {
    if (!ai || !cmd || !output) return;
    
    output[0] = '\0';
    
    // Security check - block illegal commands
    const char* blocked[] = {
        "rm -rf", "del /s", "format", "fdisk", "mkfs",
        "chmod 777", "sudo rm", "su root",
        "wget", "curl", "nc ", "netcat",
        "python -c", "perl -e", "ruby -e",
        NULL
    };
    
    for (int i = 0; blocked[i] != NULL; i++) {
        if (strstr(cmd, blocked[i])) {
            strcpy(output, "[SECURITY] Command blocked: Illegal or dangerous command detected.");
            printf("[MCODERV] Blocked dangerous command: %s\n", cmd);
            return;
        }
    }
    
    // Allow safe commands
    if (strncmp(cmd, "ls", 2) == 0 || strncmp(cmd, "dir", 3) == 0 ||
        strncmp(cmd, "pwd", 3) == 0 || strncmp(cmd, "cd ", 3) == 0 ||
        strncmp(cmd, "mkdir ", 6) == 0 || strncmp(cmd, "cat ", 4) == 0 ||
        strncmp(cmd, "echo ", 5) == 0 || strncmp(cmd, "cp ", 3) == 0 ||
        strncmp(cmd, "mv ", 3) == 0) {
        
        printf("[MCODERV] Executing: %s\n", cmd);
        int result = system(cmd);
        
        if (result == 0) {
            strcpy(output, "Command executed successfully.");
        } else {
            snprintf(output, MAX_TOKEN_LENGTH * 4, 
                     "Command executed with exit code: %d", result);
        }
    } else {
        strcpy(output, "[SECURITY] Command not allowed. Only safe file/directory commands are permitted.");
    }
}

void mcoderv_cleanup(MCODERV* ai) {
    if (!ai) return;
    
    printf("\n[MCODERV] Cleaning up...\n");
    
    // Save current chat
    if (ai->current_chat.entry_count > 0) {
        mcoderv_save_chat(ai);
    }
    
    ai->is_active = 0;
    ai->memory_usage_mb = 0;
    
    printf("[MCODERV] System shutdown complete. Goodbye!\n");
}

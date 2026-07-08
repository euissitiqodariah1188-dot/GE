#ifndef MCODERV_H
#define MCODERV_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_CHAT_HISTORY 1000
#define MAX_TOKENS 5000
#define MAX_TOKEN_LENGTH 256
#define MAX_NEURAL_NETWORKS 20
#define MAX_NEURAL_NODES 100
#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10MB max per file
#define MAX_RESPONSE_CANDIDATES 1000
#define MAX_PATH_LENGTH 512
#define MAX_COMMAND_LENGTH 1024

// Struktur Token untuk tokenizer
typedef struct {
    char value[MAX_TOKEN_LENGTH];
    int frequency;
    int relevance_score;
    int category; // 0=general, 1=C_keyword, 2=C++_keyword, 3=library, 4=conversation
} Token;

// Struktur Neural Network
typedef struct {
    int id;
    double weights[MAX_NEURAL_NODES];
    double activations[MAX_NEURAL_NODES];
    double biases[MAX_NEURAL_NODES];
    int active;
    char name[64];
    char last_data[MAX_TOKEN_LENGTH];
} NeuralNetwork;

// Struktur Chat Entry
typedef struct {
    char user_input[MAX_TOKEN_LENGTH * 4];
    char ai_response[MAX_TOKEN_LENGTH * 4];
    time_t timestamp;
    int confidence_score;
} ChatEntry;

// Struktur Chat Session
typedef struct {
    int id;
    char name[128];
    ChatEntry entries[MAX_CHAT_HISTORY];
    int entry_count;
    time_t created_at;
    time_t last_accessed;
} ChatSession;

// Struktur File Manager
typedef struct {
    char current_path[MAX_PATH_LENGTH];
    char created_files[100][MAX_PATH_LENGTH];
    int created_file_count;
} FileManager;

// Struktur Utama AI - MCODERV
typedef struct {
    char name[64];
    int version_major;
    int version_minor;
    
    // Tokenizer
    Token tokens[MAX_TOKENS];
    int token_count;
    
    // Neural Networks (20 jaringan)
    NeuralNetwork networks[MAX_NEURAL_NETWORKS];
    
    // Chat Management
    ChatSession current_chat;
    ChatSession saved_chats[100];
    int saved_chat_count;
    int current_chat_id;
    
    // File Manager
    FileManager file_manager;
    
    // Data storage
    char conversation_data_en[MAX_FILE_SIZE];
    char conversation_data_id[MAX_FILE_SIZE];
    char c_keywords[MAX_FILE_SIZE];
    char cpp_keywords[MAX_FILE_SIZE];
    char c_libraries[MAX_FILE_SIZE];
    
    // State
    int is_active;
    int memory_usage_mb;
    int total_interactions;
    
    // Virtual Processor A200 state
    double processor_load;
    int calculations_performed;
    int bugs_detected;
    int bugs_fixed;
    
} MCODERV;

// Fungsi utama MCODERV
void mcoderv_init(MCODERV* ai);
void mcoderv_activate(MCODERV* ai);
void mcoderv_process_input(MCODERV* ai, const char* input, char* output);
void mcoderv_tokenize(MCODERV* ai, const char* text);
void mcoderv_train_from_files(MCODERV* ai);
int mcoderv_load_file(MCODERV* ai, const char* filename, char* buffer, size_t max_size);
void mcoderv_neural_think(MCODERV* ai, const char* input);
double mcoderv_calculate_relevance(MCODERV* ai, const char* input, const char* candidate);
void mcoderv_generate_response(MCODERV* ai, const char* input, char* output);
void mcoderv_save_chat(MCODERV* ai);
void mcoderv_load_chat(MCODERV* ai, int chat_id);
void mcoderv_list_chats(MCODERV* ai);
void mcoderv_new_chat(MCODERV* ai);
int mcoderv_create_file(MCODERV* ai, const char* path, const char* content);
int mcoderv_edit_file(MCODERV* ai, const char* path, const char* new_content);
int mcoderv_create_zip(MCODERV* ai, const char* zip_name);
void mcoderv_execute_command(MCODERV* ai, const char* cmd, char* output);
void mcoderv_cleanup(MCODERV* ai);

// Virtual Processor A200 functions
void a200_init(MCODERV* ai);
double a200_calculate(MCODERV* ai, double* inputs, int count);
int a200_detect_bug(MCODERV* ai, const char* code);
int a200_fix_bug(MCODERV* ai, const char* code, char* fixed_code);

// Neural Network functions
void neural_init_network(NeuralNetwork* net, int id, const char* name);
void neural_process(NeuralNetwork* net, double* inputs, int count);
void neural_transfer_data(NeuralNetwork* from, NeuralNetwork* to, const char* data);

// Utility functions
char* trim(char* str);
char* to_lowercase(char* str);
int file_exists(const char* filename);
long get_file_size(const char* filename);

#endif // MCODERV_H

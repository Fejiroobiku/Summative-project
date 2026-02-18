#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <limits.h>
#include <time.h>  // Added this missing header

#define MAX_COMMAND_LEN 50
#define MAX_COMMANDS 40
#define LOG_FILE "unauthorized_commands.log"
#define COMMANDS_FILE "approved_commands.txt"

// BST Node structure
typedef struct CommandNode {
    char command[MAX_COMMAND_LEN];
    struct CommandNode* left;
    struct CommandNode* right;
} CommandNode;

// Command tree structure
typedef struct {
    CommandNode* root;
    int count;
} CommandTree;

// Global command tree
CommandTree tree = {NULL, 0};

// Function prototypes
CommandNode* create_node(const char* cmd);
CommandNode* insert_command(CommandNode* root, const char* cmd);
CommandNode* build_balanced_tree(char commands[][MAX_COMMAND_LEN], int start, int end);
int read_commands_from_file(const char* filename, char commands[][MAX_COMMAND_LEN]);
void load_approved_commands();
bool search_command(CommandNode* root, const char* cmd);
void execute_command(const char* cmd);
int edit_distance(const char* s1, const char* s2);
void find_closest_match(const char* input);
void log_unauthorized_command(const char* cmd);
void process_command(const char* input);
void inorder_print(CommandNode* root);
void free_tree(CommandNode* root);
int compare_strings(const void* a, const void* b);

// Create a new BST node
CommandNode* create_node(const char* cmd) {
    CommandNode* newNode = (CommandNode*)malloc(sizeof(CommandNode));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    
    strcpy(newNode->command, cmd);
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Insert command into BST (standard insertion)
CommandNode* insert_command(CommandNode* root, const char* cmd) {
    if (root == NULL) {
        return create_node(cmd);
    }
    
    int compare = strcmp(cmd, root->command);
    
    if (compare < 0) {
        root->left = insert_command(root->left, cmd);
    } else if (compare > 0) {
        root->right = insert_command(root->right, cmd);
    }
    // If equal, ignore (no duplicates)
    
    return root;
}

// Build balanced BST from sorted array
CommandNode* build_balanced_tree(char commands[][MAX_COMMAND_LEN], int start, int end) {
    if (start > end) {
        return NULL;
    }
    
    // Get middle element as root
    int mid = (start + end) / 2;
    CommandNode* root = create_node(commands[mid]);
    
    // Recursively build left and right subtrees
    root->left = build_balanced_tree(commands, start, mid - 1);
    root->right = build_balanced_tree(commands, mid + 1, end);
    
    return root;
}

// Read commands from file
int read_commands_from_file(const char* filename, char commands[][MAX_COMMAND_LEN]) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Warning: Could not open commands file. Using default commands.\n");
        
        // Default commands if file doesn't exist
        const char* default_commands[] = {
            "START_UP", "SHUT_DOWN", "STOP_CONVEYOR", "START_CONVEYOR",
            "RESET_ALARM", "EMERGENCY_STOP", "SET_SPEED", "READ_SENSOR",
            "CALIBRATE", "MAINTENANCE_MODE", "PRODUCTION_START", "PRODUCTION_STOP",
            "RESET_COUNTER", "CLEAR_ERROR", "DIAGNOSTICS_RUN"
        };
        
        int count = sizeof(default_commands) / sizeof(default_commands[0]);
        for (int i = 0; i < count; i++) {
            strcpy(commands[i], default_commands[i]);
        }
        return count;
    }
    
    int count = 0;
    char buffer[MAX_COMMAND_LEN];
    
    while (count < MAX_COMMANDS && fgets(buffer, sizeof(buffer), file) != NULL) {
        // Remove newline character
        buffer[strcspn(buffer, "\n")] = '\0';
        buffer[strcspn(buffer, "\r")] = '\0';
        
        // Skip empty lines
        if (strlen(buffer) > 0) {
            strcpy(commands[count], buffer);
            count++;
        }
    }
    
    fclose(file);
    return count;
}

// Comparison function for qsort
int compare_strings(const void* a, const void* b) {
    return strcmp((const char*)a, (const char*)b);
}

// Load and organize approved commands
void load_approved_commands() {
    char commands[MAX_COMMANDS][MAX_COMMAND_LEN];
    int count = read_commands_from_file(COMMANDS_FILE, commands);
    
    if (count == 0) {
        printf("No commands loaded. Using emergency defaults.\n");
        strcpy(commands[0], "EMERGENCY_STOP");
        count = 1;
    }
    
    // Sort commands for balanced tree construction
    qsort(commands, count, MAX_COMMAND_LEN, compare_strings);
    
    // Build balanced BST
    tree.root = build_balanced_tree(commands, 0, count - 1);
    tree.count = count;
    
    printf("Loaded %d approved commands:\n", count);
    printf("Commands: ");
    for (int i = 0; i < count; i++) {
        printf("%s ", commands[i]);
    }
    printf("\n\n");
}

// Search for command in BST
bool search_command(CommandNode* root, const char* cmd) {
    if (root == NULL) {
        return false;
    }
    
    int compare = strcmp(cmd, root->command);
    
    if (compare == 0) {
        return true;
    } else if (compare < 0) {
        return search_command(root->left, cmd);
    } else {
        return search_command(root->right, cmd);
    }
}

// Execute approved command
void execute_command(const char* cmd) {
    printf("\n✅ EXECUTING: %s\n", cmd);
    printf("   Command executed successfully!\n");
    
    // Simulate different command actions
    if (strcmp(cmd, "START_UP") == 0) {
        printf("   System initialized. All systems nominal.\n");
    } else if (strcmp(cmd, "SHUT_DOWN") == 0) {
        printf("   System shutting down safely...\n");
    } else if (strcmp(cmd, "EMERGENCY_STOP") == 0) {
        printf("   ⚠️ EMERGENCY STOP ACTIVATED! All processes halted.\n");
    } else if (strcmp(cmd, "STOP_CONVEYOR") == 0) {
        printf("   Conveyor belt stopped.\n");
    } else if (strcmp(cmd, "START_CONVEYOR") == 0) {
        printf("   Conveyor belt started.\n");
    } else if (strcmp(cmd, "RESET_ALARM") == 0) {
        printf("   Alarm system reset.\n");
    }
}

// Calculate Levenshtein edit distance between two strings
int edit_distance(const char* s1, const char* s2) {
    int len1 = strlen(s1);
    int len2 = strlen(s2);
    
    // Create DP table
    int dp[len1 + 1][len2 + 1];
    
    // Initialize
    for (int i = 0; i <= len1; i++) dp[i][0] = i;
    for (int j = 0; j <= len2; j++) dp[0][j] = j;
    
    // Fill DP table
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            if (s1[i-1] == s2[j-1]) {
                dp[i][j] = dp[i-1][j-1];
            } else {
                dp[i][j] = 1 + (dp[i-1][j] < dp[i][j-1] ? 
                                (dp[i-1][j] < dp[i-1][j-1] ? dp[i-1][j] : dp[i-1][j-1]) :
                                (dp[i][j-1] < dp[i-1][j-1] ? dp[i][j-1] : dp[i-1][j-1]));
            }
        }
    }
    
    return dp[len1][len2];
}

// Find closest matching command
void find_closest_match(const char* input) {
    if (tree.root == NULL) return;
    
    // Need to traverse tree to find closest match
    // For simplicity, we'll do an inorder traversal and track min distance
    CommandNode* stack[100];
    int top = -1;
    CommandNode* current = tree.root;
    
    int min_distance = INT_MAX;
    char closest[MAX_COMMAND_LEN] = "";
    
    // Inorder traversal using stack
    while (current != NULL || top >= 0) {
        while (current != NULL) {
            stack[++top] = current;
            current = current->left;
        }
        
        current = stack[top--];
        
        // Calculate edit distance
        int dist = edit_distance(input, current->command);
        if (dist < min_distance) {
            min_distance = dist;
            strcpy(closest, current->command);
        }
        
        current = current->right;
    }
    
    // Suggest if close enough (distance <= 3 or prefix match)
    if (min_distance <= 3 || 
        (strlen(input) >= 3 && strncmp(input, closest, 3) == 0)) {
        printf("   Did you mean: \033[1m%s\033[0m? (edit distance: %d)\n", 
               closest, min_distance);
    }
}

// Log unauthorized command to file
void log_unauthorized_command(const char* cmd) {
    FILE* log = fopen(LOG_FILE, "a");
    if (log == NULL) {
        printf("   Error: Could not open log file.\n");
        return;
    }
    
    time_t now = time(NULL);
    char* time_str = ctime(&now);
    time_str[strlen(time_str)-1] = '\0';  // Remove newline
    
    fprintf(log, "[%s] Unauthorized command: %s\n", time_str, cmd);
    fclose(log);
    
    printf("   ⚠️  Command rejected and logged for review.\n");
}

// Process user input command
void process_command(const char* input) {
    printf("\n--- Processing command: '%s' ---\n", input);
    
    if (search_command(tree.root, input)) {
        // Exact match
        execute_command(input);
    } else {
        // No exact match - check for near matches
        printf("   ❌ Command '%s' not recognized.\n", input);
        
        // Look for close matches
        find_closest_match(input);
        
        // Log the unauthorized command
        log_unauthorized_command(input);
    }
}

// Print tree inorder (for debugging)
void inorder_print(CommandNode* root) {
    if (root == NULL) return;
    
    inorder_print(root->left);
    printf("%s ", root->command);
    inorder_print(root->right);
}

// Free all tree nodes
void free_tree(CommandNode* root) {
    if (root == NULL) return;
    
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

// Create sample commands file if it doesn't exist
void create_sample_commands_file() {
    FILE* file = fopen(COMMANDS_FILE, "w");
    if (file == NULL) {
        printf("Could not create sample commands file.\n");
        return;
    }
    
    const char* commands[] = {
        "START_UP",
        "SHUT_DOWN",
        "STOP_CONVEYOR",
        "START_CONVEYOR",
        "RESET_ALARM",
        "EMERGENCY_STOP",
        "SET_SPEED",
        "READ_SENSOR",
        "CALIBRATE",
        "MAINTENANCE_MODE",
        "PRODUCTION_START",
        "PRODUCTION_STOP",
        "RESET_COUNTER",
        "CLEAR_ERROR",
        "DIAGNOSTICS_RUN"
    };
    
    for (int i = 0; i < 15; i++) {
        fprintf(file, "%s\n", commands[i]);
    }
    
    fclose(file);
    printf("Created sample commands file: %s\n", COMMANDS_FILE);
}

// Main function
int main() {
    char input[MAX_COMMAND_LEN];
    
    printf("========================================\n");
    printf("  INDUSTRIAL CONTROL TERMINAL SIMULATOR\n");
    printf("========================================\n\n");
    
    // Check if commands file exists, create sample if not
    FILE* test = fopen(COMMANDS_FILE, "r");
    if (test == NULL) {
        create_sample_commands_file();
    } else {
        fclose(test);
    }
    
    // Load approved commands
    load_approved_commands();
    
    printf("Enter commands (or 'QUIT' to exit):\n");
    printf("Commands are case-sensitive. Try typos to test suggestion feature!\n");
    printf("--------------------------------------------------------\n");
    
    // Main command loop
    while (1) {
        printf("\n> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        // Remove newline
        input[strcspn(input, "\n")] = '\0';
        
        // Check for quit command
        if (strcmp(input, "QUIT") == 0 || strcmp(input, "exit") == 0) {
            break;
        }
        
        // Skip empty input
        if (strlen(input) == 0) {
            continue;
        }
        
        // Process the command
        process_command(input);
    }
    
    // Cleanup
    free_tree(tree.root);
    printf("\nTerminal session ended. Memory freed.\n");
    
    return 0;
}
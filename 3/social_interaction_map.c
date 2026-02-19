#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_USERS 20
#define MAX_ID_LEN 10
#define MAX_INPUT 100

// User structure
typedef struct {
    char user_id[MAX_ID_LEN];
    bool active;
} User;

// Graph structure using adjacency matrix
typedef struct {
    User users[MAX_USERS];
    int matrix[MAX_USERS][MAX_USERS];  // Adjacency matrix
    int user_count;
} SocialGraph;

// Initialize the graph
void init_graph(SocialGraph* graph) {
    graph->user_count = 0;
    for (int i = 0; i < MAX_USERS; i++) {
        graph->users[i].active = false;
        for (int j = 0; j < MAX_USERS; j++) {
            graph->matrix[i][j] = 0;
        }
    }
}

// Find user index by ID
int find_user_index(SocialGraph* graph, const char* user_id) {
    for (int i = 0; i < graph->user_count; i++) {
        if (graph->users[i].active && strcmp(graph->users[i].user_id, user_id) == 0) {
            return i;
        }
    }
    return -1;
}

// Add a new user
int add_user(SocialGraph* graph, const char* user_id) {
    // Check if user already exists
    if (find_user_index(graph, user_id) != -1) {
        printf("User %s already exists\n", user_id);
        return -1;
    }
    
    // Check if we've reached max users
    if (graph->user_count >= MAX_USERS) {
        printf("Error: Maximum number of users reached\n");
        return -1;
    }
    
    // Add new user
    strcpy(graph->users[graph->user_count].user_id, user_id);
    graph->users[graph->user_count].active = true;
    graph->user_count++;
    
    printf("User %s added successfully\n", user_id);
    return graph->user_count - 1;
}

// Remove a user
void remove_user(SocialGraph* graph, const char* user_id) {
    int index = find_user_index(graph, user_id);
    
    if (index == -1) {
        printf("User %s not found\n", user_id);
        return;
    }
    
    // Mark user as inactive
    graph->users[index].active = false;
    
    // Remove all edges involving this user
    for (int i = 0; i < graph->user_count; i++) {
        graph->matrix[index][i] = 0;  // Outgoing edges
        graph->matrix[i][index] = 0;  // Incoming edges
    }
    
    printf("User %s removed successfully\n", user_id);
}

// Add an interaction (directed edge)
void add_interaction(SocialGraph* graph, const char* from_user, const char* to_user) {
    int from_idx = find_user_index(graph, from_user);
    int to_idx = find_user_index(graph, to_user);
    
    if (from_idx == -1) {
        printf("Error: Source user '%s' not found\n", from_user);
        return;
    }
    
    if (to_idx == -1) {
        printf("Error: Target user '%s' not found\n", to_user);
        return;
    }
    
    if (from_idx == to_idx) {
        printf("Error: Cannot add self-interaction\n");
        return;
    }
    
    graph->matrix[from_idx][to_idx] = 1;
    printf("Interaction added: %s -> %s\n", from_user, to_user);
}

// Remove an interaction
void remove_interaction(SocialGraph* graph, const char* from_user, const char* to_user) {
    int from_idx = find_user_index(graph, from_user);
    int to_idx = find_user_index(graph, to_user);
    
    if (from_idx == -1 || to_idx == -1) {
        printf("Error: One or both users not found\n");
        return;
    }
    
    if (graph->matrix[from_idx][to_idx] == 1) {
        graph->matrix[from_idx][to_idx] = 0;
        printf("Interaction removed: %s -> %s\n", from_user, to_user);
    } else {
        printf("No interaction exists from %s to %s\n", from_user, to_user);
    }
}

// Display all users a queried user interacts with (outgoing edges)
void display_outgoing(SocialGraph* graph, const char* user_id) {
    int idx = find_user_index(graph, user_id);
    
    if (idx == -1) {
        printf("User %s not found\n", user_id);
        return;
    }
    
    printf("\n=== Users %s interacts with (outgoing) ===\n", user_id);
    bool found = false;
    
    for (int i = 0; i < graph->user_count; i++) {
        if (graph->users[i].active && graph->matrix[idx][i] == 1) {
            printf("  -> %s\n", graph->users[i].user_id);
            found = true;
        }
    }
    
    if (!found) {
        printf("  No outgoing interactions\n");
    }
}

// Display all users that interact with queried user (incoming edges)
void display_incoming(SocialGraph* graph, const char* user_id) {
    int idx = find_user_index(graph, user_id);
    
    if (idx == -1) {
        printf("User %s not found\n", user_id);
        return;
    }
    
    printf("\n=== Users that interact with %s (incoming) ===\n", user_id);
    bool found = false;
    
    for (int i = 0; i < graph->user_count; i++) {
        if (graph->users[i].active && graph->matrix[i][idx] == 1) {
            printf("  %s ->\n", graph->users[i].user_id);
            found = true;
        }
    }
    
    if (!found) {
        printf("  No incoming interactions\n");
    }
}

// Display full user query results
void query_user(SocialGraph* graph, const char* user_id) {
    printf("\n========================================\n");
    printf("QUERY RESULTS FOR USER: %s\n", user_id);
    printf("========================================\n");
    
    display_outgoing(graph, user_id);
    display_incoming(graph, user_id);
    printf("========================================\n");
}

// Display adjacency matrix
void display_adjacency_matrix(SocialGraph* graph) {
    printf("\n=== ADJACENCY MATRIX ===\n");
    printf("     ");
    
    // Print column headers
    for (int i = 0; i < graph->user_count; i++) {
        if (graph->users[i].active) {
            printf("%-5s", graph->users[i].user_id);
        }
    }
    printf("\n");
    
    // Print rows
    for (int i = 0; i < graph->user_count; i++) {
        if (!graph->users[i].active) continue;
        
        printf("%-5s", graph->users[i].user_id);
        
        for (int j = 0; j < graph->user_count; j++) {
            if (!graph->users[j].active) continue;
            
            if (graph->matrix[i][j] == 1) {
                printf(" 1   ");
            } else {
                printf(" 0   ");
            }
        }
        printf("\n");
    }
    printf("========================\n");
}

// Display all active users
void display_users(SocialGraph* graph) {
    printf("\nActive users: ");
    bool first = true;
    
    for (int i = 0; i < graph->user_count; i++) {
        if (graph->users[i].active) {
            if (!first) printf(", ");
            printf("%s", graph->users[i].user_id);
            first = false;
        }
    }
    printf("\n");
}

// Load initial dataset from the problem
void load_initial_dataset(SocialGraph* graph) {
    printf("\nLoading initial interaction dataset...\n");
    
    // Add all users
    add_user(graph, "U101");
    add_user(graph, "U102");
    add_user(graph, "U103");
    add_user(graph, "U104");
    add_user(graph, "U105");
    add_user(graph, "U106");
    add_user(graph, "U107");
    add_user(graph, "U108");
    
    // Add all interactions from the table
    add_interaction(graph, "U101", "U102");
    add_interaction(graph, "U101", "U103");
    add_interaction(graph, "U102", "U104");
    add_interaction(graph, "U103", "U105");
    add_interaction(graph, "U104", "U105");
    add_interaction(graph, "U104", "U106");
    add_interaction(graph, "U105", "U107");
    add_interaction(graph, "U106", "U108");
    
    printf("Initial dataset loaded successfully!\n");
}

// Print help information
void print_help() {
    printf("\n=== COMMANDS ===\n");
    printf("query <user>     - Show all interactions for a user\n");
    printf("matrix           - Display adjacency matrix\n");
    printf("users            - List all active users\n");
    printf("adduser <id>     - Add a new user\n");
    printf("removeuser <id>  - Remove a user\n");
    printf("add <from> <to>  - Add an interaction\n");
    printf("remove <from> <to> - Remove an interaction\n");
    printf("help             - Show this help\n");
    printf("exit/quit        - Exit program\n");
    printf("================\n");
}

// Parse and execute commands
void execute_command(SocialGraph* graph, char* input) {
    char cmd[MAX_INPUT];
    char arg1[MAX_ID_LEN];
    char arg2[MAX_ID_LEN];
    
    // Parse command
    int parsed = sscanf(input, "%s %s %s", cmd, arg1, arg2);
    
    if (strcmp(cmd, "query") == 0 || strcmp(cmd, "q") == 0) {
        if (parsed >= 2) {
            query_user(graph, arg1);
        } else {
            printf("Usage: query <user_id>\n");
        }
    }
    else if (strcmp(cmd, "matrix") == 0 || strcmp(cmd, "m") == 0) {
        display_adjacency_matrix(graph);
    }
    else if (strcmp(cmd, "users") == 0 || strcmp(cmd, "u") == 0) {
        display_users(graph);
    }
    else if (strcmp(cmd, "adduser") == 0 || strcmp(cmd, "au") == 0) {
        if (parsed >= 2) {
            add_user(graph, arg1);
        } else {
            printf("Usage: adduser <user_id>\n");
        }
    }
    else if (strcmp(cmd, "removeuser") == 0 || strcmp(cmd, "ru") == 0) {
        if (parsed >= 2) {
            remove_user(graph, arg1);
        } else {
            printf("Usage: removeuser <user_id>\n");
        }
    }
    else if (strcmp(cmd, "add") == 0 || strcmp(cmd, "a") == 0) {
        if (parsed >= 3) {
            add_interaction(graph, arg1, arg2);
        } else {
            printf("Usage: add <from_user> <to_user>\n");
        }
    }
    else if (strcmp(cmd, "remove") == 0 || strcmp(cmd, "r") == 0) {
        if (parsed >= 3) {
            remove_interaction(graph, arg1, arg2);
        } else {
            printf("Usage: remove <from_user> <to_user>\n");
        }
    }
    else if (strcmp(cmd, "help") == 0 || strcmp(cmd, "h") == 0) {
        print_help();
    }
    else if (strcmp(cmd, "exit") == 0 || strcmp(cmd, "quit") == 0) {
        printf("Exiting program...\n");
        exit(0);
    }
    else if (strlen(cmd) > 0) {
        printf("Unknown command: %s\nType 'help' for available commands\n", cmd);
    }
}

// Main function
int main() {
    SocialGraph graph;
    init_graph(&graph);
    
    char input[MAX_INPUT];
    
    printf("========================================\n");
    printf("  SOCIAL INTERACTION MAPPING TOOL\n");
    printf("  Directed Graph with Adjacency Matrix\n");
    printf("========================================\n");
    
    // Load initial dataset
    load_initial_dataset(&graph);
    
    // Show initial matrix
    display_adjacency_matrix(&graph);
    
    // Interactive command loop
    printf("\nEnter commands (type 'help' for options):\n");
    
    while (1) {
        printf("\n> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        // Remove newline
        input[strcspn(input, "\n")] = '\0';
        
        // Execute command
        execute_command(&graph, input);
    }
    
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_NODES 20
#define MAX_NAME_LEN 10
#define INFINITY INT_MAX

// Structure for a node (server or switch)
typedef struct Node {
    char name[MAX_NAME_LEN];
    bool is_server;  // true for server, false for switch
} Node;

// Structure for an edge in the adjacency list
typedef struct Edge {
    int dest_index;      // Index of destination node
    int latency;         // Latency value
    struct Edge* next;
} Edge;

// Structure for the graph
typedef struct {
    Node nodes[MAX_NODES];
    Edge* adj_lists[MAX_NODES];
    int node_count;
} Graph;

// Structure for Dijkstra's algorithm
typedef struct {
    int distance;
    int previous;
    bool visited;
} DijkstraState;

// Initialize graph
void init_graph(Graph* graph) {
    graph->node_count = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        graph->adj_lists[i] = NULL;
    }
}

// Find node index by name
int find_node_index(Graph* graph, const char* name) {
    for (int i = 0; i < graph->node_count; i++) {
        if (strcmp(graph->nodes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Add a node to the graph
int add_node(Graph* graph, const char* name, bool is_server) {
    if (graph->node_count >= MAX_NODES) {
        printf("Error: Maximum node count reached\n");
        return -1;
    }
    
    // Check if node already exists
    int existing = find_node_index(graph, name);
    if (existing != -1) {
        return existing;  // Return existing index
    }
    
    int index = graph->node_count;
    strcpy(graph->nodes[index].name, name);
    graph->nodes[index].is_server = is_server;
    graph->node_count++;
    
    return index;
}

// Add a bidirectional edge
void add_edge(Graph* graph, const char* src_name, const char* dest_name, int latency, bool bidirectional) {
    int src_index = find_node_index(graph, src_name);
    int dest_index = find_node_index(graph, dest_name);
    
    if (src_index == -1) {
        printf("Error: Source node '%s' not found\n", src_name);
        return;
    }
    if (dest_index == -1) {
        printf("Error: Destination node '%s' not found\n", dest_name);
        return;
    }
    
    // Add edge from src to dest
    Edge* new_edge = (Edge*)malloc(sizeof(Edge));
    new_edge->dest_index = dest_index;
    new_edge->latency = latency;
    new_edge->next = graph->adj_lists[src_index];
    graph->adj_lists[src_index] = new_edge;
    
    // If bidirectional, add edge from dest to src
    if (bidirectional) {
        Edge* back_edge = (Edge*)malloc(sizeof(Edge));
        back_edge->dest_index = src_index;
        back_edge->latency = latency;
        back_edge->next = graph->adj_lists[dest_index];
        graph->adj_lists[dest_index] = back_edge;
    }
}

// Build the network topology from the problem statement
void build_network_topology(Graph* graph) {
    printf("Building network topology...\n");
    
    // Add servers (all are servers unless specified as switch)
    add_node(graph, "S1", true);
    add_node(graph, "S2", true);
    add_node(graph, "S3", true);
    add_node(graph, "S4", true);
    add_node(graph, "S5", true);
    add_node(graph, "S6", true);
    add_node(graph, "X", false);  // Switch X
    
    // Add all links (bidirectional unless stated)
    add_edge(graph, "S1", "S2", 8, true);      // S1 --8-- S2
    add_edge(graph, "S1", "S4", 20, true);     // S1 --20-- S4
    add_edge(graph, "S2", "S3", 7, true);      // S2 --7-- S3
    add_edge(graph, "S3", "S6", 12, true);     // S3 --12-- S6
    add_edge(graph, "S4", "S5", 4, true);      // S4 --4-- S5
    add_edge(graph, "S5", "S6", 6, true);      // S5 --6-- S6
    add_edge(graph, "S2", "X", 3, true);       // S2 --3-- Switch X
    add_edge(graph, "X", "S5", 5, true);       // Switch X --5-- S5
    
    printf("Network topology built with %d nodes\n", graph->node_count);
}

// Display the network topology
void display_topology(Graph* graph) {
    printf("\n=== Network Topology ===\n");
    for (int i = 0; i < graph->node_count; i++) {
        printf("%s (%s) -> ", 
               graph->nodes[i].name, 
               graph->nodes[i].is_server ? "Server" : "Switch");
        
        Edge* current = graph->adj_lists[i];
        if (current == NULL) {
            printf("No connections");
        } else {
            while (current != NULL) {
                printf("%s(%d ms) ", 
                       graph->nodes[current->dest_index].name, 
                       current->latency);
                current = current->next;
            }
        }
        printf("\n");
    }
    printf("========================\n\n");
}

// Find unvisited node with minimum distance
int min_distance_node(DijkstraState state[], int node_count) {
    int min_dist = INFINITY;
    int min_index = -1;
    
    for (int i = 0; i < node_count; i++) {
        if (!state[i].visited && state[i].distance < min_dist) {
            min_dist = state[i].distance;
            min_index = i;
        }
    }
    
    return min_index;
}

// Dijkstra's algorithm implementation
void dijkstra(Graph* graph, int start_index, int end_index) {
    if (start_index == -1 || end_index == -1) {
        printf("Error: Invalid source or destination node\n");
        return;
    }
    
    DijkstraState state[MAX_NODES];
    
    // Initialize state
    for (int i = 0; i < graph->node_count; i++) {
        state[i].distance = INFINITY;
        state[i].previous = -1;
        state[i].visited = false;
    }
    
    // Distance to source is 0
    state[start_index].distance = 0;
    
    // Main Dijkstra loop
    for (int count = 0; count < graph->node_count - 1; count++) {
        int u = min_distance_node(state, graph->node_count);
        
        if (u == -1) break;  // No more reachable nodes
        
        state[u].visited = true;
        
        // Relax all adjacent edges
        Edge* current = graph->adj_lists[u];
        while (current != NULL) {
            int v = current->dest_index;
            if (!state[v].visited) {
                int new_dist = state[u].distance + current->latency;
                if (new_dist < state[v].distance) {
                    state[v].distance = new_dist;
                    state[v].previous = u;
                }
            }
            current = current->next;
        }
    }
    
    // Output results
    if (state[end_index].distance == INFINITY) {
        printf("No path found from %s to %s\n", 
               graph->nodes[start_index].name, 
               graph->nodes[end_index].name);
        return;
    }
    
    // Reconstruct path
    int path[MAX_NODES];
    int path_length = 0;
    int current = end_index;
    
    while (current != -1) {
        path[path_length++] = current;
        current = state[current].previous;
    }
    
    // Display optimal path
    printf("\n=== Optimal Routing Path ===\n");
    printf("From: %s (%s)\n", 
           graph->nodes[start_index].name,
           graph->nodes[start_index].is_server ? "Server" : "Switch");
    printf("To: %s (%s)\n", 
           graph->nodes[end_index].name,
           graph->nodes[end_index].is_server ? "Server" : "Switch");
    
    printf("\nPath: ");
    for (int i = path_length - 1; i >= 0; i--) {
        printf("%s", graph->nodes[path[i]].name);
        if (i > 0) {
            // Calculate latency to next hop
            Edge* edge = graph->adj_lists[path[i]];
            int latency = -1;
            while (edge != NULL) {
                if (edge->dest_index == path[i-1]) {
                    latency = edge->latency;
                    break;
                }
                edge = edge->next;
            }
            if (latency != -1) {
                printf(" --%d--> ", latency);
            } else {
                printf(" --> ");
            }
        }
    }
    printf("\n");
    
    // Display total latency
    printf("\nTotal Latency: %d ms\n", state[end_index].distance);
    
    // Display path details
    printf("\nPath Details:\n");
    int total = 0;
    for (int i = path_length - 1; i > 0; i--) {
        Edge* edge = graph->adj_lists[path[i]];
        while (edge != NULL) {
            if (edge->dest_index == path[i-1]) {
                printf("  %s -> %s: %d ms\n", 
                       graph->nodes[path[i]].name,
                       graph->nodes[path[i-1]].name,
                       edge->latency);
                total += edge->latency;
                break;
            }
            edge = edge->next;
        }
    }
    printf("  Total: %d ms\n", total);
    printf("============================\n");
}

// Find shortest path between two servers
void find_shortest_path(Graph* graph, const char* source, const char* destination) {
    int src_index = find_node_index(graph, source);
    int dest_index = find_node_index(graph, destination);
    
    if (src_index == -1) {
        printf("Error: Source server '%s' not found in network\n", source);
        printf("Available nodes: ");
        for (int i = 0; i < graph->node_count; i++) {
            printf("%s ", graph->nodes[i].name);
        }
        printf("\n");
        return;
    }
    
    if (dest_index == -1) {
        printf("Error: Destination server '%s' not found in network\n", destination);
        printf("Available nodes: ");
        for (int i = 0; i < graph->node_count; i++) {
            printf("%s ", graph->nodes[i].name);
        }
        printf("\n");
        return;
    }
    
    dijkstra(graph, src_index, dest_index);
}

// Free allocated memory
void free_graph(Graph* graph) {
    for (int i = 0; i < graph->node_count; i++) {
        Edge* current = graph->adj_lists[i];
        while (current != NULL) {
            Edge* temp = current;
            current = current->next;
            free(temp);
        }
    }
}

// Interactive mode
void interactive_mode(Graph* graph) {
    char source[MAX_NAME_LEN];
    char dest[MAX_NAME_LEN];
    char input[100];
    
    printf("\n=== Network Routing Simulator ===\n");
    printf("Available commands:\n");
    printf("  'path S1 S6' - Find shortest path from S1 to S6\n");
    printf("  'topology'   - Display network topology\n");
    printf("  'nodes'      - List all nodes\n");
    printf("  'quit'       - Exit program\n");
    printf("==================================\n\n");
    
    while (1) {
        printf("> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        // Remove newline
        input[strcspn(input, "\n")] = '\0';
        
        // Parse command
        if (strcmp(input, "quit") == 0 || strcmp(input, "exit") == 0) {
            break;
        } else if (strcmp(input, "topology") == 0) {
            display_topology(graph);
        } else if (strcmp(input, "nodes") == 0) {
            printf("Available nodes: ");
            for (int i = 0; i < graph->node_count; i++) {
                printf("%s ", graph->nodes[i].name);
            }
            printf("\n");
        } else if (strncmp(input, "path ", 5) == 0) {
            // Parse source and destination
            if (sscanf(input, "path %s %s", source, dest) == 2) {
                find_shortest_path(graph, source, dest);
            } else {
                printf("Usage: path <source> <destination>\n");
                printf("Example: path S1 S6\n");
            }
        } else if (strlen(input) > 0) {
            printf("Unknown command. Available commands: path, topology, nodes, quit\n");
        }
    }
}

// Main function
int main(int argc, char* argv[]) {
    Graph graph;
    init_graph(&graph);
    
    // Build the network topology
    build_network_topology(&graph);
    
    // Check command line arguments
    if (argc == 3) {
        // Command line mode: ./program S1 S6
        find_shortest_path(&graph, argv[1], argv[2]);
    } else if (argc == 1) {
        // Interactive mode
        interactive_mode(&graph);
    } else {
        printf("Usage:\n");
        printf("  %s              - Interactive mode\n", argv[0]);
        printf("  %s <src> <dest> - Find path from src to dest\n", argv[0]);
        printf("Example: %s S1 S6\n", argv[0]);
    }
    
    // Cleanup
    free_graph(&graph);
    
    return 0;
}
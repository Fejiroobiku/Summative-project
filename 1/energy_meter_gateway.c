#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#ifdef _WIN32
    #include <windows.h>
    #define ctime_r(timer, buf) ctime_s(buf, 26, timer)
#else
    #include <unistd.h>
#endif

#define MAX_EVENTS 20
#define MAX_EVENT_DESC 100

// Event structure
typedef struct Event {
    int id;
    time_t timestamp;
    char meter_id[10];
    float power_consumption;
    float voltage_level;
    float frequency;
    char fault_alert[50];
    struct Event* prev;
    struct Event* next;
} Event;

// Event history manager
typedef struct {
    Event* head;           // Oldest event
    Event* tail;           // Newest event
    Event* cursor;         // Current position
    int count;             // Current number of events
    bool live_mode;        // Live display mode flag
    bool running;          // System running flag
} EventHistory;

// Global event history
EventHistory history = {NULL, NULL, NULL, 0, false, true};

// Function prototypes
void initialize_system();
Event* create_event(const char* meter_id, float power, float voltage, 
                   float frequency, const char* fault);
void add_event(Event* new_event);
void remove_oldest_event();
void display_event(Event* event);
void move_to_next();
void move_to_previous();
void start_live_display();
void pause_live_display();
void clear_all_events();
void save_session_state();
void simulate_incoming_events();
void process_command(char cmd);

// Initialize the system
void initialize_system() {
    history.head = NULL;
    history.tail = NULL;
    history.cursor = NULL;
    history.count = 0;
    history.live_mode = false;
    history.running = true;
    
    printf("System initialized. Cursor at oldest event (none available yet).\n");
}

// Create a new event
Event* create_event(const char* meter_id, float power, float voltage, 
                   float frequency, const char* fault) {
    Event* new_event = (Event*)malloc(sizeof(Event));
    if (new_event == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    
    static int event_counter = 0;
    new_event->id = ++event_counter;
    new_event->timestamp = time(NULL);
    strcpy(new_event->meter_id, meter_id);
    new_event->power_consumption = power;
    new_event->voltage_level = voltage;
    new_event->frequency = frequency;
    strcpy(new_event->fault_alert, fault);
    new_event->prev = NULL;
    new_event->next = NULL;
    
    return new_event;
}

// Remove the oldest event
void remove_oldest_event() {
    if (history.head == NULL) return;
    
    Event* oldest = history.head;
    
    // Update cursor if it's pointing to the event being removed
    if (history.cursor == oldest) {
        history.cursor = oldest->next;
    }
    
    // Update head pointer
    history.head = oldest->next;
    if (history.head != NULL) {
        history.head->prev = NULL;
    } else {
        // List becomes empty
        history.tail = NULL;
        history.cursor = NULL;
    }
    
    printf("Removing oldest event: ID %d from meter %s\n", 
           oldest->id, oldest->meter_id);
    free(oldest);
    history.count--;
}

// Add a new event to the end of the list
void add_event(Event* new_event) {
    if (new_event == NULL) return;
    
    // Check if we need to remove oldest event
    if (history.count >= MAX_EVENTS) {
        remove_oldest_event();
    }
    
    // Add new event at the end
    if (history.tail == NULL) {
        // Empty list
        history.head = new_event;
        history.tail = new_event;
        history.cursor = new_event;  // Start at oldest (which is also newest)
    } else {
        new_event->prev = history.tail;
        history.tail->next = new_event;
        history.tail = new_event;
    }
    
    history.count++;
    
    // Display if in live mode
    if (history.live_mode) {
        printf("\n[LIVE] New event received:\n");
        display_event(new_event);
    }
}

// Display a single event (Windows-compatible version)
void display_event(Event* event) {
    if (event == NULL) {
        printf("No event at current position.\n");
        return;
    }
    
    char time_str[26];
    struct tm* tm_info;
    
    // Windows-compatible way to format time
    tm_info = localtime(&event->timestamp);
    strftime(time_str, 26, "%Y-%m-%d %H:%M:%S", tm_info);
    
    printf("\n=== Event ID: %d ===\n", event->id);
    printf("Timestamp: %s\n", time_str);
    printf("Meter ID: %s\n", event->meter_id);
    printf("Power: %.2f kW\n", event->power_consumption);
    printf("Voltage: %.2f V\n", event->voltage_level);
    printf("Frequency: %.2f Hz\n", event->frequency);
    printf("Fault: %s\n", event->fault_alert);
    printf("==================\n");
}

// Move to next event (newer)
void move_to_next() {
    if (history.cursor != NULL && history.cursor->next != NULL) {
        history.cursor = history.cursor->next;
        printf("Moved to next event:\n");
        display_event(history.cursor);
    } else {
        printf("Already at the newest event.\n");
    }
}

// Move to previous event (older)
void move_to_previous() {
    if (history.cursor != NULL && history.cursor->prev != NULL) {
        history.cursor = history.cursor->prev;
        printf("Moved to previous event:\n");
        display_event(history.cursor);
    } else {
        printf("Already at the oldest event.\n");
    }
}

// Start live display mode
void start_live_display() {
    history.live_mode = true;
    printf("Live display mode activated. Showing new events as they arrive.\n");
    printf("Press 'h' to pause display, 'n'/'p' to navigate.\n");
}

// Pause live display
void pause_live_display() {
    history.live_mode = false;
    printf("Live display paused. Event collection continues.\n");
}

// Clear all events
void clear_all_events() {
    Event* current = history.head;
    Event* next;
    
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    
    history.head = NULL;
    history.tail = NULL;
    history.cursor = NULL;
    history.count = 0;
    
    printf("All events cleared. Memory freed.\n");
}

// Save session state (simplified version - in real system would write to non-volatile memory)
void save_session_state() {
    printf("\n=== Saving Session State ===\n");
    printf("Total events in history: %d\n", history.count);
    printf("Live mode: %s\n", history.live_mode ? "Active" : "Inactive");
    
    if (history.cursor != NULL) {
        printf("Current cursor position: Event ID %d\n", history.cursor->id);
    } else {
        printf("Cursor position: No events\n");
    }
    
    // In a real system, you would write the event list to non-volatile memory here
    printf("Session state saved to non-volatile memory.\n");
    printf("============================\n");
}

// Simulate incoming meter events (for demonstration)
void simulate_incoming_events() {
    static int meter_counter = 0;
    meter_counter++;
    
    // Generate random meter ID
    char meter_id[10];
    sprintf(meter_id, "MTR-%03d", (meter_counter % 5) + 1);
    
    // Generate random values
    float power = 1.0 + (rand() % 50) / 10.0;
    float voltage = 220.0 + (rand() % 20) - 10.0;
    float frequency = 50.0 + (rand() % 10) / 10.0 - 0.5;
    
    char fault[50] = "None";
    if (rand() % 10 == 0) {  // 10% chance of fault
        strcpy(fault, "Voltage spike detected");
    }
    
    Event* new_event = create_event(meter_id, power, voltage, frequency, fault);
    if (new_event != NULL) {
        add_event(new_event);
    }
}

// Process user commands
void process_command(char cmd) {
    switch(cmd) {
        case 'n':
        case 'N':
            move_to_next();
            break;
            
        case 'p':
        case 'P':
            move_to_previous();
            break;
            
        case 'r':
        case 'R':
            start_live_display();
            break;
            
        case 'h':
        case 'H':
            pause_live_display();
            break;
            
        case 'c':
        case 'C':
            clear_all_events();
            break;
            
        case 'x':
        case 'X':
            save_session_state();
            history.running = false;
            printf("System terminating...\n");
            break;
            
        default:
            printf("Unknown command. Available commands:\n");
            printf("  n - Next event\n");
            printf("  p - Previous event\n");
            printf("  r - Start live display\n");
            printf("  h - Pause live display\n");
            printf("  c - Clear all events\n");
            printf("  x - Exit system\n");
    }
}

// Windows-specific function to get a character without waiting for Enter
#ifdef _WIN32
#include <conio.h>
char getch_noblock() {
    if (_kbhit()) {
        return _getch();
    }
    return 0;
}
#endif

// Main function
int main() {
    char command;
    
    // Initialize random seed
    srand(time(NULL));
    
    // Initialize the system
    initialize_system();
    
    // Add some initial events for demonstration
    printf("\nAdding initial events...\n");
    for (int i = 0; i < 5; i++) {
        simulate_incoming_events();
        #ifdef _WIN32
        Sleep(100);  // Small delay on Windows
        #else
        usleep(100000);
        #endif
    }
    
    // Display current position
    printf("\nCurrent cursor position (oldest event):\n");
    display_event(history.cursor);
    
    printf("\n=== Smart Energy Meter Gateway ===\n");
    printf("Commands: n (next), p (prev), r (live), h (pause), c (clear), x (exit)\n\n");
    
    // Main command loop
    while (history.running) {
        printf("\n> ");
        
        #ifdef _WIN32
        // Windows: simpler input handling
        command = getchar();
        while (getchar() != '\n');  // Clear buffer
        #else
        command = getchar();
        while (getchar() != '\n');
        #endif
        
        process_command(command);
        
        // Simulate incoming events periodically
        if (rand() % 3 == 0) {  // Random chance to simulate an event
            simulate_incoming_events();
        }
        
        // Small delay to prevent CPU spinning
        #ifdef _WIN32
        Sleep(100);
        #else
        usleep(100000);
        #endif
    }
    
    // Clean up before exit
    clear_all_events();
    printf("System shutdown complete.\n");
    
    return 0;
}
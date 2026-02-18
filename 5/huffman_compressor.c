#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CHARS 256
#define MAX_CODE_LEN 256
#define BUFFER_SIZE 1024

// Structure for Huffman tree node
typedef struct HuffmanNode {
    unsigned char data;
    int freq;
    struct HuffmanNode* left;
    struct HuffmanNode* right;
} HuffmanNode;

// Structure for min heap (priority queue)
typedef struct {
    HuffmanNode** nodes;
    int size;
    int capacity;
} MinHeap;

// Structure for Huffman codes
typedef struct {
    char code[MAX_CODE_LEN];
    int length;
} HuffmanCode;

// Structure for file header (store frequency table)
typedef struct {
    int frequencies[MAX_CHARS];
    long original_size;
    long compressed_size;
} FileHeader;

// Global code table
HuffmanCode code_table[MAX_CHARS];

// Create a new Huffman node
HuffmanNode* create_node(unsigned char data, int freq) {
    HuffmanNode* node = (HuffmanNode*)malloc(sizeof(HuffmanNode));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    node->data = data;
    node->freq = freq;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Create min heap
MinHeap* create_min_heap(int capacity) {
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    if (heap == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    heap->nodes = (HuffmanNode**)malloc(capacity * sizeof(HuffmanNode*));
    if (heap->nodes == NULL) {
        free(heap);
        printf("Memory allocation failed\n");
        return NULL;
    }
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

// Swap two heap nodes
void swap_nodes(HuffmanNode** a, HuffmanNode** b) {
    HuffmanNode* temp = *a;
    *a = *b;
    *b = temp;
}

// Heapify at given index
void heapify(MinHeap* heap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < heap->size && heap->nodes[left]->freq < heap->nodes[smallest]->freq)
        smallest = left;

    if (right < heap->size && heap->nodes[right]->freq < heap->nodes[smallest]->freq)
        smallest = right;

    if (smallest != idx) {
        swap_nodes(&heap->nodes[idx], &heap->nodes[smallest]);
        heapify(heap, smallest);
    }
}

// Extract minimum node from heap
HuffmanNode* extract_min(MinHeap* heap) {
    if (heap->size == 0)
        return NULL;

    HuffmanNode* min = heap->nodes[0];
    heap->nodes[0] = heap->nodes[heap->size - 1];
    heap->size--;
    heapify(heap, 0);

    return min;
}

// Insert node into heap
void insert_min_heap(MinHeap* heap, HuffmanNode* node) {
    heap->size++;
    int i = heap->size - 1;

    while (i > 0 && node->freq < heap->nodes[(i - 1) / 2]->freq) {
        heap->nodes[i] = heap->nodes[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap->nodes[i] = node;
}

// Build Huffman tree from frequencies
HuffmanNode* build_huffman_tree(int frequencies[]) {
    MinHeap* heap = create_min_heap(MAX_CHARS);
    if (heap == NULL) return NULL;

    // Create leaf nodes for characters with frequency > 0
    int node_count = 0;
    for (int i = 0; i < MAX_CHARS; i++) {
        if (frequencies[i] > 0) {
            HuffmanNode* node = create_node((unsigned char)i, frequencies[i]);
            if (node == NULL) {
                free(heap->nodes);
                free(heap);
                return NULL;
            }
            insert_min_heap(heap, node);
            node_count++;
        }
    }

    // Handle empty file
    if (node_count == 0) {
        free(heap->nodes);
        free(heap);
        return NULL;
    }

    // Special case: if only one character, create a dummy node
    if (heap->size == 1) {
        HuffmanNode* node = create_node(0, 0);
        if (node == NULL) {
            free(heap->nodes);
            free(heap);
            return NULL;
        }
        insert_min_heap(heap, node);
    }

    // Build Huffman tree
    while (heap->size > 1) {
        HuffmanNode* left = extract_min(heap);
        HuffmanNode* right = extract_min(heap);

        HuffmanNode* internal = create_node(0, left->freq + right->freq);
        if (internal == NULL) {
            free(heap->nodes);
            free(heap);
            return NULL;
        }
        internal->left = left;
        internal->right = right;

        insert_min_heap(heap, internal);
    }

    HuffmanNode* root = extract_min(heap);
    free(heap->nodes);
    free(heap);
    return root;
}

// Generate Huffman codes recursively
void generate_codes(HuffmanNode* root, char* code, int depth) {
    if (root == NULL)
        return;

    // Leaf node
    if (root->left == NULL && root->right == NULL) {
        code[depth] = '\0';
        strcpy(code_table[root->data].code, code);
        code_table[root->data].length = depth;
        return;
    }

    // Traverse left
    if (root->left) {
        code[depth] = '0';
        generate_codes(root->left, code, depth + 1);
    }

    // Traverse right
    if (root->right) {
        code[depth] = '1';
        generate_codes(root->right, code, depth + 1);
    }
}

// Calculate frequencies from input file
void calculate_frequencies(FILE* input, int frequencies[]) {
    int ch;
    while ((ch = fgetc(input)) != EOF) {
        frequencies[ch]++;
    }
}

// Write header to compressed file
void write_header(FILE* output, int frequencies[], long original_size) {
    fwrite(frequencies, sizeof(int), MAX_CHARS, output);
    fwrite(&original_size, sizeof(long), 1, output);
}

// Read header from compressed file
int read_header(FILE* input, int frequencies[], long* original_size) {
    if (fread(frequencies, sizeof(int), MAX_CHARS, input) != MAX_CHARS) {
        return -1;
    }
    if (fread(original_size, sizeof(long), 1, input) != 1) {
        return -1;
    }
    return 0;
}

// Free Huffman tree
void free_huffman_tree(HuffmanNode* root) {
    if (root == NULL) return;
    free_huffman_tree(root->left);
    free_huffman_tree(root->right);
    free(root);
}

// Compress file using Huffman coding
int compress_file(const char* input_filename, const char* output_filename) {
    FILE* input = fopen(input_filename, "rb");
    if (input == NULL) {
        printf("Error: Cannot open input file '%s'\n", input_filename);
        return -1;
    }

    // Get original file size
    fseek(input, 0, SEEK_END);
    long original_size = ftell(input);
    fseek(input, 0, SEEK_SET);

    // Calculate character frequencies
    int frequencies[MAX_CHARS] = {0};
    calculate_frequencies(input, frequencies);
    
    // Reset file pointer to beginning
    fseek(input, 0, SEEK_SET);

    // Build Huffman tree and generate codes
    HuffmanNode* root = build_huffman_tree(frequencies);
    if (root == NULL) {
        printf("Error: Failed to build Huffman tree\n");
        fclose(input);
        return -1;
    }
    
    char code[MAX_CODE_LEN] = "";
    generate_codes(root, code, 0);

    // Open output file
    FILE* output = fopen(output_filename, "wb");
    if (output == NULL) {
        printf("Error: Cannot create output file '%s'\n", output_filename);
        fclose(input);
        free_huffman_tree(root);
        return -1;
    }

    // Write header
    write_header(output, frequencies, original_size);

    // Compress the file
    int ch;
    unsigned char buffer = 0;
    int bit_count = 0;
    long compressed_bits = 0;

    while ((ch = fgetc(input)) != EOF) {
        char* code_str = code_table[ch].code;
        for (int i = 0; i < code_table[ch].length; i++) {
            if (code_str[i] == '1') {
                buffer |= (1 << (7 - bit_count));
            }
            bit_count++;
            compressed_bits++;

            if (bit_count == 8) {
                fputc(buffer, output);
                buffer = 0;
                bit_count = 0;
            }
        }
    }

    // Write remaining bits
    if (bit_count > 0) {
        fputc(buffer, output);
    }

    // Get compressed file size
    fflush(output);
    long compressed_size = ftell(output);

    // Clean up
    fclose(input);
    fclose(output);
    free_huffman_tree(root);

    // Clear code table for next use
    memset(code_table, 0, sizeof(code_table));

    printf("\n=== Compression Results ===\n");
    printf("Original file size: %ld bytes\n", original_size);
    printf("Compressed file size: %ld bytes\n", compressed_size);
    if (original_size > 0) {
        double ratio = (1.0 - (double)compressed_size / original_size) * 100;
        printf("Compression ratio: %.2f%%\n", ratio);
        if (ratio < 0) {
            printf("(File got larger - common for small files or random data)\n");
        }
    }
    printf("==========================\n");

    return 0;
}

// Rebuild Huffman tree from frequencies
HuffmanNode* rebuild_tree_from_frequencies(int frequencies[]) {
    MinHeap* heap = create_min_heap(MAX_CHARS);
    if (heap == NULL) return NULL;

    // Create leaf nodes
    int node_count = 0;
    for (int i = 0; i < MAX_CHARS; i++) {
        if (frequencies[i] > 0) {
            HuffmanNode* node = create_node((unsigned char)i, frequencies[i]);
            if (node == NULL) {
                free(heap->nodes);
                free(heap);
                return NULL;
            }
            insert_min_heap(heap, node);
            node_count++;
        }
    }

    if (node_count == 0) {
        free(heap->nodes);
        free(heap);
        return NULL;
    }

    // Special case for single character
    if (heap->size == 1) {
        HuffmanNode* node = create_node(0, 0);
        if (node == NULL) {
            free(heap->nodes);
            free(heap);
            return NULL;
        }
        insert_min_heap(heap, node);
    }

    // Rebuild tree
    while (heap->size > 1) {
        HuffmanNode* left = extract_min(heap);
        HuffmanNode* right = extract_min(heap);

        HuffmanNode* internal = create_node(0, left->freq + right->freq);
        if (internal == NULL) {
            free(heap->nodes);
            free(heap);
            return NULL;
        }
        internal->left = left;
        internal->right = right;

        insert_min_heap(heap, internal);
    }

    HuffmanNode* root = extract_min(heap);
    free(heap->nodes);
    free(heap);
    return root;
}

// Decompress file
int decompress_file(const char* input_filename, const char* output_filename) {
    FILE* input = fopen(input_filename, "rb");
    if (input == NULL) {
        printf("Error: Cannot open compressed file '%s'\n", input_filename);
        return -1;
    }

    // Read header
    int frequencies[MAX_CHARS] = {0};
    long original_size;
    if (read_header(input, frequencies, &original_size) != 0) {
        printf("Error: Invalid compressed file format\n");
        fclose(input);
        return -1;
    }

    // Rebuild Huffman tree
    HuffmanNode* root = rebuild_tree_from_frequencies(frequencies);
    if (root == NULL) {
        printf("Error: Failed to rebuild Huffman tree\n");
        fclose(input);
        return -1;
    }

    // Open output file
    FILE* output = fopen(output_filename, "wb");
    if (output == NULL) {
        printf("Error: Cannot create output file '%s'\n", output_filename);
        fclose(input);
        free_huffman_tree(root);
        return -1;
    }

    // Decompress
    HuffmanNode* current = root;
    int ch;
    long bytes_written = 0;
    int bit_position = 0;
    unsigned char byte;

    while (bytes_written < original_size && (ch = fgetc(input)) != EOF) {
        byte = (unsigned char)ch;
        
        for (int i = 7; i >= 0 && bytes_written < original_size; i--) {
            int bit = (byte >> i) & 1;
            
            if (bit == 0) {
                current = current->left;
            } else {
                current = current->right;
            }
            
            if (current->left == NULL && current->right == NULL) {
                fputc(current->data, output);
                bytes_written++;
                current = root;
            }
        }
    }

    // Clean up
    fclose(input);
    fclose(output);
    free_huffman_tree(root);

    printf("\n=== Decompression Results ===\n");
    printf("Decompressed size: %ld bytes\n", bytes_written);
    
    if (bytes_written == original_size) {
        printf("✓ Data integrity verified: Original and decompressed sizes match\n");
    } else {
        printf("✗ Data integrity check FAILED! Sizes don't match\n");
        printf("  Original: %ld, Decompressed: %ld\n", original_size, bytes_written);
    }
    printf("=============================\n");

    return 0;
}

// Compare two files for integrity verification
int verify_files_match(const char* file1, const char* file2) {
    FILE* f1 = fopen(file1, "rb");
    FILE* f2 = fopen(file2, "rb");
    
    if (f1 == NULL) {
        printf("Cannot open file: %s\n", file1);
        return -1;
    }
    if (f2 == NULL) {
        printf("Cannot open file: %s\n", file2);
        fclose(f1);
        return -1;
    }
    
    int ch1, ch2;
    long position = 0;
    int match = 1;
    
    while (1) {
        ch1 = fgetc(f1);
        ch2 = fgetc(f2);
        
        if (ch1 == EOF && ch2 == EOF) {
            break;
        }
        
        if (ch1 != ch2) {
            printf("Mismatch at byte %ld: 0x%02X vs 0x%02X ('%c' vs '%c')\n", 
                   position, ch1, ch2, 
                   (ch1 >= 32 && ch1 <= 126) ? ch1 : '.',
                   (ch2 >= 32 && ch2 <= 126) ? ch2 : '.');
            match = 0;
            break;
        }
        position++;
    }
    
    fclose(f1);
    fclose(f2);
    
    return match;
}

// Print usage information
void print_usage(const char* program_name) {
    printf("\nHUFFMAN LOG COMPRESSION UTILITY\n");
    printf("================================\n");
    printf("Usage:\n");
    printf("  %s compress <input.txt>   - Compress a log file\n", program_name);
    printf("  %s decompress              - Decompress compressed.log\n", program_name);
    printf("  %s verify <original.txt>   - Verify decompressed file matches original\n", program_name);
    printf("\nExamples:\n");
    printf("  %s compress machine.log\n", program_name);
    printf("  %s decompress\n", program_name);
    printf("  %s verify machine.log\n", program_name);
    printf("================================\n");
}

// Main function
int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "compress") == 0) {
        if (argc != 3) {
            printf("Error: Please specify input file\n");
            print_usage(argv[0]);
            return 1;
        }
        
        printf("Compressing '%s'...\n", argv[2]);
        int result = compress_file(argv[2], "compressed.log");
        
        if (result == 0) {
            printf("\nCompression complete. Output saved to 'compressed.log'\n");
        }
        
    } else if (strcmp(argv[1], "decompress") == 0) {
        printf("Decompressing 'compressed.log'...\n");
        int result = decompress_file("compressed.log", "decompressed.log");
        
        if (result == 0) {
            printf("\nDecompression complete. Output saved to 'decompressed.log'\n");
        }
        
    } else if (strcmp(argv[1], "verify") == 0) {
        if (argc != 3) {
            printf("Error: Please specify original file for verification\n");
            print_usage(argv[0]);
            return 1;
        }
        
        printf("Verifying 'decompressed.log' against '%s'...\n", argv[2]);
        int match = verify_files_match(argv[2], "decompressed.log");
        
        if (match == 1) {
            printf("\n✓ SUCCESS: Decompressed file matches original exactly!\n");
        } else if (match == 0) {
            printf("\n✗ FAILURE: Decompressed file does NOT match original\n");
        } else {
            printf("\nError during verification\n");
        }
        
    } else {
        printf("Unknown command: %s\n", argv[1]);
        print_usage(argv[0]);
        return 1;
    }

    return 0;
}
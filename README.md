# Five C Programming Projects

This repository contains five C programming projects demonstrating core data structures and algorithms.
Each project is implemented using standard C and focuses on practical system-level applications.

# Project Overview

Project	Name	Core Concept
1	Smart Energy Meter Gateway	Doubly Linked List
2	Command Authorizer	Binary Search Tree
3	Social Interaction Map	Graph (Adjacency Matrix)
4	Network Routing Simulator	Dijkstra’s Algorithm
5	Huffman Log Compressor	Huffman Coding

# Project 1: Smart Energy Meter Gateway

File: energy_meter_gateway.c

# Features

Doubly linked list event history

Fixed buffer (maximum 20 events)

Live display mode

Navigation commands

# Commands
Command	Description
n	- Next event
p	- Previous event
r	- Live display
h	- Pause display
c	- Clear all events
x -	Exit program

# Run
gcc -o energy_meter energy_meter_gateway.c
./energy_meter

# Project 2: Command Authorizer

Files:

command_authorizer.c

approved_commands.txt

# Features

Binary Search Tree (BST) for command storage

Typo suggestions (Edit Distance algorithm)

Unauthorized command logging

Case-sensitive matching

# Run
gcc -o terminal command_authorizer.c
./terminal

# Project 3: Social Interaction Map

File: social_interaction_map.c

# Features

Directed graph

Adjacency matrix representation

Query incoming and outgoing connections

Dynamic updates

# Commands
Command	Description
query U104	Show user interactions
matrix	Display adjacency matrix
users	List users
adduser U109	Add new user
exit	Exit program

# Run
gcc -o social_map social_interaction_map.c
./social_map

# Project 4: Network Routing Simulator

File: network_routing_simulator.c

# Features

Weighted graph

Dijkstra’s shortest path algorithm

Path output with latencies

Interactive and command-line modes

# Commands
Command	Description
path S1 S6	Find shortest path
topology	Show network topology
quit	Exit
#Run

# Interactive Mode

gcc -o network_routing network_routing_simulator.c
./network_routing


# Direct Mode

./network_routing S1 S6

# Project 5: Huffman Log Compressor

File: huffman_compressor.c

 
# Features

Huffman coding implementation

Lossless compression

Integrity verification

File size comparison

# Commands
Command	Description
./huffman compress file.txt	Compress file
./huffman decompress	Decompress
./huffman verify file.txt	Verify integrity
# Run
gcc -o huffman huffman_compressor.c
./huffman compress machine.log
./huffman decompress
./huffman verify machine.log

# Compilation (All Projects)
# Project 1
gcc -o energy_meter energy_meter_gateway.c

# Project 2
gcc -o terminal command_authorizer.c

# Project 3
gcc -o social_map social_interaction_map.c

# Project 4
gcc -o network_routing network_routing_simulator.c

# Project 5
gcc -o huffman huffman_compressor.c


# Key Concepts Covered

Linked Lists – Project 1

Binary Search Trees (BST) – Project 2

Graphs & Adjacency Matrices – Project 3

Dijkstra’s Algorithm – Project 4

Huffman Coding – Project 5

Memory Management – All projects

File I/O – Projects 2 & 5

# Requirements

GCC Compiler

Standard C Libraries

Works on:

Windows

Linux

macOS
# Quick Test
# Test Project 1
./energy_meter
# Try commands: n, p, r, h, c, x

# Test Project 5
echo "test data" > test.txt
./huffman compress test.txt
./huffman decompress
./huffman verify test.txt



#  VIDEO LINKS 
# Video 1  https://www.loom.com/share/69978f0fec4a4598b3b482d066704135
# VIDEO 2  https://www.loom.com/share/37543dec71474b12b22376929cf2947f
# VIDEO 3  https://www.loom.com/share/dfd9dda3f0b94974bee672fad40f8ce8
 

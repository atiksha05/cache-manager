# Cache Manager

A FIFO (First-In-First-Out) cache management system implemented in C++ as part of **CSC 340: Programming Methodology** at San Francisco State University.

This project demonstrates how multiple data structures can be combined to build an efficient cache system with fast lookups, automatic eviction, and synchronized data management.

## Academic Project

This project was completed as part of a university data structures course and focuses on implementing and integrating fundamental data structures in C++.

**Authors**

* Fnu Atiksha 
* Vihaan Shah

## Project Overview

The cache manager combines:

* **Hash Table** for O(1) average-case key lookups
* **Doubly Linked List** for FIFO ordering and cache eviction

When the cache reaches its maximum capacity, the oldest entry is automatically removed according to the FIFO replacement policy.

## Features

* Fast cache lookup
* FIFO cache eviction
* Collision handling using separate chaining
* Dynamic memory management
* Cache insertion and removal
* Cache clearing and reset operations
* Contact information storage and retrieval
* JSON-driven test execution

## Data Structures Used

* Hash Tables
* Doubly Linked Lists
* Linked Nodes
* Separate Chaining
* Pointer-Based Data Management

## Technologies

* C++
* Object-Oriented Programming
* STL
* JSON Configuration Files
* File I/O

## Build

```bash
g++ -std=c++11 -o milestone3 milestone3.cpp cache_manager.cpp doubly_linked_list.cpp hash_table.cpp dll_node.cpp hash_node.cpp
```

## Run

```bash
./milestone3
```

## Key Concepts Demonstrated

* Cache management systems
* Hash table implementation
* Doubly linked list operations
* Collision resolution
* Memory management
* Algorithm analysis
* Object-oriented design

## Performance

| Operation | Average Complexity |
| --------- | ------------------ |
| Insert    | O(1)               |
| Remove    | O(1)               |
| Lookup    | O(1)               |
| Contains  | O(1)               |
| Clear     | O(n)               |

## UML Documentation

The repository includes UML diagrams that document the system architecture and class relationships used throughout the project.

## Future Improvements

* LRU cache replacement policy
* Thread-safe cache operations
* Dynamic cache resizing
* Enhanced hashing strategies

## Course Information

Developed for CSC 340: Programming Methodology at San Francisco State University.

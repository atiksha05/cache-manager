# Milestone 3 - Cache Manager Implementation

**Authors:** FNU Atiksha & Vihaan Shah  
**Date:** October 15, 2025  
**Course:** CSC 340 - Programming Methodology

---

## Project Description

This project implements a **FIFO (First-In-First-Out) Cache Manager** using a combination of:
- **Hash Table** for fast O(1) key-based lookups
- **Doubly Linked List** for maintaining insertion order and FIFO eviction policy

The cache automatically evicts the oldest entry when the maximum capacity is reached, ensuring efficient memory management while providing fast access to cached data.

---

## Features

- **Fast Lookups**: O(1) average-case time complexity for add, remove, and search operations
- **FIFO Eviction**: Automatically removes oldest entries when cache is full
- **Collision Handling**: Hash table uses chaining for collision resolution
- **Flexible Storage**: Supports storing contact information (name, address, city, state, zip)
- **Comprehensive Operations**: Insert, delete, search, clear, and print functionality
- **Test Suite**: Multiple test cases to validate all operations

---

## Project Structure

```
milestone3 - Student/
│
├── cache_manager.h           # CacheManager class header
├── cache_manager.cpp         # CacheManager implementation (11 methods)
│
├── hash_table.h              # HashTable class header
├── hash_table.cpp            # HashTable implementation (11 methods)
│
├── doubly_linked_list.h      # DoublyLinkedList class header
├── doubly_linked_list.cpp    # DoublyLinkedList implementation (12 methods)
│
├── hash_node.h               # HashNode structure header
├── hash_node.cpp             # HashNode implementation
│
├── dll_node.h                # DllNode structure header
├── dll_node.cpp              # DllNode implementation
│
├── milestone3.cpp            # Main program
├── json.hpp                  # JSON parsing library
│
├── milestone3_config.json    # Configuration file
├── milestone3.json           # Test cases input file
│
├── UML_Diagrams.md           # UML class and sequence diagrams
├── README.md                 # This file
│
└── outputFile - testcase 1.txt   # Expected output for validation
```

---

## Implementation Details

### CacheManager (11 methods)
1. `getTable()` - Returns pointer to hash table
2. `getList()` - Returns pointer to FIFO list
3. `getSize()` - Returns number of items in cache
4. `isEmpty()` - Checks if cache is empty
5. `add()` - Adds node with FIFO eviction
6. `remove()` - Removes node by key
7. `clear()` - Clears all entries
8. `getItem()` - Retrieves node by key
9. `getMaxCacheSize()` - Returns max cache size
10. `contains()` - Checks if key exists
11. `printCache()` - Prints cache contents

### HashTable (11 methods)
12. `getTable()` - Returns hash table array
13. `getSize()` - Returns number of buckets
14. `calculateHashCode()` - Computes hash for key
15. `isEmpty()` - Checks if table is empty
16. `getNumberOfItems()` - Returns item count
17. `add()` - Adds node with chaining
18. `remove()` - Removes node by key
19. `clear()` - Clears all entries
20. `getItem()` - Retrieves node by key
21. `contains()` - Checks if key exists
22. `printTable()` - Prints table contents

### DoublyLinkedList (12 methods)
23. `getSize()` - Returns list size
24. `isEmpty()` - Checks if list is empty
25. `insertAtHead()` - Inserts node at beginning
26. `insertAtTail()` - Inserts node at end
27. `remove()` - Removes node by key
28. `removeHeaderNode()` - Removes first node
29. `removeTailNode()` - Removes last node
30. `moveNodeToHead()` - Moves node to front
31. `moveNodeToTail()` - Moves node to end
32. `clear()` - Clears entire list
33. `printList()` - Prints head to tail
34. `reversePrintList()` - Prints tail to head

---

## Compilation and Execution

### Prerequisites
- C++ compiler with C++11 support (g++, clang++, etc.)
- Standard C++ libraries

### Compile
```bash
g++ -std=c++11 -o milestone3 milestone3.cpp cache_manager.cpp doubly_linked_list.cpp hash_table.cpp dll_node.cpp hash_node.cpp
```

### Run
```bash
./milestone3
```

### Output
- Console output showing all test case results
- Generated output file: `generatedOutputFile.txt`
- Error log file: `logFile.txt` (if any errors occur)

---

## Configuration

The `milestone3_config.json` file contains:
```json
{
    "Milestone3": [
        {
            "files": [
                {
                    "inputFile": "milestone3.json",
                    "outputFile": "generatedOutputFile.txt",
                    "errorLogFile": "logFile.txt"
                }
            ],
            "defaultVariables": [
                {
                    "FIFOListSize": 10,
                    "hashTableSize": 11
                }
            ]
        }
    ]
}
```

- **FIFOListSize**: Maximum cache capacity (10 items)
- **hashTableSize**: Number of hash table buckets (11 buckets)

---

## Test Cases

The project includes 5 comprehensive test cases:

1. **testCase1**: Basic operations (isEmpty, add, clear, remove, print)
2. **testCase2**: Multiple additions with size/contains checks
3. **testCase3**: Add/remove operations with validation
4. **testCase4**: FIFO eviction testing (exceeds max capacity)
5. **testCase5**: Hash collision testing

All test cases validate:
- Correct FIFO eviction behavior
- Hash table collision handling
- Proper synchronization between hash table and linked list
- Accurate size and contains operations

---

## Sample Output

```
Processing testCase1:

isEmpty returned: 1
add key to cacheManager: 20
add key to cacheManager: 30
clear cacheManager
isEmpty returned: 1
add key to cacheManager: 40
add key to cacheManager: 50
remove key: 106 from cacheManager
isEmpty returned: 0


Printing out the cache contents

Here are the FIFO List contents:
FIFO Node key: 50
FIFO Node key: 40
End of FIFO List

Here are the Hash Table contents (2 entries):
Bucket 0: Empty
...
Bucket 6: 
FIFO info from cacheManager:  Node key: 50
Bucket 7: 
FIFO info from cacheManager:  Node key: 40
...
End of table

End of cache contents
```

---

## UML Diagrams

Comprehensive UML documentation is available in `UML_Diagrams.md`, including:
- **Class Diagram**: Shows all classes, attributes, methods, and relationships
- **Sequence Diagram**: Illustrates the add operation with FIFO eviction flow

---

## Technical Specifications

### Time Complexity
- **Add**: O(1) average case
- **Remove**: O(1) average case
- **Search/Contains**: O(1) average case
- **Clear**: O(n) where n is the number of items

### Space Complexity
- O(n) where n is the maximum cache size

### Hash Function
```cpp
hashCode = key % numberOfBuckets
```

### Collision Resolution
- **Chaining**: Each bucket maintains a doubly linked list of HashNodes

---

## Authors

- **FNU Atiksha**
- **Vihaan Shah**


---

**Last Updated:** October 15, 2025


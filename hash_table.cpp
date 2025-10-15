/**
 * @file hash_table.cpp
 * @author FNU Atiksha & Vihaan Shah
 * @brief Implementation of the HashTable class methods for managing a hash table with chaining.
 *
 * This file contains the implementation of all HashTable methods including add, remove, clear,
 * getItem, contains, hash code calculation, and utility functions for managing hash table entries.
 *
 * @date 2025-10-15 Created by FNU Atiksha & Vihaan Shah
 */

#include "hash_table.h"
#include <iostream>
#include <fstream>

/**
 * @brief Provides access to the shared output file stream.
 *
 * @return Reference to the output file stream.
 */
extern std::ofstream& getOutFile();

/**
 * @brief Default constructor.
 *
 * Initializes a hash table with default values. The actual table initialization
 * is typically done via the parameterized constructor.
 */
HashTable::HashTable() {
    numberOfBuckets = 0;
    numberOfItems = 0;
    table = nullptr;
}

/**
 * @brief Returns the internal hash table array.
 *
 * Provides access to the underlying array of HashNode pointers that
 * represents the hash table buckets.
 *
 * @return Pointer to the hash table array.
 */
HashNode** HashTable::getTable() {
    return table;
}

/**
 * @brief Returns the total number of buckets in the hash table.
 *
 * Returns the size of the hash table, which is the number of buckets
 * available for storing entries.
 *
 * @return The number of buckets.
 */
int HashTable::getSize() {
    return numberOfBuckets;
}

/**
 * @brief Calculates a hash code for the given key.
 *
 * Computes the hash code by taking the modulo of the key with the number
 * of buckets. This determines which bucket the key should be stored in.
 *
 * @param currentKey The key to hash.
 * @return The hash code (bucket index).
 */
int HashTable::calculateHashCode(int currentKey) {
    return currentKey % numberOfBuckets;
}

/**
 * @brief Checks if the hash table is empty.
 *
 * Determines if the hash table contains any items by checking if the
 * number of items is zero.
 *
 * @return true if the table has no items; false otherwise.
 */
bool HashTable::isEmpty() {
    return numberOfItems == 0;
}

/**
 * @brief Returns the number of items in the hash table.
 *
 * Returns the count of entries currently stored in the hash table across
 * all buckets.
 *
 * @return The number of items.
 */
int HashTable::getNumberOfItems() {
    return numberOfItems;
}

/**
 * @brief Adds a HashNode to the table using a specified key.
 *
 * Calculates the hash code for the key and inserts the node at the head
 * of the chain in the corresponding bucket. Uses chaining to handle collisions.
 * Increments the item count.
 *
 * @param curKey The key associated with the node.
 * @param myNode Pointer to the HashNode to add.
 * @return true if successfully added; false otherwise.
 */
bool HashTable::add(int curKey, HashNode* myNode) {
    int hashCode = calculateHashCode(curKey);
    myNode->hashCode = hashCode;

    // Insert at the head of the chain
    myNode->next = table[hashCode];
    myNode->prev = nullptr;

    if (table[hashCode] != nullptr) {
        table[hashCode]->prev = myNode;
    }

    table[hashCode] = myNode;
    numberOfItems++;

    return true;
}

/**
 * @brief Removes a node from the table using a specified key.
 *
 * Searches for the node with the given key in the appropriate bucket and
 * removes it from the chain. Updates the links of adjacent nodes and
 * decrements the item count. Deallocates the node's memory.
 *
 * @param curKey The key of the node to remove.
 * @return true if successfully removed; false otherwise.
 */
bool HashTable::remove(int curKey) {
    int hashCode = calculateHashCode(curKey);
    HashNode* current = table[hashCode];

    while (current != nullptr) {
        if (current->key == curKey) {
            // Node found, remove it
            if (current->prev != nullptr) {
                current->prev->next = current->next;
            } else {
                // Removing head of chain
                table[hashCode] = current->next;
            }

            if (current->next != nullptr) {
                current->next->prev = current->prev;
            }

            delete current;
            numberOfItems--;
            return true;
        }
        current = current->next;
    }

    return false; // Key not found
}

/**
 * @brief Removes all entries from the hash table.
 *
 * Iterates through all buckets and deallocates memory for all nodes in each
 * chain. Resets all bucket pointers to nullptr and item count to 0.
 */
void HashTable::clear() {
    for (int i = 0; i < numberOfBuckets; i++) {
        HashNode* current = table[i];

        while (current != nullptr) {
            HashNode* next = current->next;
            delete current;
            current = next;
        }

        table[i] = nullptr;
    }

    numberOfItems = 0;
}

/**
 * @brief Retrieves a node from the table based on key.
 *
 * Searches for a node with the specified key in the appropriate bucket.
 * Returns a pointer to the HashNode if found.
 *
 * @param curKey The key to search for.
 * @return Pointer to the corresponding HashNode if found; nullptr otherwise.
 */
HashNode* HashTable::getItem(int curKey) {
    int hashCode = calculateHashCode(curKey);
    HashNode* current = table[hashCode];

    while (current != nullptr) {
        if (current->key == curKey) {
            return current;
        }
        current = current->next;
    }

    return nullptr; // Not found
}

/**
 * @brief Checks if a key exists in the table.
 *
 * Searches for a node with the specified key by calling getItem.
 * Returns true if the key is found in the hash table.
 *
 * @param curKey The key to check.
 * @return true if found; false otherwise.
 */
bool HashTable::contains(int curKey) {
    return getItem(curKey) != nullptr;
}

/**
 * @brief Prints the contents of the hash table to the console and output file.
 *
 * Iterates through all buckets and prints each bucket's contents. For empty
 * buckets, prints "Empty". For non-empty buckets, prints all nodes in the chain.
 * Each node's associated FIFO information is also printed.
 */
void HashTable::printTable() {
    std::ofstream& outFile = getOutFile();

    for (int i = 0; i < numberOfBuckets; i++) {
        if (table[i] == nullptr) {
            std::cout << "Bucket " << i << ": Empty" << std::endl;
            outFile << "Bucket " << i << ": Empty" << std::endl;
        } else {
            std::cout << "Bucket " << i << ": " << std::endl;
            outFile << "Bucket " << i << ": " << std::endl;

            HashNode* current = table[i];
            while (current != nullptr) {
                // Print the associated FIFO node information
                if (current->fifoNode != nullptr) {
                    current->fifoNode->printNode();
                }
                current = current->next;
            }
        }
    }
}


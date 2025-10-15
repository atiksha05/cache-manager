/**
 * @file cache_manager.cpp
 * @author FNU Atiksha & Vihaan Shah
 * @brief Implementation of the CacheManager class methods for managing a cache with hash table and FIFO list.
 *
 * This file contains the implementation of all CacheManager methods including add, remove, clear,
 * getItem, contains, and various utility functions for cache management.
 *
 * @date 2025-10-15 Created by FNU Atiksha & Vihaan Shah
 */

#include "cache_manager.h"
#include <iostream>
#include <fstream>

using namespace std;

/**
 * @brief Returns a pointer to the internal hash table.
 *
 * This method provides access to the underlying hash table used by the cache manager
 * for fast key-based lookups.
 *
 * @return Pointer to the HashTable object.
 */
HashTable* CacheManager::getTable() {
    return hashTable;
}

/**
 * @brief Returns a pointer to the internal FIFO list.
 *
 * This method provides access to the doubly linked list that maintains the FIFO
 * order of cache entries.
 *
 * @return Pointer to the DoublyLinkedList object.
 */
DoublyLinkedList* CacheManager::getList() {
    return doublyLinkedList;
}

/**
 * @brief Gets the current number of items in the cache.
 *
 * Returns the count of entries currently stored in the cache by querying
 * the hash table's item count.
 *
 * @return Number of items in the cache.
 */
int CacheManager::getSize() {
    return hashTable->getNumberOfItems();
}

/**
 * @brief Checks whether the cache is empty.
 *
 * Determines if the cache contains any entries by checking if the hash table
 * is empty.
 *
 * @return True if the cache has no entries, false otherwise.
 */
bool CacheManager::isEmpty() {
    return hashTable->isEmpty();
}

/**
 * @brief Adds a node to the cache, evicting the oldest entry if cache is full.
 *
 * This method adds a new entry to the cache. If the cache size has reached or
 * exceeded the maximum capacity, it removes the oldest entry (from the tail of
 * the FIFO list) before adding the new one. The new entry is added to the head
 * of the FIFO list and inserted into the hash table.
 *
 * @param curKey Key associated with the node.
 * @param myNode Pointer to the DllNode to be added.
 * @return True if the operation succeeds, false otherwise.
 */
bool CacheManager::add(int curKey, DllNode* myNode) {
    // Check if cache is at or over capacity
    if (getSize() >= maxCacheSize) {
        // Remove the oldest entry (tail of FIFO list)
        if (doublyLinkedList->tail != nullptr) {
            int oldKey = doublyLinkedList->tail->key;
            hashTable->remove(oldKey);
            doublyLinkedList->removeTailNode();
        }
    }

    // Create a new hash node that references the DLL node
    HashNode* newHashNode = new HashNode(curKey, myNode);

    // Add to hash table
    bool addedToHash = hashTable->add(curKey, newHashNode);

    // Add to head of FIFO list
    doublyLinkedList->insertAtHead(curKey, myNode);

    return addedToHash;
}

/**
 * @brief Removes a node from the cache based on the key.
 *
 * This method removes an entry from both the hash table and the FIFO list.
 * It first removes the entry from the hash table and then from the doubly linked list.
 *
 * @param curKey Key of the node to be removed.
 * @return True if the operation succeeds, false otherwise.
 */
bool CacheManager::remove(int curKey) {
    // Remove from hash table
    bool removedFromHash = hashTable->remove(curKey);

    // Remove from FIFO list
    if (removedFromHash) {
        doublyLinkedList->remove(curKey);
    }

    return removedFromHash;
}

/**
 * @brief Clears all entries from the cache.
 *
 * This method removes all entries from both the hash table and the FIFO list,
 * effectively emptying the entire cache.
 */
void CacheManager::clear() {
    hashTable->clear();
    doublyLinkedList->clear();
}

/**
 * @brief Retrieves a node from the cache.
 *
 * This method searches for a node with the specified key in the hash table.
 * If found, it returns a pointer to the corresponding DllNode.
 *
 * @param curKey Key of the node to retrieve.
 * @return Pointer to the DllNode if found, nullptr otherwise.
 */
DllNode* CacheManager::getItem(int curKey) {
    HashNode* hashNode = hashTable->getItem(curKey);
    if (hashNode != nullptr) {
        return hashNode->getFifoNode();
    }
    return nullptr;
}

/**
 * @brief Gets the maximum cache size.
 *
 * Returns the maximum number of entries that the cache can hold before
 * eviction occurs.
 *
 * @return Maximum number of entries the cache can hold.
 */
int CacheManager::getMaxCacheSize() {
    return maxCacheSize;
}

/**
 * @brief Checks if a specific key exists in the cache.
 *
 * This method queries the hash table to determine if an entry with the
 * specified key is present in the cache.
 *
 * @param curKey Key to check.
 * @return True if the key exists in the cache, false otherwise.
 */
bool CacheManager::contains(int curKey) {
    return hashTable->contains(curKey);
}

/**
 * @brief Prints the current contents of the cache to console and output file.
 *
 * This method outputs the complete state of the cache, including both the
 * FIFO list and the hash table contents. It provides a detailed view of
 * all entries currently stored in the cache.
 */
void CacheManager::printCache() {
    ofstream& outFile = getOutFile();

    cout << "\n\nPrinting out the cache contents\n" << endl;
    outFile << "\n\nPrinting out the cache contents\n" << endl;

    // Print FIFO List
    cout << "Here are the FIFO List contents:" << endl;
    outFile << "Here are the FIFO List contents:" << endl;
    doublyLinkedList->printList();
    cout << "End of FIFO List\n" << endl;
    outFile << "End of FIFO List\n" << endl;

    // Print Hash Table
    cout << "Here are the Hash Table contents (" << hashTable->getNumberOfItems() << " entries):" << endl;
    outFile << "Here are the Hash Table contents (" << hashTable->getNumberOfItems() << " entries):" << endl;
    hashTable->printTable();
    cout << "End of table\n" << endl;
    outFile << "End of table\n" << endl;

    cout << "End of cache contents\n" << endl;
    outFile << "End of cache contents\n" << endl;
}


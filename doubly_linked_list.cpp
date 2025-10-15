/**
 * @file doubly_linked_list.cpp
 * @author FNU Atiksha & Vihaan Shah
 * @brief Implementation of the DoublyLinkedList class methods for managing a doubly linked list.
 *
 * This file contains the implementation of all DoublyLinkedList methods including insertion,
 * deletion, traversal, and utility functions for managing nodes in the list.
 *
 * @date 2025-10-15 Created by FNU Atiksha & Vihaan Shah
 */

#include "doubly_linked_list.h"
#include <iostream>
#include <fstream>

using namespace std;

/**
 * @brief Provides access to the shared output file stream.
 *
 * @return Reference to the output file stream.
 */
extern ofstream& getOutFile();

/**
 * @brief Constructs an empty doubly linked list.
 *
 * Initializes the head and tail pointers to nullptr and sets the size to 0.
 */
DoublyLinkedList::DoublyLinkedList() {
    head = nullptr;
    tail = nullptr;
    size = 0;
}

/**
 * @brief Destroys the list and releases all memory.
 *
 * Clears all nodes from the list before destruction to prevent memory leaks.
 */
DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

/**
 * @brief Returns the number of entries in the list.
 *
 * Returns the current count of nodes in the doubly linked list.
 *
 * @return Number of nodes in the list.
 */
int DoublyLinkedList::getSize() {
    return size;
}

/**
 * @brief Checks whether the list is empty.
 *
 * Determines if the list contains any nodes by checking if size is 0.
 *
 * @return True if the list is empty, false otherwise.
 */
bool DoublyLinkedList::isEmpty() {
    return size == 0;
}

/**
 * @brief Inserts a new node at the head of the list.
 *
 * Creates a new node and adds it to the beginning of the list. Updates
 * head and tail pointers accordingly and increments the size.
 *
 * @param key Integer key for the new node.
 * @param newNode Pointer to the node to insert.
 */
void DoublyLinkedList::insertAtHead(int key, DllNode* newNode) {
    newNode->next = head;
    newNode->prev = nullptr;

    if (head != nullptr) {
        head->prev = newNode;
    }

    head = newNode;

    if (tail == nullptr) {
        tail = newNode;
    }

    size++;
}

/**
 * @brief Inserts a new node at the tail of the list.
 *
 * Creates a new node and adds it to the end of the list. Updates
 * head and tail pointers accordingly and increments the size.
 *
 * @param key Integer key for the new node.
 * @param newNode Pointer to the node to insert.
 */
void DoublyLinkedList::insertAtTail(int key, DllNode* newNode) {
    newNode->next = nullptr;
    newNode->prev = tail;

    if (tail != nullptr) {
        tail->next = newNode;
    }

    tail = newNode;

    if (head == nullptr) {
        head = newNode;
    }

    size++;
}

/**
 * @brief Removes the node with the given key from the list.
 *
 * Searches for a node with the specified key and removes it from the list.
 * Updates the links of adjacent nodes and decrements the size. Deallocates
 * the node's memory.
 *
 * @param key The key of the node to remove.
 */
void DoublyLinkedList::remove(int key) {
    DllNode* current = head;

    while (current != nullptr) {
        if (current->key == key) {
            // Node found, remove it
            if (current->prev != nullptr) {
                current->prev->next = current->next;
            } else {
                // Removing head
                head = current->next;
            }

            if (current->next != nullptr) {
                current->next->prev = current->prev;
            } else {
                // Removing tail
                tail = current->prev;
            }

            delete current;
            size--;
            return;
        }
        current = current->next;
    }
}

/**
 * @brief Removes the first node (head) of the list.
 *
 * Deletes the head node and updates the head pointer to the next node.
 * Decrements the size and deallocates the node's memory.
 */
void DoublyLinkedList::removeHeaderNode() {
    if (head == nullptr) {
        return;
    }

    DllNode* temp = head;
    head = head->next;

    if (head != nullptr) {
        head->prev = nullptr;
    } else {
        // List is now empty
        tail = nullptr;
    }

    delete temp;
    size--;
}

/**
 * @brief Removes the last node (tail) of the list.
 *
 * Deletes the tail node and updates the tail pointer to the previous node.
 * Decrements the size and deallocates the node's memory.
 */
void DoublyLinkedList::removeTailNode() {
    if (tail == nullptr) {
        return;
    }

    DllNode* temp = tail;
    tail = tail->prev;

    if (tail != nullptr) {
        tail->next = nullptr;
    } else {
        // List is now empty
        head = nullptr;
    }

    delete temp;
    size--;
}

/**
 * @brief Moves the node with the given key to the head of the list.
 *
 * Finds the node with the specified key, removes it from its current position,
 * and reinserts it at the head of the list. This is useful for implementing
 * LRU cache policies.
 *
 * @param key Key of the node to move.
 */
void DoublyLinkedList::moveNodeToHead(int key) {
    if (head == nullptr || head->key == key) {
        return; // Already at head or list is empty
    }

    DllNode* current = head;

    // Find the node with the given key
    while (current != nullptr && current->key != key) {
        current = current->next;
    }

    if (current == nullptr) {
        return; // Node not found
    }

    // Remove node from current position
    if (current->prev != nullptr) {
        current->prev->next = current->next;
    }

    if (current->next != nullptr) {
        current->next->prev = current->prev;
    } else {
        // Removing tail
        tail = current->prev;
    }

    // Insert at head
    current->next = head;
    current->prev = nullptr;
    head->prev = current;
    head = current;
}

/**
 * @brief Moves the node with the given key to the tail of the list.
 *
 * Finds the node with the specified key, removes it from its current position,
 * and reinserts it at the tail of the list.
 *
 * @param key Key of the node to move.
 */
void DoublyLinkedList::moveNodeToTail(int key) {
    if (tail == nullptr || tail->key == key) {
        return; // Already at tail or list is empty
    }

    DllNode* current = head;

    // Find the node with the given key
    while (current != nullptr && current->key != key) {
        current = current->next;
    }

    if (current == nullptr) {
        return; // Node not found
    }

    // Remove node from current position
    if (current->prev != nullptr) {
        current->prev->next = current->next;
    } else {
        // Removing head
        head = current->next;
    }

    if (current->next != nullptr) {
        current->next->prev = current->prev;
    }

    // Insert at tail
    current->next = nullptr;
    current->prev = tail;
    tail->next = current;
    tail = current;
}

/**
 * @brief Clears the list by deleting all nodes.
 *
 * Iterates through the list and deallocates memory for each node.
 * Resets head, tail pointers and size to initial empty state.
 */
void DoublyLinkedList::clear() {
    DllNode* current = head;

    while (current != nullptr) {
        DllNode* next = current->next;
        delete current;
        current = next;
    }

    head = nullptr;
    tail = nullptr;
    size = 0;
}

/**
 * @brief Prints the list from head to tail to the console and output file.
 *
 * Traverses the list from head to tail and outputs each node's key to both
 * the console and the output file.
 */
void DoublyLinkedList::printList() {
    ofstream& outFile = getOutFile();
    DllNode* current = head;

    while (current != nullptr) {
        cout << "FIFO Node key: " << current->key << endl;
        outFile << "FIFO Node key: " << current->key << endl;
        current = current->next;
    }
}

/**
 * @brief Prints the list from tail to head to the console and output file.
 *
 * Traverses the list from tail to head and outputs each node's key to both
 * the console and the output file in reverse order.
 */
void DoublyLinkedList::reversePrintList() {
    ofstream& outFile = getOutFile();
    DllNode* current = tail;

    while (current != nullptr) {
        cout << "FIFO Node key: " << current->key << endl;
        outFile << "FIFO Node key: " << current->key << endl;
        current = current->prev;
    }
}


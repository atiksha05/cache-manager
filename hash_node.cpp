/**
 * @file hash_node.cpp
 * @brief This implementation file defines the methods declared in the hash_node.h file.
 *
 * @date 2024-09-23 Created by ChatGPT
 * @date 2024-10-17 Modified by jhui
 * @date 2025-01-11 Modified by H. Hui: added support for hash table integration with FIFO nodes
 * @date 2025-06-05 Modified by H. Hui; added additional doxygen style comments
 */

#include "hash_node.h"
#include "dll_node.h"

 /**
  * @brief Constructs a HashNode with a given key and associated FIFO node.
  *
  * @param myKeyValue The key value for this hash node.
  * @param myFifoNode Pointer to the associated node in the doubly linked list (FIFO).
  */
HashNode::HashNode(int myKeyValue, DllNode* myFifoNode) {
    key = myKeyValue;
    fifoNode = myFifoNode;
}

/**
 * @brief Retrieves the associated FIFO node.
 *
 * @return Pointer to the DllNode object.
 */
DllNode* HashNode::getFifoNode() {
    return fifoNode;
}

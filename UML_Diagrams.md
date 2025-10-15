# UML Diagrams for Milestone 3 - Cache Manager Project

**Authors:** FNU Atiksha & Vihaan Shah  
**Date:** October 15, 2025  
**Summary:** UML Class Diagram and Sequence Diagram for Cache Manager Implementation

---

## 1. UML Class Diagram

```
┌─────────────────────────────────────────────────────────────────┐
│                          CacheManager                            │
├─────────────────────────────────────────────────────────────────┤
│ - hashTable: HashTable*                                          │
│ - doublyLinkedList: DoublyLinkedList*                           │
│ - maxCacheSize: int                                              │
├─────────────────────────────────────────────────────────────────┤
│ + CacheManager(myMaxCacheSize: int, myHashTableSize: int)      │
│ + getTable(): HashTable*                                         │
│ + getList(): DoublyLinkedList*                                  │
│ + getSize(): int                                                 │
│ + isEmpty(): bool                                                │
│ + add(curKey: int, myNode: DllNode*): bool                      │
│ + remove(curKey: int): bool                                      │
│ + clear(): void                                                  │
│ + getItem(curKey: int): DllNode*                                │
│ + getMaxCacheSize(): int                                         │
│ + contains(curKey: int): bool                                    │
│ + printCache(): void                                             │
└─────────────────────────────────────────────────────────────────┘
                    │                            │
                    │ 1                          │ 1
                    ▼                            ▼
    ┌───────────────────────────┐  ┌──────────────────────────────┐
    │      HashTable            │  │    DoublyLinkedList          │
    ├───────────────────────────┤  ├──────────────────────────────┤
    │ - table: HashNode**       │  │ + head: DllNode*             │
    │ - numberOfItems: int      │  │ + tail: DllNode*             │
    │ - numberOfBuckets: int    │  │ + size: int                  │
    ├───────────────────────────┤  ├──────────────────────────────┤
    │ + HashTable()             │  │ + DoublyLinkedList()         │
    │ + HashTable(size: int)    │  │ + ~DoublyLinkedList()        │
    │ + getTable(): HashNode**  │  │ + getSize(): int             │
    │ + getSize(): int          │  │ + isEmpty(): bool            │
    │ + calculateHashCode(      │  │ + insertAtHead(key: int,     │
    │     key: int): int        │  │     node: DllNode*): void    │
    │ + isEmpty(): bool         │  │ + insertAtTail(key: int,     │
    │ + getNumberOfItems(): int │  │     node: DllNode*): void    │
    │ + add(key: int,           │  │ + remove(key: int): void     │
    │     node: HashNode*): bool│  │ + removeHeaderNode(): void   │
    │ + remove(key: int): bool  │  │ + removeTailNode(): void     │
    │ + clear(): void           │  │ + moveNodeToHead(key: int):  │
    │ + getItem(key: int):      │  │     void                     │
    │     HashNode*             │  │ + moveNodeToTail(key: int):  │
    │ + contains(key: int): bool│  │     void                     │
    │ + printTable(): void      │  │ + clear(): void              │
    └───────────────────────────┘  │ + printList(): void          │
                │                   │ + reversePrintList(): void   │
                │ 0..*              └──────────────────────────────┘
                ▼                               │ 0..*
    ┌───────────────────────────┐              ▼
    │       HashNode            │  ┌──────────────────────────────┐
    ├───────────────────────────┤  │         DllNode              │
    │ + key: int                │  ├──────────────────────────────┤
    │ + hashCode: int           │  │ + key: int                   │
    │ + next: HashNode*         │  │ + fullName: string           │
    │ + prev: HashNode*         │  │ + address: string            │
    │ + fifoNode: DllNode*      │◄─┤ + city: string               │
    ├───────────────────────────┤  │ + state: string              │
    │ + HashNode(key: int,      │  │ + zip: string                │
    │     node: DllNode*)       │  │ + prev: DllNode*             │
    │ + getFifoNode(): DllNode* │  │ + next: DllNode*             │
    └───────────────────────────┘  ├──────────────────────────────┤
                                    │ + DllNode(value: int)        │
                                    │ + DllNode(value: int,        │
                                    │     fullName: string,        │
                                    │     address: string,         │
                                    │     city: string,            │
                                    │     state: string,           │
                                    │     zip: string)             │
                                    │ + printNode(): void          │
                                    └──────────────────────────────┘
```

---

## 2. UML Sequence Diagram

### Scenario: Adding an Item to the Cache with FIFO Eviction

```
Actor        CacheManager    HashTable    DoublyLinkedList    HashNode    DllNode
  │                │              │                │              │           │
  │─add(key,node)─>│              │                │              │           │
  │                │              │                │              │           │
  │                │─getSize()───>│                │              │           │
  │                │<─returns n──-│                │              │           │
  │                │              │                │              │           │
  │        [if n >= maxCacheSize] │                │              │           │
  │                │              │                │              │           │
  │                │              │     tail.key   │              │           │
  │                │──────────────┼───────────────>│              │           │
  │                │              │    <returns k> │              │           │
  │                │              │                │              │           │
  │                │─remove(k)───>│                │              │           │
  │                │              │ [find & delete]│              │           │
  │                │<─returns────-│                │              │           │
  │                │              │                │              │           │
  │                │              │  removeTailNode()             │           │
  │                │──────────────┼───────────────>│              │           │
  │                │              │                │[delete tail] │           │
  │                │              │                │──────────────┼─────X     │
  │                │<─────────────┼────────────────┤              │           │
  │                │              │                │              │           │
  │                │    create    │                │              │           │
  │                │──────────────┼────────────────┼──────────────>           │
  │                │              │                │              │           │
  │                │              │                │          HashNode(key,node)
  │                │              │                │              │           │
  │                │─add(key,node)>                │              │           │
  │                │              │ [insert to     │              │           │
  │                │              │  hash bucket]  │              │           │
  │                │<─returns true┤                │              │           │
  │                │              │                │              │           │
  │                │              │  insertAtHead(key, node)      │           │
  │                │──────────────┼───────────────>│              │           │
  │                │              │                │[insert node  │           │
  │                │              │                │ at head]     │           │
  │                │<─────────────┼────────────────┤              │           │
  │                │              │                │              │           │
  │<─returns true─-│              │                │              │           │
  │                │              │                │              │           │
```

---

**End of UML Documentation**

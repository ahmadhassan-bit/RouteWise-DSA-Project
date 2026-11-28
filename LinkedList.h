#ifndef LINKEDLIST_H
#define LINKEDLIST_H

// Doubly linked list with head and tail pointers.
// Used for customers, parcels, delivery history, queue storage and graph adjacency lists.
//
// Keeping both ends lets the list add or remove at either side without walking
// through the nodes. Each node also keeps a link to its previous neighbour.

template <typename T>
struct ListNode {
    T data;
    ListNode* next;
    ListNode* prev;

    ListNode(const T& value) : data(value), next(nullptr), prev(nullptr) {}
};

template <typename T>
class LinkedList {
private:
    ListNode<T>* head;
    ListNode<T>* tail;
    int count;

public:
    // An empty list has no end nodes and its size starts at zero.
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}
    ~LinkedList() { clear(); }

    // Nodes are owned by this list, so copying the pointers would cause
    // two lists to try to delete the same nodes.
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // Add after the current tail. The first node becomes both head and tail.
    void pushBack(const T& value) {
        ListNode<T>* node = new ListNode<T>(value);
        if (tail == nullptr) {
            head = tail = node;
        } else {
            node->prev = tail;
            tail->next = node;
            tail = node;
        }
        count++;
    }

    // Add before the current head. The first node again occupies both ends.
    void pushFront(const T& value) {
        ListNode<T>* node = new ListNode<T>(value);
        if (head == nullptr) {
            head = tail = node;
        } else {
            node->next = head;
            head->prev = node;
            head = node;
        }
        count++;
    }

    // popFront and popBack require a non-empty list (check isEmpty() first).
    // After removing the only node, both end pointers must become null.
    T popFront() {
        ListNode<T>* node = head;
        T value = node->data;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        else head->prev = nullptr;
        delete node;
        count--;
        return value;
    }

    T popBack() {
        ListNode<T>* node = tail;
        T value = node->data;
        tail = tail->prev;
        if (tail == nullptr) head = nullptr;
        else tail->next = nullptr;
        delete node;
        count--;
        return value;
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

    // Expose the end nodes for the parts of the project that traverse the list.
    ListNode<T>* getHead() const { return head; }
    ListNode<T>* getTail() const { return tail; }

    // Delete every node, then restore the same state as a newly created list.
    void clear() {
        while (head != nullptr) {
            ListNode<T>* next = head->next;
            delete head;
            head = next;
        }
        tail = nullptr;
        count = 0;
    }
};

#endif

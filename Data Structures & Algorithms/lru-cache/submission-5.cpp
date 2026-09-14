class ListNode
{
    public:
        int data;
        ListNode* prev;
        ListNode* next;
        int key;

        ListNode(int val, int keyOfNode)
        {
            data = val;
            key = keyOfNode;
            prev = NULL;
            next = NULL;
        }
};

// returning updated head pointer
ListNode* deleteTailAndUpdateHead(ListNode* head)
{
    // NULL node
    if(head == NULL)
    {
        return NULL;
    }

    // 1 node
    if(head->next == head)
    {
        return NULL;
    }

    ListNode* tail = head->prev; // O(1)

    ListNode* prevOfTail = tail->prev;
    prevOfTail->next = head;
    head->prev = prevOfTail;

    return head;
}

// delete node at current address and update head
// returns updated head pointer
ListNode* deleteListNodeAndUpdateHead(ListNode* curr, ListNode* head)
{
    // apply condition when list size is 0, 1, 2
    if(curr == NULL)
    {
        return NULL;
    }

    // 1 node
    if(curr->next == curr)
    {
        return NULL;
    }

    // 2 or more nodes condition
    
    // if to be deleted node is head itself, then need to update head pointer
    // if(curr == head)
    // {
    //     ListNode* headNext = head->next;
    //     ListNode* headPrev = head->prev;

    //     headPrev->next = headNext;
    //     headNext-prev = headPrev;
    //     head = headNext;
    //     return;
    // }

    ListNode* prevOfCurr = curr->prev;
    ListNode* nextOfCurr = curr->next;

    prevOfCurr->next = nextOfCurr;
    nextOfCurr->prev = prevOfCurr;

    if(curr == head)
    {
        head = nextOfCurr;
    }

    return head;

}

// return updated head pointer
ListNode* insertAtBeginAndUpdateHead(ListNode* newNode, ListNode* head)
{
    // NULL node
    if(head == NULL)
    {
        newNode->next = newNode;
        newNode->prev = newNode;
        head = newNode;
        return head;
    }

    ListNode* tail = head->prev;
    tail->next = newNode;
    newNode->prev = tail;
    newNode->next=head;
    head->prev=newNode;

    head = newNode;
    return head;
}


class LRUCache {
public:
/*
Approach: In detailed approaches from naive to circula DLL and HashMap is solved in notes
- Initialization:
    - initialize a doubly linked list, and capacity as a variable
    - create hashMap<key, list node address>, so that key-based access can be done in O(1)
- get:
    - get address of list node using hash map
    - get() is called -> means key is considered used
        - so put the key on front/top of linked list
        - delete from current position
            - to support O(1) deletion, need access to previous of current node
                - thats why double linked list is used
        - insert at top
- set:
    - check if key is already present
        - delete current one, create new node with updated value,
        and add at list front, because of used() condition
    - if not present,
        - then insert key at front
        - check if list size is exceeding capacity,
            - maintain a size var, and increment when put() of new element
            - if yes, then drop last element
                - accessing last element using O(1) through prev of list head, 
                thats why circular list is used here.

    AI SUggestions:
    The runtime error occurs because of how the head (dllHead) is managed and how the first node is inserted.

    owever, when you insert the very first element into your cache, dllHead is NULL. Inside insertListNode(), the check if(currentHead == NULL) return; triggers, and the function exits without doing anything.As a result, dllHead is assigned to newNode, but its next and prev pointers remain NULL. When the second element is inserted, dllHead->prev is NULL, causing a Segmentation Fault (runtime error) when trying to access prev->next.2. Eviction Size Tracking BugWhen you evict the least recently used (LRU) node, you delete the node but forget to decrement size. While it might not crash immediately here, it will break your capacity limits on subsequent put operations.

    delete op is running into 
    =================================================================
==3==ERROR: AddressSanitizer: heap-use-after-free on address 0x503000000290 at pc 0x64cb6c0cdfe8 bp 0x7ffde7b7d910 sp 0x7ffde7b7d908
WRITE of size 8 at 0x503000000290 thread T0
    #0 0x64cb6c0cdfe7 in deleteListNode(ListNode*, ListNode*) /box/main.cpp:72:20
    #1 0x64cb6c0cdfe7 in LRUCache::put(int, int) /box/main.cpp:181:13
    #2 0x64cb6c0cadeb in main /box/main.cpp:316:25
    #3 0x7318e295f1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 328820b908de8ea1ef79afa8995e302e819163d7)
    #4 0x7318e295f28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 328820b908de8ea1ef79afa8995e302e819163d7)
    #5 0x64cb6bfe44e4 in _start (/box/main+0x2d4e4) (BuildId: 33222bb8a970ac09d61a8214167f37a0b533009d)

0x503000000290 is located 16 bytes inside of 32-byte region [0x503000000280,0x5030000002a0)
freed by thread T0 here:
    #0 0x64cb6c0c6616 in operator delete(void*, unsigned long) (/box/main+0x10f616) (BuildId: 33222bb8a970ac09d61a8214167f37a0b533009d)
    #1 0x64cb6c0cdd2c in LRUCache::put(int, int) /box/main.cpp:211:17
    #2 0x64cb6c0cadeb in main /box/main.cpp:316:25
    #3 0x7318e295f1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 328820b908de8ea1ef79afa8995e302e819163d7)
    #4 0x7318e295f28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 328820b908de8ea1ef79afa8995e302e819163d7)
    #5 0x64cb6bfe44e4 in _start (/box/main+0x2d4e4) (BuildId: 33222bb8a970ac09d61a8214167f37a0b533009d)

previously allocated by thread T0 here:
    #0 0x64cb6c0c5991 in operator new(unsigned long) (/box/main+0x10e991) (BuildId: 33222bb8a970ac09d61a8214167f37a0b533009d)
    #1 0x64cb6c0cd76c in LRUCache::put(int, int) /box/main.cpp:193:33
    #2 0x64cb6c0cadeb in main /box/main.cpp:316:25
    #3 0x7318e295f1c9  (/lib/x86_64-linux-gnu/libc.so.6+0x2a1c9) (BuildId: 328820b908de8ea1ef79afa8995e302e819163d7)
    #4 0x7318e295f28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 328820b908de8ea1ef79afa8995e302e819163d7)
    #5 0x64cb6bfe44e4 in _start (/box/main+0x2d4e4) (BuildId: 33222bb8a970ac09d61a8214167f37a0b533009d)

SUMMARY: AddressSanitizer: heap-use-after-free /box/main.cpp:72:20 in deleteListNode(ListNode*, ListNode*)

... ASan shadow memory details omitted

Solve cleanly by writing basic functions on pen-paper or using standard C++ method for circular DLL

- to solve these errors, need to convert insert and delete operation functions
    - case wise: NULL node, single node, double node, multiple node
    - update head pointer as it can change during insert/delete ops

    https://github.com/jpvaishnav/Profile/blob/main/images/lru_circular_dll_updates.jpg
*/
    int cap;
    int size;
    unordered_map<int, ListNode*> keyListnodeMap;
    ListNode* dllHead;

    LRUCache(int capacity) {
        cap = capacity; // max
        size = 0; // current value
        //keyListnodeMap = new unordered_map<int, ListNode*>();

        // initialize dll head
        dllHead = NULL;
    }
    
    int get(int key) {
        if(keyListnodeMap.find(key) != keyListnodeMap.end())
        {
            // key already exits
            ListNode* keyNode = keyListnodeMap[key];
            int value = keyNode->data;

            // delete from current node
            dllHead = deleteListNodeAndUpdateHead(keyNode, dllHead);

            // move to front
            dllHead = insertAtBeginAndUpdateHead(keyNode, dllHead);
            // no need to change hash map now, because address is still same

            return value;
        }
        else
        {
            // does not exist
            return -1;
        }
    }
    
    void put(int key, int value) {
        if(keyListnodeMap.find(key) != keyListnodeMap.end())
        {
            // key already exits
            ListNode* keyNode = keyListnodeMap[key];
            // delete from current node
            dllHead = deleteListNodeAndUpdateHead(keyNode, dllHead);

            //update new value
            keyNode->data = value;

            // move to front
            dllHead = insertAtBeginAndUpdateHead(keyNode, dllHead);
            //dllHead = keyNode;
        }
        else
        {
            // create new node
            ListNode* newNode = new ListNode(value, key);
            keyListnodeMap[key] = newNode;
            size++;
            // move to front
            dllHead = insertAtBeginAndUpdateHead(newNode, dllHead);
            //dllHead = newNode;

            //cout<<"inserted key-val "<<key<<" "<<value<<"size: "<< size<< "cap: "<<cap<<endl;

            // new node is inserted, so check capacity exceeding condition
            if(size > cap)
            {
                ListNode* lruNode = dllHead->prev;
                //cout<< "deleting node "<<lruNode->key << " "<<lruNode->data<<endl;
                // when deleting node, also delete from hashMap, and delete address
                keyListnodeMap.erase(lruNode->key);
                dllHead = deleteTailAndUpdateHead(dllHead);
                size--;
                delete lruNode;
                // need key as well in data here? to delete from Hash map
            }
        }
    }
};

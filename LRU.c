
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 1009
#define DATA_SIZE 256

typedef struct Node {
    int key;
    char data[DATA_SIZE];
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct HashEntry {
    int key;
    Node *node;
    struct HashEntry *next;
} HashEntry;

typedef struct {
    int capacity;
    int size;
    Node *head;
    Node *tail;
    HashEntry *table[HASH_SIZE];
} LRUCache;

int hashFunction(int key) {
    unsigned int value = (unsigned int)key;
    return value % HASH_SIZE;
}

HashEntry *searchHash(LRUCache *cache, int key) {
    int index = hashFunction(key);

    HashEntry *temp = cache->table[index];

    while (temp != NULL) {
        if (temp->key == key)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

void insertHash(LRUCache *cache, int key, Node *node) {
    int index = hashFunction(key);

    HashEntry *entry = malloc(sizeof(HashEntry));

    if (entry == NULL) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    entry->key = key;
    entry->node = node;
    entry->next = cache->table[index];

    cache->table[index] = entry;
}

void deleteHash(LRUCache *cache, int key) {
    int index = hashFunction(key);

    HashEntry *temp = cache->table[index];
    HashEntry *prev = NULL;

    while (temp != NULL) {
        if (temp->key == key) {
            if (prev == NULL)
                cache->table[index] = temp->next;
            else
                prev->next = temp->next;

            free(temp);
            return;
        }

        prev = temp;
        temp = temp->next;
    }
}

void removeNode(LRUCache *cache, Node *node) {
    if (node->prev != NULL)
        node->prev->next = node->next;
    else
        cache->head = node->next;

    if (node->next != NULL)
        node->next->prev = node->prev;
    else
        cache->tail = node->prev;

    node->prev = NULL;
    node->next = NULL;
}

void insertAtFront(LRUCache *cache, Node *node) {
    node->prev = NULL;
    node->next = cache->head;

    if (cache->head != NULL)
        cache->head->prev = node;
    else
        cache->tail = node;

    cache->head = node;
}

LRUCache *createCache(int capacity) {
    if (capacity <= 0)
        return NULL;

    LRUCache *cache = calloc(1, sizeof(LRUCache));

    if (cache == NULL)
        return NULL;

    cache->capacity = capacity;
    cache->size = 0;
    cache->head = NULL;
    cache->tail = NULL;

    return cache;
}

char *get(LRUCache *cache, int key) {
    if (cache == NULL)
        return NULL;

    HashEntry *entry = searchHash(cache, key);

    if (entry == NULL)
        return NULL;

    Node *node = entry->node;

    removeNode(cache, node);
    insertAtFront(cache, node);

    return node->data;
}

void put(LRUCache *cache, int key, const char *value) {
    if (cache == NULL || value == NULL)
        return;

    HashEntry *entry = searchHash(cache, key);

    if (entry != NULL) {
        Node *node = entry->node;

        snprintf(node->data, DATA_SIZE, "%s", value);

        removeNode(cache, node);
        insertAtFront(cache, node);

        return;
    }

    if (cache->size == cache->capacity) {
        Node *lru = cache->tail;

        deleteHash(cache, lru->key);
        removeNode(cache, lru);

        free(lru);

        cache->size--;
    }

    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        perror("Memory allocation failed");
        return;
    }

    newNode->key = key;
    snprintf(newNode->data, DATA_SIZE, "%s", value);

    newNode->prev = NULL;
    newNode->next = NULL;

    insertAtFront(cache, newNode);
    insertHash(cache, key, newNode);

    cache->size++;
}

void freeCache(LRUCache *cache) {
    if (cache == NULL)
        return;

    Node *temp = cache->head;

    while (temp != NULL) {
        Node *next = temp->next;
        free(temp);
        temp = next;
    }

    for (int i = 0; i < HASH_SIZE; i++) {
        HashEntry *entry = cache->table[i];

        while (entry != NULL) {
            HashEntry *next = entry->next;
            free(entry);
            entry = next;
        }
    }

    free(cache);
}

int main() {
    LRUCache *cache = NULL;

    char command[30];
    char value[DATA_SIZE];

    int capacity;
    int key;

    while (scanf("%29s", command) == 1) {

        if (strcmp(command, "createCache") == 0) {
            scanf("%d", &capacity);

            freeCache(cache);
            cache = createCache(capacity);

        } else if (strcmp(command, "put") == 0) {
            scanf("%d %255s", &key, value);

            put(cache, key, value);

        } else if (strcmp(command, "get") == 0) {
            scanf("%d", &key);

            char *result = get(cache, key);

            if (result != NULL)
                printf("%s\n", result);
            else
                printf("NULL\n");

        } else if (strcmp(command, "exit") == 0) {
            break;
        }
    }

    freeCache(cache);

    return 0;
}

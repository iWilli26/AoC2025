#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hashtable.h"

static ht_item DELETED = {NULL, NULL};

static void *check_alloc(void *ptr) {
  if (ptr == NULL) {
    perror("hashtable: out of memory");
    exit(EXIT_FAILURE);
  }
  return ptr;
}

static int ht_hash(const char *key, int size) {
  unsigned long hash = 5381;
  for (const unsigned char *c = (const unsigned char *)key; *c != '\0'; c++) {
    hash = hash * 33 + *c;
  }
  return (int)(hash % (unsigned long)size);
}

ht_hash_table *ht_new(int size) {
  ht_hash_table *ht = check_alloc(malloc(sizeof(ht_hash_table)));
  ht->size = size < 1 ? 1 : size;
  ht->count = 0;
  ht->items = check_alloc(calloc((size_t)ht->size, sizeof(ht_item *)));
  return ht;
}

static void ht_del_item(ht_item *item) {
  free(item->key);
  free(item->value);
  free(item);
}

void ht_del_hash_table(ht_hash_table *ht) {
  for (int i = 0; i < ht->size; i++) {
    ht_item *item = ht->items[i];
    if (item != NULL && item != &DELETED) {
      ht_del_item(item);
    }
  }
  free(ht->items);
  free(ht);
}

static void ht_grow(ht_hash_table *ht) {
  ht_hash_table *bigger = ht_new(ht->size * 2);
  for (int i = 0; i < ht->size; i++) {
    ht_item *item = ht->items[i];
    if (item != NULL && item != &DELETED) {
      ht_insert(bigger, item->key, item->value);
    }
  }

  ht_item **old_items = ht->items;
  int old_size = ht->size;
  ht->items = bigger->items;
  ht->size = bigger->size;
  bigger->items = old_items;
  bigger->size = old_size;
  ht_del_hash_table(bigger);
}

void ht_insert(ht_hash_table *ht, const char *key, const char *value) {
  if ((ht->count + 1) * 10 > ht->size * 7) {
    ht_grow(ht);
  }
  int index = ht_hash(key, ht->size);
  int free_slot = -1;

  for (int i = 0; i < ht->size; i++) {
    ht_item *item = ht->items[index];
    if (item == NULL) {
      if (free_slot == -1) {
        free_slot = index;
      }
      break;
    }
    if (item == &DELETED) {
      if (free_slot == -1) {
        free_slot = index;
      }
    } else if (strcmp(item->key, key) == 0) {
      char *new_value = check_alloc(strdup(value));
      free(item->value);
      item->value = new_value;
      return;
    }
    index = (index + 1) % ht->size;
  }

  ht_item *item = check_alloc(malloc(sizeof(ht_item)));
  item->key = check_alloc(strdup(key));
  item->value = check_alloc(strdup(value));
  ht->items[free_slot] = item;
  ht->count++;
}

static int ht_find_index(const ht_hash_table *ht, const char *key) {
  int index = ht_hash(key, ht->size);

  for (int i = 0; i < ht->size; i++) {
    ht_item *item = ht->items[index];
    if (item == NULL) {
      return -1;
    }
    if (item != &DELETED && strcmp(item->key, key) == 0) {
      return index;
    }
    index = (index + 1) % ht->size;
  }
  return -1;
}

const char *ht_search(const ht_hash_table *ht, const char *key) {
  int index = ht_find_index(ht, key);
  return index == -1 ? NULL : ht->items[index]->value;
}

void ht_delete(ht_hash_table *ht, const char *key) {
  int index = ht_find_index(ht, key);
  if (index == -1) {
    return;
  }
  ht_del_item(ht->items[index]);
  ht->items[index] = &DELETED;
  ht->count--;
}

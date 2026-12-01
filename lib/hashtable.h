//
// Created by willi on 04/12/2025.
//

#ifndef AOC2025_HASHTABLE_H
#define AOC2025_HASHTABLE_H

typedef struct {
  char *key;
  char *value;
} ht_item;

typedef struct {
  int size;
  int count;
  ht_item **items;
} ht_hash_table;

ht_hash_table *ht_new(int size);

void ht_del_hash_table(ht_hash_table *ht);

void ht_insert(ht_hash_table *ht, const char *key, const char *value);

const char *ht_search(const ht_hash_table *ht, const char *key);

void ht_delete(ht_hash_table *ht, const char *key);

#endif // AOC2025_HASHTABLE_H

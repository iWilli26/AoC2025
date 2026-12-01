//
// Created by willi on 04/12/2025.
//

#ifndef AOC2025_HASHTABLE_H
#define AOC2025_HASHTABLE_H

typedef struct {
  char *key;
  int value;
} ht_item;

typedef struct {
  int size;
  int count;
  ht_item **items;
} ht_hash_table;

ht_hash_table *ht_new(int size);

void ht_del_hash_table(ht_hash_table *ht);

// Sets key to value (adds it, or overwrites the existing value).
void ht_insert(ht_hash_table *ht, const char *key, int value);

// Returns a pointer to the value stored for key, or NULL if key is absent.
// The pointer can be used to modify the value in place, e.g. (*p)++.
// It stays valid until the next ht_insert or ht_delete on this table.
int *ht_search(const ht_hash_table *ht, const char *key);

void ht_delete(ht_hash_table *ht, const char *key);

#endif // AOC2025_HASHTABLE_H

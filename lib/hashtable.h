#ifndef AOC2025_HASHTABLE_H
#define AOC2025_HASHTABLE_H

typedef void (*ht_free_value)(void *value);

typedef struct {
  char *key;
  void *value;
} ht_item;

typedef struct {
  int size;
  int count;
  ht_item **items;
  ht_free_value free_value;
} ht_hash_table;

ht_hash_table *ht_new(int size, ht_free_value free_value);

void ht_del_hash_table(ht_hash_table *ht);

void ht_insert(ht_hash_table *ht, const char *key, void *value);

void *ht_search(const ht_hash_table *ht, const char *key);

void ht_delete(ht_hash_table *ht, const char *key);

int ht_count(const ht_hash_table *ht);

#endif // AOC2025_HASHTABLE_H

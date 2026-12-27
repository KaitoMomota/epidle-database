char *ht_search(hashtable_t *ht, char *key)
{
    int hashed = ht->hash(key, ht->len);
    node_t *node = ht->buckets[hashed % ht->len];

    while (node != NULL) {
        if (node->hashed == hashed)
            return (node->value);
        node = node->next;
    }
    return (NULL);
}

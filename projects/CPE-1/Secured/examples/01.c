int ht_insert(hashtable_t *ht, char *key, char *value)
{
    int hashed = ht->hash(key, ht->len);
    node_t *node = malloc(sizeof(node_t));

    if (node == NULL)
        return (84);
    node->hashed = hashed;
    node->value = my_strdup(value);
    node->next = ht->buckets[hashed % ht->len];
    ht->buckets[hashed % ht->len] = node;
    return (0);
}

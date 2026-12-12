#include "hash_tables.h"
#include <string.h>

/**
 * create_node - creates a hash node with a duplicated key
 * @key: key to duplicate
 * @value: already duplicated value
 *
 * Return: new node, or NULL on failure
 */
static hash_node_t *create_node(const char *key, char *value)
{
	hash_node_t *node;

	node = malloc(sizeof(hash_node_t));
	if (node == NULL)
		return (NULL);
	node->key = strdup(key);
	if (node->key == NULL)
	{
		free(node);
		return (NULL);
	}
	node->value = value;
	node->next = NULL;
	return (node);
}

/**
 * hash_table_set - adds or updates a key/value pair
 * @ht: hash table
 * @key: nonempty key
 * @value: value to duplicate
 *
 * Return: 1 on success, or 0 on failure
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *node;
	char *copy;

	if (ht == NULL || ht->array == NULL || ht->size == 0 ||
	    key == NULL || *key == '\0' || value == NULL)
		return (0);
	index = key_index((const unsigned char *)key, ht->size);
	copy = strdup(value);
	if (copy == NULL)
		return (0);
	node = ht->array[index];
	while (node != NULL)
	{
		if (strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = copy;
			return (1);
		}
		node = node->next;
	}
	node = create_node(key, copy);
	if (node == NULL)
	{
		free(copy);
		return (0);
	}
	node->next = ht->array[index];
	ht->array[index] = node;
	return (1);
}

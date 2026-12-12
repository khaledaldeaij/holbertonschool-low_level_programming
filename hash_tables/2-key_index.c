#include "hash_tables.h"

/**
 * key_index - computes the array index of a key
 * @key: key to hash
 * @size: size of the array
 *
 * Return: array index
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	if (key == NULL || size == 0)
		return (0);
	return (hash_djb2(key) % size);
}

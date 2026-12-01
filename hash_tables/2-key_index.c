#include "hash_tables.h"

/**
 * key_index - that gives you the index of a key.
 * @key: is the key that returns the value of the called function.
 * @size: Size of the array of the hash table.
 *
 * Return: the index stored in the array of the hash table.
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	unsigned long int hash;
	unsigned long int index;

	hash = hash_djb2(key);

	index = hash % size;
	return (index);
}

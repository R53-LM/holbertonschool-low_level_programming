#include "hash_tables.h"

/**
 * hash_table_set - 
 * @ht: 
 * @key: is the key that returns the value of the called function.
 * @value: is the value that returns the value of the called function.
 *
 * Return: 
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t node;
	hash_node_t newnode;
	char *cpy;

	if (ht == NULL && key == NULL && value == NULL)
		return (0);

	if (key[0] == '\0' && value[0] == '\0')
		return (0)

	cpy = key_index(key, size);



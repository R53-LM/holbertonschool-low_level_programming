#include "lists.h"

/**
 * dlistint_len - number of elements in a linked dlistint_t list.
 * @h: pointer of nodes.
 *
 * Return: the number of elements in a linked dlistint_t list.
 */
size_t dlistint_len(const dlistint_t *h)
{
size_t n = 0;

	while (h != NULL)
	{
		n++;
		h = h->next;
	}
	return (n);
}

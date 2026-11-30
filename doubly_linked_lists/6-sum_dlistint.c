#include "lists.h"

/**
 * sum_dlistint - Returns the sum of the nodes of a doubly linked list
 * @head: Pointer to the head of the list
 *
 * Return: Integer, or 0 if it does not exist
 */
int sum_dlistint(dlistint_t *head)
{
int n = 0;

	if (head == NULL)
		return (0);
	while (head != NULL)
	{
		n += head->n;
		head = head->next;
	}
	return (n);
}

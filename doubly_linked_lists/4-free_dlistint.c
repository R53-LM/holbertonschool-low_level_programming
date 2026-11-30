#include "lists.h"

/**
 * free_dlistint - free a list.
 * @head: pointer to the first node.
 */
void free_dlistint(dlistint_t *head)
{
	dlistint_t *s;

	if (head == NULL)
		return;
	while (head)
	{
		s = head->next;
		free(head->next);
		head = s;
	}
}

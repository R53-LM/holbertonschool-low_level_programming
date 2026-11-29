#include "lists.h"

/**
 * free_list - free a list.
 * @head: pointer to the first node.
 */
void free_list(list_t *head)
{
	list_t *s;

	if (head == NULL)
		return;
	while (head)
	{
		s = head->next;
		free(head->str);
		free(head);
		head = s;
	}
}

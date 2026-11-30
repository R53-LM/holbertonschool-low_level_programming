#include "lists.h"

/**
 * get_dnodeint_at_index - returns the nth node of a doubly linked list
 * @head: pointer to the head of the list
 * @index: index of the node to retrieve
 *
 * Return: address of the node, or NULL if it does not exist
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	unsigned int y = 0;


	while (y != index)
	{
		if (!head)
			return (NULL);

		else
		{
			head = head->next;
			y++;
		}
	}

	if (head == NULL)
		return (NULL);

	return (head);
}

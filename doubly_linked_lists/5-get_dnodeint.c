#include "lists.h"

/**
 * add_dnodeint_end - returns the nth node of a dlistint_t linked list.
 * @head: pointer to the head of the list
 * @index: integer to store in the new node
 *
 * Return: the address of the element, or NULL if the operation fails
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

	if (y == '\0')
		return (NULL);

	return (head);
}

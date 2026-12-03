#include "lists.h"

/**
 * delete_dnodeint_at_index - deletes a node at a given index
 * @head: pointer to the head of the list
 * @index: index of the node to delete
 *
 * Return: 1 if successful, -1 if it fails
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{

unsigned int compteur = 0;
dlistint_t *current;

	if (head == NULL)
		return (-1);
	if (*head == NULL)
		return (-1);
	current = *head;
	while (current != NULL && compteur < index)
	{
	current = current->next;
	compteur++;
	}
	if (current == NULL)
		return (-1);
	if (index == 0)
	{
		*head = current->next;
		if (*head != NULL)
			(*head)->prev = NULL;
		free(current);
		return (1);
	}
	if (current->next != NULL)
	{
		current->next->prev = current->prev;
		current->prev->next = current->next;
	}
	free(current);
	return (1);
}

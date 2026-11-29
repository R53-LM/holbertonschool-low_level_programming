#include "lists.h"

/**
 * add_node_end - adds a new node at the end of a list
 * @head: pointer to the first node
 * @str: string to duplicate
 *
 * Return: address of the new node, or NULL if it fails
 */
list_t *add_node_end(list_t **head, const char *str)
{
	unsigned int i;
	list_t *node;
	list_t *s = NULL;

	if (!str)
		return (NULL);
	node = malloc(sizeof(list_t));
	if (node == NULL)
		return (NULL);

	node->str = strdup(str);
	if (!node->str)
	{
		free(node);
		return (NULL);
	}
	for (i = 0; str[i] != '\0'; i++)
	;
	node->len = i;

	node->next = NULL;


	if (*head == NULL)
	{
		*head = node;
	}
	else
	{
		s = *head;
		while (s->next != NULL)
		{
			s = s->next;
		}
		s->next = node;
	}
	return (node);
}

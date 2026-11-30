#include "lists.h"

/**
 * insert_dnodeint_at_index - inserts a node at a given index
 * @h: pointer to the head of the list
 * @idx: index where the new node should be inserted
 * @n: value to store in the new node
 *
 * Return: address of the new node, or NULL if it fails
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
unsigned int compteur = 0;
dlistint_t *newnode, *p, *s;

	if (h == NULL)
		return (NULL);

	if (idx == 0)
	{
		return (add_dnodeint(h, n));
	}
	p = *h;
	while (p != NULL && compteur < (idx - 1))
	{
		p = p->next;
		compteur++;
	}
	if (p == NULL)
		return (NULL);

	if (p->next == NULL)
		return (add_dnodeint_end(h, n));

	newnode = malloc(sizeof(dlistint_t));
	if (newnode == NULL)
		return (NULL);

	s = p->next;
	newnode->n = n;

	newnode->prev = p;
	newnode->next = s;
	s->prev = newnode;
	p->next = newnode;
	return (newnode);
}

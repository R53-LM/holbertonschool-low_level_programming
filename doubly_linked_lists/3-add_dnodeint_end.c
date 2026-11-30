#include "lists.h"

/**
 * add_dnodeint_end - adds a new node at the end of a dlistint_t list.
 * @head: pointer to the head of the list
 * @n: integer to store in the new node
 *
 * Return: the address of the new element, or NULL if it failed
 */
dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *newnode;
	dlistint_t *d;

	/* Garde-fou : on ne dereference jamais un pointeur NULL.
	 * Erreur a eviter : acceder a *head sans ce test. */
	if (!head)
		return (NULL);

	/* On cree le noeud sur le heap pour qu'il survive au return.
	 * Methode : toujours tester malloc, c'est le seul vrai echec. */
	newnode = malloc(sizeof(dlistint_t));
	if (newnode == NULL)
		return (NULL);

	/* malloc n'initialise rien : on ecrit CHAQUE champ nous-memes.
	 * Ici n et next ; prev sera ecrit dans chacun des deux cas. */
	newnode->n = n;
	newnode->next = NULL;	/* le nouveau noeud sera le dernier */

	/* Cas 1 : liste vide. Pas de dernier noeud a atteindre, et
	 * ne jamais ecrire d->next si d vaudrait NULL (plantage). */
	if (*head == NULL)
	{
		newnode->prev = NULL;	/* il est aussi le premier */
		*head = newnode;	/* la tete de l'appelant change */
	}
	/* Cas 2 : liste non vide. La tete ne change pas. */
	else
	{
		/* d part du premier noeud. On avance avec d, jamais
		 * avec *head, sinon on perdrait la tete de la liste. */
		d = *head;

		/* On s'arrete SUR le dernier noeud (son next est NULL),
		 * pas apres : si on allait jusqu'a NULL, on perdrait
		 * l'adresse du dernier noeud. */
		while (d->next != NULL)
			d = d->next;

		/* Deux liens, un dans chaque sens (invariants 3 et 4) :
		 * le nouveau noeud connait le dernier, et inversement.
		 * Oublier l'un des deux casse la liste dans un sens. */
		newnode->prev = d;
		d->next = newnode;
	}

	/* Un seul return : newnode n'a jamais ete reassigne apres le
	 * malloc, il contient donc bien l'adresse du nouveau noeud. */
	return (newnode);
}

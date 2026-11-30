#include "lists.h"

/**
 * add_dnodeint - adds a new node at the beginning of a dlistint_t list.
 * @head: pointer to the head of the list
 * @n: integer to store in the new node
 *
 * Return: the address of the new element, or NULL if it failed
 */
dlistint_t *add_dnodeint(dlistint_t **head, const int n)
{
	dlistint_t *newnode;

	/* head est l'adresse de la tete de l'appelant : elle doit exister */
	if (!head)
		return (NULL);

	/* le noeud est cree sur le heap pour survivre au return.
	 * malloc est le seul vrai echec : on le teste toujours */
	newnode = malloc(sizeof(dlistint_t));
	if (newnode == NULL)
		return (NULL);

	/* malloc n'initialise rien : on remplit les 3 champs */
	newnode->n = n;		/* valeur : champ n <- parametre n */
	newnode->prev = NULL;	/* il sera le premier : rien avant lui */

	/* a ce stade *head est encore l'ancienne tete, donc le bon
	 * suivant. Si la liste est vide, *head vaut NULL : c'est correct */
	newnode->next = *head;

	/* lien retour : l'ancienne tete doit pointer vers le nouveau.
	 * Le if evite d'ecrire dans le prev d'un noeud inexistant
	 * (liste vide). Erreurs a eviter : y mettre *head (le noeud
	 * pointerait sur lui-meme) ou newnode->n (un entier) */
	if (*head != NULL)
		(*head)->prev = newnode;

	/* la tete change en dernier : plus tot, on perdrait l'adresse
	 * de l'ancienne tete avant de l'avoir utilisee */
	*head = newnode;

	/* newnode n'a pas ete reassigne : c'est bien le nouveau noeud */
	return (newnode);
}

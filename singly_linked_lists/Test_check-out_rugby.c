#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Liste chaînée = équipe de rugby.
 * Chaque joueur est un maillon qui connaît l'adresse du suivant :
 * team -> [9 Lucu] -> [10 Jalibert] -> [11 ...] -> NULL
 */
typedef struct player_s
{
	int num;               /* numéro du maillot */
	char *name;            /* nom (copié sur le tas) */
	int pts;               /* points marqués */
	struct player_s *next; /* joueur suivant, NULL si dernier */
} player_t;

/*
 * add_player_end - ajoute un joueur à la fin de la liste
 *
 * Double pointeur : si la liste est vide, la tête doit changer.
 * Avec un simple pointeur on modifierait une copie, et la tête de
 * main() resterait NULL.
 */
player_t *add_player_end(player_t **head, int num, const char *name)
{
	player_t *new_p;
	player_t *tmp;

	/* Sécurité : on ne déréférence jamais un pointeur NULL */
	if (head == NULL || name == NULL)
		return (NULL);

	/* 1. Réservation du maillon sur le tas (il survit à la fonction) */
	new_p = malloc(sizeof(player_t));
	if (new_p == NULL)
		return (NULL);

	/* 2. Copie du nom (strdup = malloc + copie).
	 * Si ça échoue, on libère le maillon déjà créé : pas de fuite. */
	new_p->name = strdup(name);
	if (new_p->name == NULL)
	{
		free(new_p);
		return (NULL);
	}

	/* 3. Initialisation des champs */
	new_p->num = num;
	new_p->pts = 0;
	new_p->next = NULL; /* il sera le dernier */

	/* 4. Liste vide : il devient la tête */
	if (*head == NULL)
	{
		*head = new_p;
		return (new_p);
	}

	/* 5. Sinon on va au dernier maillon et on accroche derrière */
	tmp = *head;
	while (tmp->next != NULL)
		tmp = tmp->next;
	tmp->next = new_p;
	return (new_p);
}

/*
 * print_team - affiche les joueurs et le score total
 * const : la fonction lit les joueurs mais ne les modifie pas.
 */
void print_team(const player_t *h)
{
	int total_score = 0; /* somme des points de l'équipe */

	printf("--- Joueurs sur le terrain ---\n");
	/* h est une copie locale : le faire avancer ne change pas la tête */
	while (h != NULL)
	{
		printf(" %02d %s | %d pts\n", h->num, h->name, h->pts);
		total_score += h->pts;
		h = h->next; /* joueur suivant */
	}
	printf("Score Total : %d points\n", total_score);
}

/*
 * add_points - ajoute des points au joueur portant ce numéro
 * Simple pointeur : on modifie le contenu d'un joueur, pas la tête.
 */
void add_points(player_t *h, int num, int pts)
{
	while (h != NULL)
	{
		if (h->num == num) /* bon joueur trouvé */
		{
			h->pts += pts; /* += pour cumuler, pas écraser */
			printf("#%d %s marque %d pts !\n", h->num, h->name, pts);
			return; /* numéro unique : inutile de continuer */
		}
		h = h->next;
	}
}

/*
 * sub_player - remplacement : le nouveau prend la place exacte du sorti
 */
void sub_player(player_t **head, int out_num, int in_num, const char *in_name)
{
	player_t *curr;        /* joueur examiné */
	player_t *prev = NULL; /* joueur juste avant curr */
	player_t *new_p;       /* remplaçant */

	if (head == NULL || *head == NULL || in_name == NULL)
		return;

	/* 1. Recherche du joueur qui sort.
	 * On garde prev : une liste simple ne peut pas revenir en arrière. */
	curr = *head;
	while (curr != NULL && curr->num != out_num)
	{
		prev = curr;
		curr = curr->next;
	}
	if (curr == NULL) /* numéro introuvable */
		return;

	/* 2. Création du remplaçant (même méthode que l'ajout) */
	new_p = malloc(sizeof(player_t));
	if (new_p == NULL)
		return;
	new_p->name = strdup(in_name);
	if (new_p->name == NULL)
	{
		free(new_p);
		return;
	}
	new_p->num = in_num;
	new_p->pts = 0; /* le remplaçant repart à 0 */

	/* 3. Branchement : il pointe vers le suivant de curr... */
	new_p->next = curr->next;
	/* ...et celui d'avant pointe vers lui.
	 * prev == NULL : curr était la tête, donc la tête change. */
	if (prev == NULL)
		*head = new_p;
	else
		prev->next = new_p;

	/* 4. Affichage AVANT free (après, curr n'est plus valide) */
	printf("Sortie de #%d %s -> Entrée de #%d %s\n",
	       curr->num, curr->name, new_p->num, new_p->name);

	/* 5. Libération : le nom (contenu) puis le maillon (contenant) */
	free(curr->name);
	free(curr);
}

/*
 * red_card - expulsion définitive, sans remplaçant
 * On "saute" le maillon : prev -> curr -> suivant devient prev -> suivant
 */
void red_card(player_t **head, int num)
{
	player_t *curr;
	player_t *prev = NULL;

	if (head == NULL || *head == NULL)
		return;

	/* Recherche du joueur en gardant le précédent */
	curr = *head;
	while (curr != NULL && curr->num != num)
	{
		prev = curr;
		curr = curr->next;
	}
	if (curr == NULL)
		return;

	/* Débranchement du maillon */
	if (prev == NULL)
		*head = curr->next; /* c'était la tête */
	else
		prev->next = curr->next;

	printf("Expulsion de #%d %s !\n", curr->num, curr->name);

	/* Libération : nom d'abord, maillon ensuite */
	free(curr->name);
	free(curr);
}

/*
 * free_team - libère toute la liste en fin de match
 * Piège : sauvegarder le suivant AVANT free, car après free
 * head->next n'est plus lisible.
 */
void free_team(player_t *head)
{
	player_t *next_p;

	while (head != NULL)
	{
		next_p = head->next; /* 1. on mémorise le suivant */
		free(head->name);    /* 2. on libère le nom */
		free(head);          /* 3. on libère le maillon */
		head = next_p;       /* 4. on avance */
	}
}

int main(void)
{
	player_t *team = NULL; /* liste vide au départ */

	/* Coup d'envoi : &team donne l'adresse de la tête à modifier
	 * Liste : 9 -> 10 -> 11 -> 14 -> 15 -> NULL */
	add_player_end(&team, 9, "Lucu");
	add_player_end(&team, 10, "Jalibert");
	add_player_end(&team, 11, "Bielle-Biarrey");
	add_player_end(&team, 14, "Penaud");
	add_player_end(&team, 15, "Ramos");
	print_team(team); /* score : 0 */

	/* Essai de #11 (+5) et transformation de #15 (+2) */
	add_points(team, 11, 5);
	add_points(team, 15, 2);

	/* #10 sort, #22 entre : 9 -> 22 -> 11 -> 14 -> 15 */
	sub_player(&team, 10, 22, "NNtamack");

	/* Pénalité du remplaçant (+3) */
	add_points(team, 22, 3);

	/* #9 expulsé : c'était la tête, elle change
	 * Liste : 22 -> 11 -> 14 -> 15 */
	red_card(&team, 9);

	print_team(team); /* 4 joueurs, 10 points */

	/* Fin de match : on libère tout, puis tête à NULL */
	free_team(team);
	team = NULL;
	return (0);
}
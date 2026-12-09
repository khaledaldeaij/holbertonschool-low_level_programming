#include "lists.h"

/**
 * insert_dnodeint_at_index - inserts a node at a given index
 * @h: address of the head pointer
 * @idx: zero-based insertion index
 * @n: integer to store
 *
 * Return: new node, or NULL on failure
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *node, *current;
	unsigned int i;

	if (h == NULL)
		return (NULL);
	if (idx == 0)
		return (add_dnodeint(h, n));

	current = *h;
	for (i = 0; current != NULL && i < idx - 1; i++)
		current = current->next;
	if (current == NULL)
		return (NULL);
	if (current->next == NULL)
		return (add_dnodeint_end(h, n));

	node = malloc(sizeof(dlistint_t));
	if (node == NULL)
		return (NULL);
	node->n = n;
	node->prev = current;
	node->next = current->next;
	current->next->prev = node;
	current->next = node;
	return (node);
}

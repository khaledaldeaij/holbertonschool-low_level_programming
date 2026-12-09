#include "lists.h"

/**
 * add_dnodeint_end - adds a node at the end of a list
 * @head: address of the head pointer
 * @n: integer to store
 *
 * Return: new node, or NULL on failure
 */
dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *node, *tail;

	if (head == NULL)
		return (NULL);
	node = malloc(sizeof(dlistint_t));
	if (node == NULL)
		return (NULL);

	node->n = n;
	node->next = NULL;
	node->prev = NULL;
	if (*head == NULL)
	{
		*head = node;
		return (node);
	}
	tail = *head;
	while (tail->next != NULL)
		tail = tail->next;
	tail->next = node;
	node->prev = tail;
	return (node);
}

#include "lists.h"

/**
 * get_dnodeint_at_index - finds a node by its index
 * @head: pointer to the head of the list
 * @index: zero-based index of the node
 *
 * Return: node at index, or NULL if not found
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	while (head != NULL && index > 0)
	{
		head = head->next;
		index--;
	}
	return (head);
}

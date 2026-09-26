#include "codexion.h"

t_list	*ft_listnew(void *content)
{
	t_list	*node;

	node = malloc(sizeof(t_list));
	if (!node)
		return (NULL);
	node->content = content;
	node->next = NULL;
	return (node);
}

void	ft_listaddfront(t_list **head, t_list *new_node)
{
		new_node->next = *head;
		*head = new_node;
}

void	*ft_malloc(size_t elsize, t_list **head)
{
	void	*content;
	t_list	*target_node;

	content = malloc(elsize);
	if (!content)
		return (NULL);
	target_node = ft_listnew(content);
	ft_listaddfront(head, target_node);
	return (content);
}

void	free_all(t_list **head)
{
	t_list	*first;
	t_list	*next;

	if (!head)
		return ;
	first = *head;
	if (!first)
		return ;
	next = (*head)->next;
	while (first)
	{
		free(first->content);
		free(first);
		first = next;
		if (first)
			next = next->next;
		if (next == NULL && first)
		{
			free(first->content);
			free(first);
			break ;
		}
	}
	*head = NULL;
}

void	ft_error(t_list **collector, char *message)
{
	printf("Error: %s\n", message);
	free_all(collector);
	exit(-1);
}
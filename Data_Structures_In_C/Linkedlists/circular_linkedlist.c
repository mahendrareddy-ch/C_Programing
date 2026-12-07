/*This program is to create a circular linked list */

#include <stdio.h>
#include <stdlib.h>

struct circularlist{
	int data;
	struct circularlist *next;
};

struct circularlist *createlist(struct circularlist *head,int num_nodes){
	
	struct circularlist *temp = NULL,*newnode;
	int i=1;
	if(num_nodes==0)
		return temp;
	
	while(i<=num_nodes)
	{
		newnode = (struct circularlist *)malloc(sizeof(struct circularlist));
		newnode->next = NULL;
		printf("Enter the value for %dth node:\n",i);
		scanf("%d",&newnode->data);
		if(head==NULL)
		{
			head = newnode;
			temp = newnode;
		}
		else{
			temp->next = newnode;
			temp = newnode;
			newnode->next = head;
		}
		i++;
	}
	
	return head;
}

void main(void)
{
	struct circularlist *head = NULL,*temp=NULL; 
	int n=0;
	printf("Enter the number of nodes to create in the circularlinked list\n");
	scanf("%d",&n);
	head = createlist(head,n);
	if(head == NULL || n==0){
		printf("No circular linkedlist is created!\n");
	}
	else{
		printf("The circular linked list is:\n");
		printf("HEAD@%xP->",head);
		temp = head;
		while(temp->next!=head)
		{
			printf("%d -> ",temp->data);
			temp = temp->next;
		}
		printf("%d ->",temp->data);
		printf("TAIL@%xP",temp->next);
	}
	free(head);
}
	
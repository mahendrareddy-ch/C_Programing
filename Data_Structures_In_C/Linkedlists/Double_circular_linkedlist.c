/*This program is to create a circular linked list */

#include <stdio.h>
#include <stdlib.h>

struct circularlist{
	int data;
	struct circularlist *next;
	struct circularlist *prev;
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
		//printf("Enter the value for %dth node:\n",i);
		//scanf("%d",&newnode->data);
		newnode->data = i;
		if(head==NULL)
		{
			head = newnode;
			temp = newnode;
			temp->next = head;
			temp->prev = NULL;
		}
		else{
			newnode->prev=temp;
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
	//printf("Enter the number of nodes to create in the circularlinked list\n");
	//scanf("%d",&n);
	n = 9999999;
	head = createlist(head,n);
	if(head == NULL || n==0){
		printf("No circular linkedlist is created!\n");
	}
	else{
		printf("The circular linked list is:\n");
		printf("HEAD@%xd->",head);
		temp = head;
		while(temp->next!=head)
		{
			printf("<-%xd[",temp->prev);
			printf("%d",temp->data);
			printf("]%xd->",temp->next);
			temp = temp->next;
		}
		printf("<-%xd[",temp->prev);
		printf("%d",temp->data);
		printf("]%xd->",temp->next);
		printf("TAIL@%xd",temp->next);
	}
	free(head);
}
	
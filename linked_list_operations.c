#include "minishell.h"

extern int pid;

void print_list(struct list *head){
    if(head==NULL)
        return;
    int i=0;
    while(head!=NULL){
        printf("%d     ",i++);
        printf("%s\n",head->cmd);
        head=head->link;
    }
}

void insert_last(struct list **head,char *input_str){
    struct list *new=malloc(sizeof(struct list));
    if(new==NULL){
        perror("");
        exit(-1);
    }
    new->pid=pid;
    strcpy(new->cmd,input_str);
    new->link=NULL;
    if(*head==NULL){
        *head=new;
        return;
    }
    struct list *temp=(*head);
    while(temp->link!=NULL){
        temp=temp->link;
    }
    temp->link=new;
}

void delete_last(struct list **head){
    if(*head==NULL)
        return;
    if((*head)->link==NULL){
        free(*head);
        (*head)=NULL;
        return;
    }
    struct list *temp=(*head);
    struct list *backup;
    while(temp->link!=NULL){
        backup=temp;
        temp=temp->link;
    }
    backup->link=NULL;
    free(temp);
}

struct list *get_last(struct list *head){
    if(head==NULL){
        return NULL;
    }
    struct list *temp=head;
    while(temp->link!=NULL){
        temp=temp->link;
    }
    return temp;
}

void delete_bg_process(struct list **head, int bg_pid){
    if(*head==NULL){
        return;
    }
    if((*head)->pid==bg_pid){
        struct list *temp=*head;
        *head=(*head)->link;
        free(temp);
        return;
    }
    struct list *temp=(*head);
    struct list *backup;
    while(temp->link!=NULL){
        if(temp->pid==bg_pid)
            break;
        backup=temp;
        temp=temp->link;
    }
    if(temp->pid==bg_pid){
        backup->link=temp->link;
        free(temp);
    }
}
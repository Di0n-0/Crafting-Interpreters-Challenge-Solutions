 #include <stdlib.h>
 #include <stdio.h>
 #include <string.h>

typedef struct Node_type{
    char* content;
    struct Node_type *prev;
    struct Node_type *next;
}Node;

typedef struct DoubleLinkedList_type DoubleLinkedList;

typedef struct DoubleLinkedList_type{
    int length;
    Node *head;
    void (*insert)(char *contet_to_insert, int index_to_insert, struct DoubleLinkedList_type *double_linked_list);
    void (*remove)(int index_to_remove, struct DoubleLinkedList_type *double_linked_list);
    char* (*get)(int index_to_find, struct DoubleLinkedList_type *double_linked_list);
}DoubleLinkedList;

Node *create_node(char *content){
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->content = (char*)malloc(strlen(content)+1);
    strcpy(new_node->content, content);
    new_node->next = NULL;
    new_node->prev = NULL;
    return new_node;
}

void insert(char *content, int index, DoubleLinkedList *double_linked_list){
    Node **head = &(double_linked_list->head);
    Node *new_node = create_node(content);
    if(*head == NULL && index == 0){
        *head = new_node;
        return;
    }
    else if (*head != NULL){
        if(index == 0){
            new_node->next = *head;
            (*head)->prev = new_node;
            *head = new_node;
        }
        else{
            Node *iter = *head;
            for(int i = 0; iter != NULL && i < index - 1; i++){
                iter = iter->next;
            }
            if(iter == NULL) return;
            new_node->next = iter->next;
            new_node->prev = iter;
            if(iter->next != NULL){
                iter->next->prev = new_node;
            }
            iter->next = new_node;
        }
    }
    double_linked_list->length++;
}

void remove_node(int index, DoubleLinkedList *double_linked_list){
    Node **head = &(double_linked_list->head);
    if(*head == NULL) return;
    if(index == 0){
        Node *new_head = (*head)->next;
        if(new_head != NULL) new_head->prev = NULL;               
        free((*head)->content);
        free(*head);
        *head = new_head;
        double_linked_list->length--;
        return;
    }
    else{
        Node *iter = *head;
        for(int i = 0; iter != NULL && i < index; i++){
            iter = iter->next;
        }
        if(iter == NULL) return;
        iter->prev->next = iter->next;
        if(iter->next != NULL) iter->next->prev = iter->prev;
        free(iter->content);
        free(iter);
        double_linked_list->length--;
        return;
    }
}

char* get(int index, DoubleLinkedList *double_linked_list){
    Node **head = &(double_linked_list->head);
    Node *iter = *head;
    for(int i = 0; iter != NULL && i < index; i++){
        iter = iter->next;
    }
    if(iter == NULL) return NULL;
    return iter->content;
}

DoubleLinkedList *double_linked_list_construct(){
    DoubleLinkedList *double_linked_list = (DoubleLinkedList*)malloc(sizeof(DoubleLinkedList));
    Node *head = create_node("node_0");
    double_linked_list->length = 1;
    double_linked_list->head = head;
    double_linked_list->insert = insert;
    double_linked_list->remove = remove_node;
    double_linked_list->get = get;
    return double_linked_list;
}

int main(){
    DoubleLinkedList *double_linked_list = double_linked_list_construct();
    double_linked_list->insert("node_1", 1, double_linked_list);
    double_linked_list->insert("node_2", 2, double_linked_list);

    for(int i = 0; i < double_linked_list->length; i++){
        printf("[%d]: %s\n", i, double_linked_list->get(i, double_linked_list));
    }
    printf("----------------------------------------------------------------\n");

    double_linked_list->remove(1, double_linked_list);

    for(int i = 0; i < double_linked_list->length; i++){
        printf("[%d]: %s\n", i, double_linked_list->get(i, double_linked_list));
    }

    printf("----------------------------------------------------------------\n");

    int len = double_linked_list->length;
    for(int i = 0; i < len; i++){
        double_linked_list->remove(0, double_linked_list);
    }
    free(double_linked_list);
    return 0;
}
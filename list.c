#include <stdlib.h>
#include <stdio.h>
//I could have made the emelent a union of void pointer and cahr and other datatypes. That would have been better...
int errno = 0;//don't need this?
typedef struct listElement{
	void* element;
	struct listElement *next;
} listElement;
typedef struct list{
	struct listElement *firPtr;
	int len;
} list;


struct listElement* listIndex(struct listElement* l, int i) {
	if (l->next == 0) {return l;}//if you try to access too high it returns the last element

	if (i == 0) {return l;}

	return listIndex(l->next, i-1);
}
void listAppend(struct list* l, void* el) {
	struct listElement* prev = listIndex(l->firPtr, l->len - 1);
	prev-> next = (struct listElement*) malloc(sizeof(listElement));
	(prev->next)->next = 0;
	(prev->next)->element = el;
	l->len++;
}
void listInsert(struct list* l, void* el, int i) {
	struct listElement* prev = listIndex(l->firPtr, i);
	struct listElement* after = prev->next; //after is next ptr for added element
	prev-> next = (struct listElement*) malloc(sizeof(listElement)); //make prev point to new element
	(prev->next)->element = el;
	(prev->next)->next = after;
	l->len++;
}
void listRemove(struct list* l, int i) {
	struct listElement* prev = listIndex(l->firPtr, i-1);//prev thing
	struct listElement* del = prev->next; //after is next ptr for added element
	prev->next = (prev->next)->next; //after is next ptr for added element
	free(del);
	l->len--;
}
void listDelete(struct list* l) {
	struct listElement* el = l->firPtr;	//index element
	struct listElement* temp;		//temporary
	while (el->next != 0) {		//while next isn't last element
		temp = el;		//
		el = el->next;		//increment el
		free(temp);		//free old el
	}
	free(el->next); 		//get rid of last one
}
void listPrint(struct list* l, int type) {
	struct listElement* el = l->firPtr;	//index element
	printf("[");
	switch (type) {
		case 0://int
			printf("%i", (int) *((int *) (el->element)));
			break;
		case 1://str
			printf("%s", (char*) *((char * *) (el->element)));
			break;
		case 2://char
			printf("%c", (char) *((char *) (el->element)));
			break;
		case 3://flt
			printf("%f", (double) *((double *) (el->element)));
		default:
			printf("No valid type provided for list print\n");
	}
	while (el->next != 0) {		//while next isn't last element
		//switch
		el = el->next;
		switch (type) {
			case 0://int
				printf(", %i", (int) *((int *) (el->element)));
				break;
			case 1://str
				printf(", %s", (char*) *((char * *) (el->element)));
				break;
			case 2://char
				printf(", %c", (char) *((char *) (el->element)));
				break;
			case 3://flt
				printf(", %f", (double) *((double *) (el->element)));
			default:
				printf("No valid type provided for list print\n");
		}
	}
	printf("]\n");
}
struct list* listNew(void* firEl) {
	struct list* out = malloc(sizeof(list)); 
	out->len = 1; 
	struct listElement* first = malloc(sizeof(list));
	out->firPtr = first;
	first->next = 0;
	first->element = firEl;
	return out;
}

int main() {
	int firstElement = 1;
	struct list* myList = listNew(&firstElement);
	int second = 2;
	listAppend(myList, &second);
	listPrint(myList, 0);
	return 0;
}

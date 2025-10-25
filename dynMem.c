#include <stdio.h>
typedef struct memDataCell {
	void* ptr;
	int len;
	int state;//0:free 1:used
}memDataCell;
struct memDataCell mem[256]; //how much mem
void* malloc(int len) {
	
	
	
	
	
}

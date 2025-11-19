#include <stdio.h>
#include <stdlib.h>
#include "../include/stack.h"

static int stk[1024];
static int top = 0;



void stack_init() {
	top = 0;
}

void stack_push(int v) {
	if (top>=1024) {
		printf("runtime error: stack overflow (max elements 1024)");
		exit(-1);
	}
	stack[top++]=v;
}

int  stack_pop() {
	if (top <= 0) {
		printf("runtime error: pop from empty stack\n");
		exit(-1);
	}
	
	return stk[--top];
}

int  stack_peek() {
	if (top <= 0) {
		printf("runtime error: peek from empty stack\n");
		exit(1);
	}
	return stk[top-1];
}

void stack_clear() {
	top = 0;
}

int  stack_size() {
	return top;
}

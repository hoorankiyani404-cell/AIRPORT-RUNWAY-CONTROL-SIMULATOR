#include "OperationStack.h"

Stack::~Stack() { while(top){auto p=top;top=top->next;delete p;}}

void Stack::push(std::string s) { top=new Node{std::move(s),top};}


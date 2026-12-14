#include "OperationStack.h"

std::vector<std::string> Stack::all() const { std::vector<std::string> v;for(auto p=top;p;p=p->next)v.push_back(p->value);return v;}

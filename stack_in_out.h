#ifndef STACK_IN_OUT_H
#define STACK_IN_OUT_H

#include <stdio.h>
#include "stack.h"

OBJ *stack_from_stream(FILE *stream);
void stack_to_show(OBJ **top);
void write_stack_to_file(FILE *file, OBJ **top);

#endif
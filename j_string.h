#ifndef J_STRING_H
#define J_STRING_H

#include <stddef.h>

//opaque; defined fully within j_string.c
typedef struct String String; 

static String* str_init(size_t cap); // meant for creating a new string object of a specified length
String* str_from(size_t cap, char *str); // this is meant to create a string object from an already existing C string 
int str_destroy(String **str_obj); // to release heap memory and also re-initialize the len and cap variables
int str_len(String *str_obj); // query string lenght
int str_cap(String *str_obj); // query string capacity
int  str_is_empty(String *str_obj); // 
char* str_cstr(String *str_obj);
int get_char(String *str_obj, int index, char *output_slot);
int str_clear(String *str_obj);
int str_append_cstr(String *str_obj, char *cstr);
#endif

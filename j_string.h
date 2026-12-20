#ifndef J_STRING_H
#define J_STRING_H

#include <stddef.h>

//opaque; defined fully within j_string.c
typedef struct String String; 

static String* str_init(size_t cap); // meant for creating a new string object of a specified length
                          
static int cstr_len(char *src); // get length of null terminated c-string.

String* str_from(size_t cap, char *str); // this is meant to create a string object from an already existing C string 
                                         
int str_destroy(String **str_obj); // to release heap memory and also re-initialize the len and cap variables
                                   
int str_len(String *str_obj); // query string lenght
                              
int str_cap(String *str_obj); // query string capacity
                              
int  str_is_empty(String *str_obj); // is string empty?

char* str_cstr(String *str_obj); // returns a str pointer to enable str_obj->str print out.

int get_char(String *str_obj, int index, char *output_slot); // returns specific character to output slot.

int str_reserve(String *str_obj, size_t min_cap); // ensures capacity and grows it as need. 

int str_clear(String *str_obj);// tuncates the string

int str_append(String *str_obj, char *cstr); // appending c-string('\0' terminated) to String object

int str_append_n(size_t n, String *str_obj, char *cstr); // appending specifies byte of c-string to String object


#endif

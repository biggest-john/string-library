#ifndef J_STRING_H
#define J_STRING_H

#include <stddef.h>

// cap includes the c-string sentinal character.
typedef struct String{
    char *str;
    size_t len;
    size_t cap;
}String;

String str_init(size_t cap); // meant for creating a new string object of a specified length
String str_from(size_t cap, char *str); // this is meant to create a string object from an already existing C string 
void str_destroy(String *str_obj); // to release heap memory and also re-initialize the len and cap variables
size_t str_len(String str_obj); // to query the lenght of a string object

#endif

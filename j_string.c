#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "./j_string.h"


// cap includes the c-string sentinal character.
typedef struct String{
    char *str;
    size_t len;
    size_t cap;
}String;

static String* str_init(size_t cap){
    String *j_str = malloc(sizeof(String));
    if (cap == 0){
        j_str->str = NULL;
        j_str->len = 0;
        j_str->cap = 0;
    }else{     
        j_str->str = malloc(cap);
        if(j_str->str != NULL){
            j_str->len = 0; 
            j_str->cap = cap;
        }else{
            j_str->len = 0;
            j_str->cap = 0;
        }
    }
    return j_str;
}

String* str_from(size_t cap, char *src){
    if (src == NULL || cap == 0){
        return NULL;
    }

    String *local_str = str_init(cap);
    if (local_str->str != NULL && local_str->cap > 0){
        size_t i = 0;
        while(src[i] != '\0' && i < cap-1){
            local_str->str[i] = src[i];
            i++;
        }  
        local_str->str[i] = '\0';
        local_str->len = i;
        return local_str;
    }
    return NULL;
}

int str_destroy(String **str_obj){
    // takes a pointer to the pointer that points to the struct so as to set the pointer to the struct to NULL
    if (str_obj == NULL){
        return 0;
    }
    if (*str_obj == NULL){
        return 0;
    }
    if ((*str_obj)->str != NULL){
        free((*str_obj)->str);
        (*str_obj)->str = NULL;
    }
    (*str_obj)->len = 0;
    (*str_obj)->cap = 0;
    free(*str_obj);
    *str_obj = NULL;
    
    return 1;
}

int str_len(String *str_obj){
    if (str_obj != NULL){
        if(str_obj->str != NULL){
            return str_obj->len;
        }
    }
    return -1;
}


int str_cap(String *str_obj){
    if (str_obj != NULL){
        if(str_obj->str != NULL){
            return str_obj->len;
        }
    }
    return -1;
}

int str_is_empty(String *str_obj){
    if(!str_obj){
        return -1;
    }

    return (str_obj->len == 0) ? 1 : 0;
}

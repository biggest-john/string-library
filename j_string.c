#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "./j_string.h"

String str_init(size_t cap){
    String j_str;
    if (cap == 0){
        j_str.str = NULL;
        j_str.len = 0;
        j_str.cap = 0;
    }else{     
        j_str.str = malloc(cap);
        if(j_str.str != NULL){
            j_str.len = 0; 
            j_str.cap = cap;
        }else{
            j_str.len = 0;
            j_str.cap = 0;
        }
    }
    return j_str;
}

String str_from(size_t cap, char *src){
    if (src == NULL || cap == 0){
        return (String) {NULL, 0,0};
    }

    String local_str = str_init(cap);
    if (local_str.str != NULL && local_str.cap > 0){
        size_t i = 0;
        while(src[i] != '\0' && i < cap-1){
            local_str.str[i] = src[i];
            i++;
        }  
        local_str.str[i] = '\0';
        local_str.len = i;
        return local_str;
    }
    return (String) {NULL, 0, 0};
}

void str_destroy(String *str_obj){
    if(str_obj->str != NULL){
        free(str_obj->str);
        str_obj->str = NULL;
    }
    str_obj->len = 0;
    str_obj->cap = 0;
}

size_t str_len(String str_obj){
    if(str_obj.str != NULL){
        return str_obj.len;
    }
    return 0;
}

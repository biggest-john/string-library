#include <stddef.h>
#include <stdint.h>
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

static int cstr_len(char *src){
    if(!src) return -1;
    size_t len = 0;
    while (src[len] != '\0') len++;
    return len;
}

String* str_from(size_t cap, char *src){
    if (src == NULL || cap == 0){
        return NULL;
    }

    String *local_str = str_init(cap);
    if (local_str->str != NULL && local_str->cap > 0){
        size_t i = 0;
        while(src[i] != '\0' && cap > i+1){
            local_str->str[i] = src[i];
            i++;
        }  
        local_str->str[i] = '\0';
        local_str->len = i;
        return local_str;
    }
    free(local_str);
    local_str = NULL;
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
            return str_obj->cap;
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

char* str_cstr(String *str_obj){
    // return single pointer to null terminated string for printing
    return str_obj->str;
}

int get_char(String *str_obj, size_t index, char *output_slot){
    // places the value at index in the pointer passed in. 
    if(!output_slot || !str_obj){
        return -1; 
    }
    if(index < str_obj->len){
        *output_slot = (str_obj->str)[index];
        return 0;
    }
}

int str_reserve(String *str_obj, size_t min_cap){
    //min_cap = len + new_needed_size + 1
    if (!str_obj) return -1;
    if(min_cap > str_obj->cap){
        // ensure realloc success and ensure graceful failure
        char *new_str = realloc(str_obj->str, min_cap);
        if (!new_str) return -2;
        str_obj->str = new_str;
        new_str = NULL; // avoid mistakes later on. 
        str_obj->cap = min_cap;
    }
    return 0;
}

int str_clear(String *str_obj){
    if(!str_obj) return -1;
    // just set the start value to be '\0'
    (str_obj->str)[0] = '\0';
    str_obj->len = 0;
    return 0;
}

int str_append(String *str_obj, char *cstr){
    // based extensively on null terminated c-string as source string
    if(!str_obj || !cstr) return -1;
    int len_rval = cstr_len(cstr);
    if (len_rval == -1) return -2;  
    // size_t wrap-around avoidance test
    if (str_obj->len >= SIZE_MAX - 1 || len_rval >SIZE_MAX - 1 - str_obj->len){
        return -1; /*overflow: no room for len + len_rval + '\0'*/
    }
    size_t min_cap = str_obj->len + len_rval + 1; // 1 for '\0'
    int res_rval = str_reserve(str_obj, min_cap);
    if (res_rval < 0) return -2;

    while((str_obj->len+1) < str_obj->cap){
        if(*cstr != '\0')   (str_obj->str)[str_obj->len++] = *(cstr++);
        else break;
    }
    str_obj->str[str_obj->len] = '\0';
    return 0;
}

int str_append_n(size_t n, String *str_obj, char *cstr){
    if(!str_obj || !cstr) return -1;
    // size_t wrap-around avoidance test
    if (str_obj->len >= SIZE_MAX - 1 || n >SIZE_MAX - 1 - str_obj->len){
        return -1; /*overflow: no room for len + n + '\0'*/
    }
    size_t min_cap = str_obj->len + n + 1;
    if (min_cap > str_obj->cap) {
        int res_rval = str_reserve(str_obj, min_cap);
        if(res_rval < 0) return -2;
    }
    for (size_t i=0; i<n;i++){
        str_obj->str[str_obj->len+i] = cstr[i];
    }
    str_obj->len += n;
    if (!str_obj->str) return -1;
    str_obj->str[str_obj->len] = '\0';
    return 0;
}

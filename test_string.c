#include <stdio.h>
#include <stdlib.h>
#include "./j_string.h"

int main(){
    char str[20] = "My name is John";
    String my_str = str_from(20, str);

    printf("%s{this is my custom string}\n", my_str.str);
    printf("length: %zu\ncapacity: %zu\n", my_str.len, my_str.cap);
    str_destroy(&my_str);

    return 0;
}

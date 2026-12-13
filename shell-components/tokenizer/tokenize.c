#include <stdbool.h>
#include <stdio.h>

bool is_seperator(char str){
    return((str == ' ') || (str == '\t'));
}

int tokenize(char* str, char* array[]){
    bool in_space = true;
    int left = 0;
    int right = 0;
    int arg_count = 0;
    while(str[right] != '\0'){
        if(!in_space && is_seperator(str[right])){
            in_space = true;
            str[right] = '\0';
            if(arg_count >= 5)
                return -1;

            array[arg_count] = &str[left];
            left = right;
            arg_count++;
        }

        else if(in_space && !is_seperator(str[right])){
            left = right;
            in_space = false;
        }
        
        right++;
    }

    if(!in_space){
        if(arg_count >= 5)
            return -1;
        array[arg_count] = &str[left];
        arg_count++;
    }

    array[arg_count] = NULL;

    return arg_count;
}

int main(){
}

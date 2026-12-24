#include "../include/shell.h"

#include <string.h>
#include <unistd.h>
#include <stdlib.h>

char argsError[] = "Bad Arguments!\n";
char cdError[] = "Usage: cd <directory>\n\n";

int builtin_cd (int argc, char* argv[]){
    if(argc != 2){
        write(2, argsError, sizeof(argsError)-1);
        return 1;
    }

    int error_code = chdir(argv[1]);

    if(error_code == -1)
        write(2, cdError, sizeof(cdError)-1);

    return error_code == 0 ? 0 : 1;
}


int builtin_exit (int argc, char* argv[]){
    (void) argv;
     if(argc != 1){
        write(2, argsError, sizeof(argsError)-1);
        return 1;
    }

     exit(0);
}


static const Builtin builtins[] = {
    {"cd" , builtin_cd},
    {"exit", builtin_exit}
};

int get_Builtin_size(){
    return sizeof(builtins) / sizeof(builtins[0]);
}

void find_builtin(const char* name, CommandFn* handler_ptr){
    for(int i =  0;  i < get_Builtin_size() ; i++){

        if(strcmp(name , builtins[i].command_name) == 0){
            *handler_ptr = builtins[i].function_ptr;
            return;
        }

    }
}



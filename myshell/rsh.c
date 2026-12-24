#include "../shell-components/include/shell.h"

#include<unistd.h>
#include<stdio.h>



char readError[] = "Error reading commands!\n";
char LongCommandError[] = "Command is too long!\n";
char manyArgsError[] = "Too many arguments!\n";
char returnStatus[] = "Command returned status: ";



int main(){
    LineReader reader = { .fd = 0};
    char* args[6];
    char out[1024];


    while(1){
        write(1, "rsh> ", 5);
        int RL_exit_code = read_line(&reader , out , sizeof(out));

        if(RL_exit_code == -1){
            write(2, readError , sizeof(readError)-1);
            return 1;
        }

        else if(RL_exit_code == 0)
            return 0;

        else if(RL_exit_code == -2){
            write(2, LongCommandError, sizeof(LongCommandError)-1);
            continue;
        }
        

        int tokens = tokenize(out, args);

        if(tokens == 0)
            continue;

        else if(tokens < 0){
            write(2, manyArgsError, sizeof(manyArgsError)-1);
            continue;
        }

        CommandFn handler = run_command;
        find_builtin(args[0], &handler);
        int return_code = handler(tokens, args);

        if(return_code != 0){
            write(2, returnStatus , sizeof(returnStatus)-1);

            char buf[12];
            int len = snprintf(buf, sizeof(buf), "%d\n", return_code);
            write(2, buf , len);
        }
    }
}

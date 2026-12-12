#include<unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

void throwArgError(){
    char argErr[] = "Bad argument!";
    write(2, argErr , sizeof(argErr)-1);
}

void throwOpenError(){
    char openErr[] = "Error opening the file!";
    write(2, openErr , sizeof(openErr)-1);
}

void throwReadError(){
    char readErr[] = "Error reading the file";
    write(2, readErr, sizeof(readErr)-1);
}
void throwWriteError(){
    char writeErr[] = "Error writing the file";
    write(2, writeErr, sizeof(writeErr)-1);
}

void throwCloseError(){
    char closeErr[] = "Error closing the file!";
    write(2, closeErr , sizeof(closeErr)-1);
}

int parseNumber(char str[]){
    if(str[0] == '\0')
        return -1;

    size_t i = 0;
    bool isValid = true;
    int num = 0;
    while(str[i] != '\0'){
        if(!isdigit((unsigned char) str[i]))
            isValid = false;
        else{
            num = num * 10 + (str[i] - '0');
            if(num > 1000000)
                return -1;
            
        }

        i++;
    }

    return isValid ? num : -1;
}


int main(int argc, char* argv[]){
    bool owns_fd = false;

    if(argc > 4){
        throwArgError();
        return 1;
    }

    int target_lines = 10;
    int fd = -1;

    switch(argc){
        case 1:
            fd = 0;
            break;


        case 2:
            if(argv[1][0] == '-'){
                throwArgError();
                return 1;
            }

            fd = open(argv[1] , O_RDONLY);

            if(fd == -1){
                throwOpenError();
                return 1;
            }

            owns_fd = true;
            break;
        

        case 3:
        case 4:
            if(strcmp(argv[1] , "-n") == 0){
                int num = parseNumber(argv[2]);
                if(num == -1){
                    throwArgError();
                    return 1;
                }

                target_lines = num;

                if(argc == 3){
                    fd = 0;
                    break;
                }

                if(argv[3][0] == '-'){
                    throwArgError();
                    return 1;
                }

                fd = open(argv[3] , O_RDONLY);
                if(fd == -1){
                    throwOpenError();
                    return 1;
                }

                owns_fd = true;
                break;
            }
            throwArgError();
            return 1;
    }

    char buffer[100];
    ssize_t bytes_read = 0;
    int newlines = 0;
    bool target_matched = (target_lines == 0);

    while(!target_matched && ((bytes_read = read(fd, buffer , sizeof(buffer))) > 0)){
        ssize_t breaker = bytes_read;
        
        for(int i = 0 ; i < bytes_read ; i++){
            if(buffer[i] == '\n')
                newlines++;

            if(newlines == target_lines){
                breaker = i+1;
                target_matched = true;
                break;
            }
        }

        ssize_t total_written = 0;
        int zero_written = 0;

        while(total_written < breaker){
            ssize_t bytes_written = write(1, &buffer[total_written], breaker - total_written);

            if(bytes_written == 0)
                zero_written++;
            else
                zero_written = 0;

            if(bytes_written == -1 || zero_written == 3){
                throwWriteError();

                if(owns_fd && close(fd) == -1){
                    throwCloseError();
                }
                
                return 1;
            }
            total_written += bytes_written; 
        }
            
        
    }

    if(bytes_read == -1){
        throwReadError();
        if(owns_fd && close(fd) == -1)
            throwCloseError();
        return 1;
    }

    if(owns_fd && close(fd) == -1){
        throwCloseError();
        return 1;
    }
    owns_fd = false;
}

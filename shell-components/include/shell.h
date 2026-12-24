#pragma once

#include <stddef.h>    // size_t
#include <sys/types.h> // ssize_t

/*
        LINE READER
 */
typedef struct{
    char buffer[16];
    int fd;
    size_t cursor;
    ssize_t bytes_read;

} LineReader;

int read_line(LineReader* reader, char* out, size_t capacity);


/*
       BUILTINS
 */

typedef int (*CommandFn)(int argc, char* argv[]);

typedef struct{
    const char* command_name;
    CommandFn function_ptr;
} Builtin;


void find_builtin(const char* name, CommandFn* handler_ptr);


/*
      RUNNER
 */

int run_command(int argc, char* argv[]);





/*
     TOKENIZER
 */ 

int tokenize(char* str, char* array[]);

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
      RUNNER
 */

int run_command(int argc, char* argv[]);





/*
     TOKENIZER
 */ 

int tokenize(char* str, char* array[]);

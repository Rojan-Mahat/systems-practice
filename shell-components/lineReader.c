#include <unistd.h>
#include <stdbool.h>

typedef struct{
    char buffer[16];
    int fd;
    size_t cursor;
    ssize_t bytes_read;

} LineReader;


void readFromFD(LineReader* reader){
    reader->bytes_read = read(reader->fd, reader->buffer, sizeof(reader->buffer));
    reader->cursor = 0;
}

int read_line(LineReader* reader, char* out, size_t capacity){
    size_t index = 0;  
    bool is_Full = false;

    while(1){
        if(reader->bytes_read >= 0 && reader->cursor >= (size_t)reader->bytes_read)
            readFromFD(reader);

        if(reader->bytes_read == -1)
            return -1;

        else if(reader->bytes_read == 0){
            if(is_Full)
                return -2;

            if(index!=0)
                out[index] = '\0';

            return index!=0;
        }


        if(reader->buffer[reader->cursor] == '\n'){
            (reader->cursor)++;
            out[index] = '\0';
            return is_Full ? -2 : 1;
        }

        if(index < capacity-1){
            out[index] = reader->buffer[reader->cursor];
            index++;
            (reader->cursor)++;
        }
        else{
            is_Full = true;
            (reader->cursor)++;
        }
    }
}


#include <unistd.h>
#include <fcntl.h>

int main(int argc , char *argv[]){
  int m = (argc <= 2) ? 1 : (argc - 1);
  int iter = 0;

  int fd[m];
  ssize_t ERROR = 0;

  char openError[] = "Error Opening File\n";
  char closeError[] = "Error Closing File\n";

  char readError[] = "Error Reading Bytes\n";
  char displayError[] = "Error Displaying Bytes\n";

  if(argc == 1){
    fd[0] = 0;
    iter = 1;
  }

  else{
      for(int i = 0; i < m ; i++){
      int FD = open(argv[i+1],  O_RDONLY);

      if(FD == -1){
        write(2, openError , sizeof(openError)-1);
        ERROR = 1;
      }

      else{
        fd[iter] = FD;
        iter++;
      }
    }
  }

  ssize_t bytes_read;
  char buffer[100];
  for(int i = 0 ; i < iter ; i++){
    while((bytes_read = read(fd[i], buffer, sizeof(buffer))) > 0){

      ssize_t total_written  = 0;
      int zero_writes = 0;

      while(total_written < bytes_read){
        ssize_t bytes_written = write(1 , &buffer[total_written] , bytes_read - total_written);

        if(bytes_written == 0)
          zero_writes++;
        else
          zero_writes = 0;

        if(bytes_written == -1 || zero_writes == 3){
          write(2, displayError , sizeof(displayError)-1);

          for(int j = iter - 1; j >= i ; j--){
            if(close(fd[j]) == -1)
              write(2, closeError , sizeof(closeError)-1);
            
          }

          return 1;
        }
        total_written += bytes_written;
      }
    }

    if(bytes_read == -1){
      write(2, readError , sizeof(readError)-1);

      for(int j = iter - 1 ; j >= i ; j--){
        if(close(fd[j]) == -1)
          write(2, closeError , sizeof(closeError)-1);
      }

      return 1 ;
    }


    if(close(fd[i]) == -1){
      write(2, closeError , sizeof(closeError)-1);

      for(int j = iter - 1 ; j > i ; j--){
        if(close(fd[j]) == -1)
          write(2, closeError , sizeof(closeError)-1);
      }

      return 1;
    }
  }


 return ERROR; 
}

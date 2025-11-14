#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>



int main(int argc, char* argv[]){


    //verification des args
    if(argc != 3){
        fprintf(stderr, "usage: %s nb_fils nb_message\n", argv[0]);
        exit(1);
    }

    int NF = atoi(argv[1]);
    int NM = atoi(argv[2]);
    pid_t pid_fork = 1;
    int id;


    for(int i =0; i<NF; i++){
        
        if(pid_fork >0){//contexte pere
            id = i;
            pid_fork = fork();
            if(pid_fork == -1){
                perror("erreur fork");
                exit(2);
            }
        }
    }

    switch (pid_fork)
    {
        
    case 0://fils
        for(int i = 0; i<NM; i++){
            printf("Fils de rang : %d et pid : %d\n", id, getpid());fflush(stdout);
        }
        exit(0);
    
    default:
        int status;
        for(int i =0; i<NF; i++){
            pid_fork = wait(&status);
            printf("Le fils %d a retourné: %d\n", pid_fork, WEXITSTATUS(status) ); fflush(stdout);
        }
    }


    return 0;
}
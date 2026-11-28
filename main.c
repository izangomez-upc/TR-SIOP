#include <stdio.h>      
#include <stdlib.h>     
#include <unistd.h>     
#include <sys/wait.h>   
#include <pthread.h>    

int es_primer(int n) {
  int primer = 1;
  for (int i = 2; i <= n/i && primer; i++) {
    if (n%i == 0) primer = 0;
  }
  return primer;
}

int comptar_primers(int n1, int n2) {
    int numPrimers = 0;
    for (int i = n1; i <= n2; i++) {
        if (es_primer(i)) numPrimers++;
    }
    return numPrimers;
}

void *fil(void *arg) {
    int *dades = arg;                                
    int n1 = dades[0];
    int n2 = dades[1];
    int resultat = comptar_primers(n1, n2);          
    dades[2] = resultat;                             
    return NULL;                                     
}

int main (int argc, char *argv[]) {
    if (argc != 4) {
        printf("Nombre d'arguments incorrecte.\n");
        exit(1);
    }
    if (argv[1][0] != 'F' && argv[1][0] != 'T') {
        printf("Parametres incorrectes.\n");
        exit(1);
    }
    if (atoi(argv[2]) <= 0) {
        printf("El primer numero ha de ser major que 0.\n");
        exit(1);
    }
    if (atoi(argv[3]) <= 0) {
        printf("El segon numero ha de ser major que 0.\n");
        exit(1);
    }
    int n = atoi(argv[2]);
    int limit = atoi(argv[3]);
    int tros = limit / n;
    int primers = 0;
    if (argv[1][0] == 'F') {
        int fd[n][2];                                    
        for (int i = 0; i < n; i++) {
            int n1 = i * tros + 1;
            int n2;
            if (i == n - 1) n2 = limit;
            else n2 = (i + 1) * tros;
            if (pipe(fd[i]) < 0) {
                printf("Error a la pipe\n");
                exit(1);
            }
            int pid = fork();
            if (pid < 0) {
                printf("Error al fork\n");
                exit(1);
            }
            if (pid == 0) {
                int resultat = comptar_primers(n1, n2);          
                write(fd[i][1], &resultat, sizeof(int));         
                close(fd[i][1]);
                exit(0);
            }
            close(fd[i][1]);                                     
        }
        for (int i = 0; i < n; i++) {
            int resultat;
            read(fd[i][0], &resultat, sizeof(int));              
            primers += resultat;
            close(fd[i][0]);
        }
        while (waitpid(-1, NULL, 0) > 0);                        
    }
    else if (argv[1][0] == 'T') {
        int dades[n][3];                                         
        pthread_t thread_id[n];                                  
        for (int i = 0; i < n; i++) {
            int n1 = i * tros + 1;
            int n2;
            if (i == n - 1) n2 = limit;
            else n2 = (i + 1) * tros;
            dades[i][0] = n1;                                   
            dades[i][1] = n2;
            if (pthread_create(&thread_id[i], NULL, fil, dades[i]) != 0) {
                printf("Error al pthread_create\n");
                exit(1);
            }
        }
        for (int i = 0; i < n; i++) {
            pthread_join(thread_id[i], NULL);                    
            int resultat = dades[i][2];                          
            primers += resultat;
        }
    }
    primers--;
    printf("%d\n", primers);
}

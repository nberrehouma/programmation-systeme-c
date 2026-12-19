/**
 * Section 3.2 : Communication Inter-Processus (IPC) - Mémoire Partagée
 * Algorithme : ProducteurMemoirePartagee / ConsommateurMemoirePartagee
 * Description : Partage d'un segment mémoire System V entre un parent et un enfant,
 *               synchronisé par un sémaphore (opérations P = attendre, V = libérer).
 * Compilation : gcc -Wall -Wextra 3_2_memoire_partagee.c -o memoire_partagee
 * Exécution   : ./memoire_partagee
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>  // Pour shmget(), shmat(), shmdt(), shmctl()
#include <sys/sem.h>  // Pour semget(), semctl(), semop()
#include <string.h>

#define CLE 1234
#define TAILLE_SEGMENT 1024

// Union requise pour semctl() sous Linux
union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

// Crée et initialise un sémaphore binaire à 1 (libre)
int creer_semaphore(int cle) {
    int semid = semget(cle, 1, 0666 | IPC_CREAT);
    if (semid == -1) {
        perror("semget");
        exit(EXIT_FAILURE);
    }

    union semun arg;
    arg.val = 1; // 1 = ressource disponible
    if (semctl(semid, 0, SETVAL, arg) == -1) {
        perror("semctl");
        exit(EXIT_FAILURE);
    }
    return semid;
}

// Opération P (Proberen / Wait / Attendre) : décrémente le sémaphore de 1
void P(int semid) {
    struct sembuf op = {0, -1, 0};
    semop(semid, &op, 1);
}

// Opération V (Verhogen / Signal / Libérer) : incrémente le sémaphore de 1
void V(int semid) {
    struct sembuf op = {0, 1, 0};
    semop(semid, &op, 1);
}

int main() {
    int shmid, semid;
    char *memoire_partagee;

    // 1. Création du segment de mémoire partagée
    shmid = shmget(CLE, TAILLE_SEGMENT, 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    // 2. Attachement du segment à l'espace d'adressage du processus
    memoire_partagee = (char *)shmat(shmid, NULL, 0);
    if (memoire_partagee == (char *)-1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    // 3. Création du sémaphore de synchronisation
    semid = creer_semaphore(CLE);

    pid_t pid = fork();
    if (pid == 0) {
        // --- PROCESSUS ENFANT (Producteur) ---
        for (int i = 0; i < 5; i++) {
            P(semid); // Acquiert le verrou
            sprintf(memoire_partagee, "Message %d du producteur", i);
            printf("Producteur a écrit: %s\n", memoire_partagee);
            V(semid); // Libère le verrou
            sleep(1);
        }
    } else {
        // --- PROCESSUS PARENT (Consommateur) ---
        for (int i = 0; i < 5; i++) {
            P(semid); // Acquiert le verrou
            printf("Consommateur a lu: %s\n", memoire_partagee);
            V(semid); // Libère le verrou
            sleep(2);
        }

        // Nettoyage des ressources IPC
        shmdt(memoire_partagee);
        shmctl(shmid, IPC_RMID, NULL);
        semctl(semid, 0, IPC_RMID);
    }

    return 0;
}

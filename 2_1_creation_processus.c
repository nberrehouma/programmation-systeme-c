/**
 * Section 2.1 : Création et Gestion de Processus
 * Algorithme : ExecuterAvecFork(commande, arguments)
 * Description : Crée un processus enfant avec fork(), remplace son image
 *               mémoire par la commande 'ls -l' avec execvp(), et synchronise
 *               le parent avec waitpid().
 * Compilation : gcc -Wall -Wextra 2_1_creation_processus.c -o creation_processus
 * Exécution   : ./creation_processus
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   // Pour fork(), execvp()
#include <sys/wait.h> // Pour waitpid(), WIFEXITED(), WEXITSTATUS()
#include <string.h>

int executer_commande(const char *commande, char *const arguments[]) {
    // Création d'un processus enfant (clonage du processus parent)
    pid_t pid = fork();

    if (pid == -1) {
        // Échec du fork
        perror("Erreur fork");
        return -1;
    }

    if (pid == 0) {
        // --- CODE DU PROCESSUS ENFANT ---
        // Remplace le processus enfant par le programme 'commande'
        execvp(commande, arguments);

        // Si execvp() retourne, c'est qu'une erreur s'est produite
        perror("Erreur exec");
        exit(EXIT_FAILURE);
    } else {
        // --- CODE DU PROCESSUS PARENT ---
        int statut;
        // Attend que l'enfant (identifié par pid) se termine
        waitpid(pid, &statut, 0);

        // Vérifie si l'enfant s'est terminé normalement
        if (WIFEXITED(statut)) {
            printf("Processus %d terminé avec statut: %d\n",
                   pid, WEXITSTATUS(statut));
            return WEXITSTATUS(statut);
        } else {
            printf("Processus %d terminé anormalement\n", pid);
            return -1;
        }
    }
}

int main() {
    // Tableau d'arguments terminé obligatoirement par NULL
    char *arguments[] = {"ls", "-l", NULL};

    printf("Début exécution commande...\n");
    int resultat = executer_commande("ls", arguments);
    printf("Résultat: %d\n", resultat);

    return 0;
}

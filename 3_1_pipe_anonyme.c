/**
 * Section 3.1 : Communication Inter-Processus (IPC) - Tubes (Pipes) Anonymes
 * Algorithme : CommunicationParentEnfant()
 * Description : Crée un pipe unidirectionnel (FIFO) entre un processus parent
 *               (écrivain sur tube[1]) et un processus enfant (lecteur sur tube[0]).
 * Compilation : gcc -Wall -Wextra 3_1_pipe_anonyme.c -o pipe_anonyme
 * Exécution   : ./pipe_anonyme
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   // Pour pipe(), fork(), read(), write(), close()
#include <string.h>   // Pour strlen()
#include <sys/wait.h> // Pour wait()

#define TAILLE_MESSAGE 100

int main() {
    int tube[2]; // tube[0] = lecture, tube[1] = écriture
    pid_t pid;
    char message[TAILLE_MESSAGE];

    // 1. Création du pipe avant le fork() pour qu'il soit partagé
    if (pipe(tube) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // 2. Création du processus enfant
    pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // --- PROCESSUS ENFANT (Lecteur) ---
        close(tube[1]); // Ferme l'extrémité d'écriture inutilisée

        // Lit le message envoyé par le parent
        ssize_t nb_octets_lus = read(tube[0], message, TAILLE_MESSAGE);
        if (nb_octets_lus > 0) {
            printf("Enfant a reçu: %s\n", message);
        }

        close(tube[0]);
        exit(EXIT_SUCCESS);
    } else {
        // --- PROCESSUS PARENT (Écrivain) ---
        close(tube[0]); // Ferme l'extrémité de lecture inutilisée

        const char *message_envoye = "Bonjour du parent!";
        // +1 pour inclure le caractère de fin de chaîne '\0'
        write(tube[1], message_envoye, strlen(message_envoye) + 1);
        close(tube[1]);

        // Attend la fin du processus enfant
        wait(NULL);
        printf("Parent: communication terminée\n");
    }

    return 0;
}

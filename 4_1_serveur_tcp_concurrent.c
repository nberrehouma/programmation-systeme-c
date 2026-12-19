/**
 * Section 4.1 : Programmation Socket Avancée - Serveur TCP Concurrent
 * Algorithme : ServeurTCP / GererClient
 * Description : Serveur TCP écho multithreadé capable de gérer plusieurs
 *               clients simultanément en créant un thread détaché par client.
 * Compilation : gcc -Wall -Wextra -pthread 4_1_serveur_tcp_concurrent.c -o serveur_tcp
 * Exécution   : ./serveur_tcp
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define TAILLE_BUFFER 1024

// Fonction exécutée par un thread dédié à un client
void* gerer_client(void *socket_ptr) {
    int socket_client = *(int*)socket_ptr;
    free(socket_ptr); // Libère l'entier alloué dans main()

    char buffer[TAILLE_BUFFER];
    ssize_t nb_octets_lus;

    printf("Nouveau client connecté (socket: %d)\n", socket_client);

    // Boucle de réception et d'écho
    while ((nb_octets_lus = read(socket_client, buffer, TAILLE_BUFFER - 1)) > 0) {
        buffer[nb_octets_lus] = '\0';
        printf("Client %d: %s", socket_client, buffer);

        // Renvoie le message tel quel au client (écho)
        if (write(socket_client, buffer, nb_octets_lus) == -1) {
            perror("write");
            break;
        }

        // Vérifie si le client demande la fermeture
        if (strncmp(buffer, "QUIT", 4) == 0) {
            printf("Client %d a demandé à quitter\n", socket_client);
            break;
        }
    }

    if (nb_octets_lus == 0) {
        printf("Client %d déconnecté\n", socket_client);
    } else if (nb_octets_lus == -1) {
        perror("read");
    }

    close(socket_client);
    return NULL;
}

int main() {
    int socket_serveur, socket_client;
    struct sockaddr_in adresse_serveur, adresse_client;
    socklen_t taille_adresse;
    pthread_t thread_id;

    // 1. Création du socket TCP (SOCK_STREAM)
    socket_serveur = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_serveur == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // 2. Permet de réutiliser immédiatement le port après redémarrage
    int opt = 1;
    if (setsockopt(socket_serveur, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // 3. Configuration de l'adresse locale du serveur
    adresse_serveur.sin_family = AF_INET;
    adresse_serveur.sin_addr.s_addr = INADDR_ANY; // Écoute sur toutes les interfaces
    adresse_serveur.sin_port = htons(PORT);       // Conversion en ordre réseau

    // 4. Liaison (bind) du socket à l'adresse/port
    if (bind(socket_serveur, (struct sockaddr*)&adresse_serveur, sizeof(adresse_serveur)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // 5. Mise en écoute (file d'attente de 10 connexions)
    if (listen(socket_serveur, 10) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Serveur en écoute sur le port %d...\n", PORT);

    // 6. Boucle infinie d'acceptation des clients
    while (1) {
        taille_adresse = sizeof(adresse_client);
        socket_client = accept(socket_serveur, (struct sockaddr*)&adresse_client, &taille_adresse);
        if (socket_client < 0) {
            perror("accept");
            continue;
        }

        printf("Nouvelle connexion de %s:%d\n",
               inet_ntoa(adresse_client.sin_addr),
               ntohs(adresse_client.sin_port));

        // Allocation dynamique pour éviter les conflits entre threads
        int *nouveau_socket = malloc(sizeof(int));
        *nouveau_socket = socket_client;

        // Création du thread dédié au client
        if (pthread_create(&thread_id, NULL, gerer_client, (void*)nouveau_socket) < 0) {
            perror("pthread_create");
            free(nouveau_socket);
            close(socket_client);
            continue;
        }

        // Détache le thread pour libérer ses ressources automatiquement à la fin
        pthread_detach(thread_id);
    }

    close(socket_serveur);
    return 0;
}

/**
 * Section 4.3 : Programmation Socket Avancée - Serveur UDP Avancé
 * Algorithme : ServeurUDP(port)
 * Description : Serveur UDP sans connexion (SOCK_DGRAM) qui répond aux
 *               commandes ECHO, TIME et QUIT en utilisant l'adresse de chaque client.
 * Compilation : gcc -Wall -Wextra 4_3_serveur_udp_avance.c -o serveur_udp
 * Exécution   : ./serveur_udp
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>       // Pour time() et ctime()

#define PORT 8080
#define TAILLE_BUFFER 1024

int main() {
    int socket_serveur;
    struct sockaddr_in adresse_serveur, adresse_client;
    socklen_t taille_adresse;
    char buffer[TAILLE_BUFFER];
    ssize_t nb_octets_recus;

    // 1. Création du socket UDP (SOCK_DGRAM)
    socket_serveur = socket(AF_INET, SOCK_DGRAM, 0);
    if (socket_serveur == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // 2. Configuration de l'adresse du serveur
    adresse_serveur.sin_family = AF_INET;
    adresse_serveur.sin_addr.s_addr = INADDR_ANY;
    adresse_serveur.sin_port = htons(PORT);

    // 3. Liaison du socket au port 8080
    if (bind(socket_serveur, (struct sockaddr*)&adresse_serveur, sizeof(adresse_serveur)) < 0) {
        perror("bind");
        close(socket_serveur);
        exit(EXIT_FAILURE);
    }

    printf("Serveur UDP en écoute sur le port %d...\n", PORT);

    // 4. Boucle infinie de réception des datagrammes
    while (1) {
        taille_adresse = sizeof(adresse_client);
        memset(buffer, 0, TAILLE_BUFFER); // Remise à zéro du tampon

        // Réception d'un datagramme + récupération de l'adresse de l'expéditeur
        nb_octets_recus = recvfrom(socket_serveur, buffer, TAILLE_BUFFER - 1, 0,
                                   (struct sockaddr*)&adresse_client, &taille_adresse);
        if (nb_octets_recus < 0) {
            perror("recvfrom");
            continue;
        }

        printf("Message reçu de %s:%d: %s",
               inet_ntoa(adresse_client.sin_addr),
               ntohs(adresse_client.sin_port),
               buffer);

        // 5. Traitement des commandes
        if (strncmp(buffer, "ECHO", 4) == 0) {
            // Renvoie le datagramme reçu à son expéditeur
            sendto(socket_serveur, buffer, nb_octets_recus, 0,
                   (struct sockaddr*)&adresse_client, taille_adresse);
        } else if (strncmp(buffer, "TIME", 4) == 0) {
            // Envoie l'heure actuelle du système
            time_t maintenant = time(NULL);
            char *heure = ctime(&maintenant);
            sendto(socket_serveur, heure, strlen(heure), 0,
                   (struct sockaddr*)&adresse_client, taille_adresse);
        } else if (strncmp(buffer, "QUIT", 4) == 0) {
            const char *message = "Au revoir!\n";
            sendto(socket_serveur, message, strlen(message), 0,
                   (struct sockaddr*)&adresse_client, taille_adresse);
        } else {
            const char *message = "Commande non reconnue\n";
            sendto(socket_serveur, message, strlen(message), 0,
                   (struct sockaddr*)&adresse_client, taille_adresse);
        }
    }

    close(socket_serveur);
    return 0;
}

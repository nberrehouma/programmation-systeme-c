/**
 * Section 4.2 : Programmation Socket Avancée - Client TCP Avancé
 * Algorithme : ClientTCP / EnvoyerRequete
 * Description : Client TCP avec résolution DNS, configuration de timeouts
 *               en lecture/écriture (5 s) et boucle de dialogue.
 * Compilation : gcc -Wall -Wextra 4_2_client_tcp_avance.c -o client_tcp
 * Exécution   : ./client_tcp localhost
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/time.h>   // Pour struct timeval
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>      // Pour gethostbyname()
#include <errno.h>      // Pour errno, EWOULDBLOCK, EAGAIN

#define PORT 8080
#define TAILLE_BUFFER 1024
#define TIMEOUT 5

int creer_client_tcp(const char *serveur, int port) {
    int socket_client;
    struct sockaddr_in adresse_serveur;
    struct hostent *he;

    // 1. Résolution DNS du nom d'hôte (ex: "localhost")
    he = gethostbyname(serveur);
    if (he == NULL) {
        herror("gethostbyname");
        return -1;
    }

    // 2. Création du socket TCP
    socket_client = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_client == -1) {
        perror("socket");
        return -1;
    }

    // 3. Configuration des timeouts (réception et envoi)
    struct timeval timeout;
    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;

    if (setsockopt(socket_client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        perror("setsockopt SO_RCVTIMEO");
    }
    if (setsockopt(socket_client, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout)) < 0) {
        perror("setsockopt SO_SNDTIMEO");
    }

    // 4. Configuration de l'adresse du serveur
    adresse_serveur.sin_family = AF_INET;
    adresse_serveur.sin_port = htons(port);
    memcpy(&adresse_serveur.sin_addr, he->h_addr_list[0], he->h_length);

    // 5. Connexion au serveur
    if (connect(socket_client, (struct sockaddr*)&adresse_serveur, sizeof(adresse_serveur)) < 0) {
        perror("connect");
        close(socket_client);
        return -1;
    }

    printf("Connecté au serveur %s:%d\n", serveur, port);
    return socket_client;
}

int envoyer_requete(int socket, const char *requete, char *reponse, int taille_reponse) {
    ssize_t octets_envoyes, octets_recus;

    // Envoi de la requête
    octets_envoyes = send(socket, requete, strlen(requete), 0);
    if (octets_envoyes < 0) {
        if (errno == EWOULDBLOCK || errno == EAGAIN) {
            printf("Timeout lors de l'envoi\n");
        } else {
            perror("send");
        }
        return -1;
    }
    printf("Requête envoyée (%zd octets): %s", octets_envoyes, requete);

    // Réception de la réponse
    octets_recus = recv(socket, reponse, taille_reponse - 1, 0);
    if (octets_recus < 0) {
        if (errno == EWOULDBLOCK || errno == EAGAIN) {
            printf("Timeout lors de la réception\n");
        } else {
            perror("recv");
        }
        return -1;
    }

    reponse[octets_recus] = '\0';
    printf("Réponse reçue (%zd octets): %s", octets_recus, reponse);
    return (int)octets_recus;
}

int main(int argc, char *argv[]) {
    int socket_client;
    char buffer[TAILLE_BUFFER];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s adresse_serveur\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Connexion au serveur
    socket_client = creer_client_tcp(argv[1], PORT);
    if (socket_client == -1) {
        fprintf(stderr, "Impossible de se connecter au serveur\n");
        exit(EXIT_FAILURE);
    }

    // Boucle de dialogue avec l'utilisateur
    while (1) {
        printf("Entrez un message (ou 'QUIT' pour quitter): ");
        if (fgets(buffer, TAILLE_BUFFER, stdin) == NULL) {
            break;
        }

        if (envoyer_requete(socket_client, buffer, buffer, TAILLE_BUFFER) < 0) {
            break;
        }

        if (strncmp(buffer, "QUIT", 4) == 0) {
            break;
        }
    }

    close(socket_client);
    printf("Déconnecté\n");
    return 0;
}

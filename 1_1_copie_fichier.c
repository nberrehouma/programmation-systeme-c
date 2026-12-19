/**
 * Section 1.1 : Introduction à la Programmation Système
 * Algorithme : CopierFichier(source, destination)
 * Description : Copie un fichier en utilisant les appels système POSIX
 *               (open, read, write, close) et un tampon de 1024 octets.
 * Compilation : gcc -Wall -Wextra 1_1_copie_fichier.c -o copie_fichier
 * Exécution   : ./copie_fichier resources/source.txt resources/destination.txt
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   // Pour read(), write(), close()
#include <fcntl.h>    // Pour open() et les drapeaux O_RDONLY, O_WRONLY, O_CREAT, O_TRUNC
#include <sys/stat.h> // Pour les permissions de fichiers (ex: 0644)

#define TAILLE_TAMPON 1024

int copier_fichier(const char *source, const char *destination) {
    int fd_source, fd_dest;              // Descripteurs de fichiers (file descriptors)
    ssize_t nb_octets_lus, nb_octets_ecrits;
    char tampon[TAILLE_TAMPON];          // Mémoire tampon de 1024 octets

    // 1. Ouverture du fichier source en lecture seule
    fd_source = open(source, O_RDONLY);
    if (fd_source == -1) {
        perror("Erreur ouverture source");
        return -1;
    }

    // 2. Ouverture/Création du fichier destination en écriture seule
    // O_CREAT : crée le fichier s'il n'existe pas (permissions 0644 : rw-r--r--)
    // O_TRUNC : vide le fichier s'il existe déjà
    fd_dest = open(destination, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_dest == -1) {
        perror("Erreur ouverture destination");
        close(fd_source); // Toujours fermer le fichier source avant de quitter
        return -1;
    }

    // 3. Boucle de copie des données par blocs de TAILLE_TAMPON octets
    while ((nb_octets_lus = read(fd_source, tampon, TAILLE_TAMPON)) > 0) {
        // Écrit exactement le nombre d'octets lus dans la destination
        nb_octets_ecrits = write(fd_dest, tampon, nb_octets_lus);
        if (nb_octets_ecrits != nb_octets_lus) {
            perror("Erreur écriture");
            close(fd_source);
            close(fd_dest);
            return -1;
        }
    }

    // 4. Fermeture des deux descripteurs de fichiers
    close(fd_source);
    close(fd_dest);

    // Vérifie si la boucle s'est arrêtée à cause d'une erreur de lecture (-1)
    if (nb_octets_lus == -1) {
        perror("Erreur lecture");
        return -1;
    }

    return 0; // Succès
}

int main(int argc, char *argv[]) {
    // Vérification du nombre d'arguments passés en ligne de commande
    if (argc != 3) {
        fprintf(stderr, "Usage: %s source destination\n", argv[0]);
        return 1;
    }

    if (copier_fichier(argv[1], argv[2]) == 0) {
        printf("Copie réussie!\n");
        return 0;
    } else {
        return 1;
    }
}

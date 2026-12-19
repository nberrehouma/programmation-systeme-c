/**
 * Section 2.2 : Programmation Multithread avec pthread
 * Algorithme : ThreadProducteur / ThreadConsommateur
 * Description : Problème producteur-consommateur synchronisé par un mutex
 *               et deux variables de condition sur un buffer circulaire de 10 cases.
 * Compilation : gcc -Wall -Wextra -pthread 2_2_threads_prod_cons.c -o threads_prod_cons
 * Exécution   : ./threads_prod_cons
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>  // Pour pthread_t, mutex, cond
#include <unistd.h>   // Pour usleep()

#define TAILLE_BUFFER 10

// Structure du buffer circulaire partagé entre les threads
typedef struct {
    int buffer[TAILLE_BUFFER];
    int compte;                          // Nombre d'éléments actuellement dans le buffer
    int index_ecriture;                  // Position où écrire le prochain élément
    int index_lecture;                   // Position où lire le prochain élément
    pthread_mutex_t mutex;               // Verrou d'exclusion mutuelle
    pthread_cond_t cond_production;      // Signalé quand un élément est produit
    pthread_cond_t cond_consommation;    // Signalé quand un élément est consommé
} BufferCirculaire;

BufferCirculaire buffer_global;

// Initialise les indices, le mutex et les variables de condition
void initialiser_buffer(BufferCirculaire *buf) {
    buf->compte = 0;
    buf->index_ecriture = 0;
    buf->index_lecture = 0;
    pthread_mutex_init(&buf->mutex, NULL);
    pthread_cond_init(&buf->cond_production, NULL);
    pthread_cond_init(&buf->cond_consommation, NULL);
}

// Ajoute une valeur dans le buffer circulaire
void produire(BufferCirculaire *buf, int valeur) {
    pthread_mutex_lock(&buf->mutex); // Entrée en section critique

    // Attendre tant que le buffer est plein
    while (buf->compte == TAILLE_BUFFER) {
        pthread_cond_wait(&buf->cond_consommation, &buf->mutex);
    }

    // Insertion de l'élément et avancée circulaire de l'index
    buf->buffer[buf->index_ecriture] = valeur;
    buf->index_ecriture = (buf->index_ecriture + 1) % TAILLE_BUFFER;
    buf->compte++;

    printf("Produit: %d (compte: %d)\n", valeur, buf->compte);

    // Réveille le consommateur si celui-ci attendait
    pthread_cond_signal(&buf->cond_production);
    pthread_mutex_unlock(&buf->mutex); // Sortie de section critique
}

// Retire une valeur du buffer circulaire
int consommer(BufferCirculaire *buf) {
    pthread_mutex_lock(&buf->mutex); // Entrée en section critique

    // Attendre tant que le buffer est vide
    while (buf->compte == 0) {
        pthread_cond_wait(&buf->cond_production, &buf->mutex);
    }

    // Extraction de l'élément et avancée circulaire de l'index
    int valeur = buf->buffer[buf->index_lecture];
    buf->index_lecture = (buf->index_lecture + 1) % TAILLE_BUFFER;
    buf->compte--;

    printf("Consommé: %d (compte: %d)\n", valeur, buf->compte);

    // Réveille le producteur si celui-ci attendait
    pthread_cond_signal(&buf->cond_consommation);
    pthread_mutex_unlock(&buf->mutex); // Sortie de section critique

    return valeur;
}

void* producteur(void *arg) {
    (void)arg; // Évite l'avertissement de paramètre inutilisé
    for (int i = 1; i <= 20; i++) {
        produire(&buffer_global, i);
        usleep(100000); // Pause de 100 ms
    }
    return NULL;
}

void* consommateur(void *arg) {
    (void)arg;
    for (int i = 1; i <= 20; i++) {
        int valeur = consommer(&buffer_global);
        (void)valeur;
        usleep(200000); // Pause de 200 ms (consomme moins vite que la production)
    }
    return NULL;
}

int main() {
    pthread_t thread_prod, thread_cons;
    initialiser_buffer(&buffer_global);

    // Création des deux threads
    pthread_create(&thread_prod, NULL, producteur, NULL);
    pthread_create(&thread_cons, NULL, consommateur, NULL);

    // Attente de la fin d'exécution des deux threads
    pthread_join(thread_prod, NULL);
    pthread_join(thread_cons, NULL);

    printf("Production/Consommation terminée\n");
    return 0;
}

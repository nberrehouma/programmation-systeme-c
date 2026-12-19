/**
 * Section 1.2 : Gestion de la Mémoire
 * Algorithme : AllouerMemoire / LibererMemoire
 * Description : Implémentation C++ d'un gestionnaire de mémoire simple
 *               suivant le total des octets alloués sur le tas (Heap).
 * Compilation : g++ -Wall -Wextra 1_2_gestion_memoire.cpp -o gestion_memoire
 * Exécution   : ./gestion_memoire
 */

#include <iostream>
#include <cstdlib>   // Pour std::malloc, std::free
#include <cstring>   // Pour std::memset
#include <new>       // Pour std::bad_alloc

class GestionnaireMemoire {
private:
    size_t total_alloue; // Compteur cumulé d'octets actuellement alloués

public:
    // Constructeur : initialise le compteur à 0
    GestionnaireMemoire() : total_alloue(0) {}

    // Allocation sécurisée avec initialisation à zéro
    void* allouer(size_t taille) {
        void* ptr = std::malloc(taille);
        if (!ptr) {
            throw std::bad_alloc(); // Lève une exception si le tas est plein
        }

        // Initialise chaque octet du bloc alloué à 0
        std::memset(ptr, 0, taille);

        total_alloue += taille;
        std::cout << "Alloué " << taille << " octets. Total: "
                  << total_alloue << " octets" << std::endl;
        return ptr;
    }

    // Libération sécurisée et mise à jour du compteur
    void liberer(void* ptr, size_t taille) {
        if (ptr) {
            std::free(ptr);
            total_alloue -= taille;
            std::cout << "Libéré " << taille << " octets. Total: "
                      << total_alloue << " octets" << std::endl;
        }
    }

    // Destructeur : alerte en cas de fuite mémoire oubliée
    ~GestionnaireMemoire() {
        if (total_alloue > 0) {
            std::cout << "Attention: " << total_alloue
                      << " octets non libérés!" << std::endl;
        }
    }
};

int main() {
    GestionnaireMemoire gestionnaire;

    try {
        // Allocation d'un tableau de 100 entiers sur le tas
        int* tableau = static_cast<int*>(gestionnaire.allouer(100 * sizeof(int)));

        // Utilisation du tableau
        for (int i = 0; i < 100; ++i) {
            tableau[i] = i * i;
        }

        // Libération de la mémoire
        gestionnaire.liberer(tableau, 100 * sizeof(int));
    } catch (const std::bad_alloc& e) {
        std::cerr << "Échec allocation mémoire: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}

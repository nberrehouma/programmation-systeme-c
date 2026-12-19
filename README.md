# Partie II : Programmation Système en C/C++

Ce dépôt contient les 9 exemples pratiques du cours **Algorithmique avancée pour les systèmes et réseaux — Partie II : Programmation Système** (Master Réseaux et Sécurité, Université de la Formation Continue), présentés par **Nabil Berrehouma**.

Chaque programme illustre un algorithme fondamental de la programmation système sous Linux/UNIX : gestion des fichiers, mémoire, processus, threads, communication inter-processus (IPC) et sockets réseau.

---

## Prérequis

Pour compiler et exécuter les programmes, vous avez besoin de :

* Un environnement **Linux**, **macOS** ou **WSL (Windows Subsystem for Linux)**.
* Les compilateurs **`gcc`** (pour les fichiers `.c`) et **`g++`** (pour le fichier `.cpp`).
* La bibliothèque **`pthread`** (incluse dans les systèmes POSIX).
* Un utilitaire comme **`nc` (netcat)** pour tester le serveur UDP (optionnel).

---

## Structure du dépôt

```text
programmation-systeme-c/
├── README.md                          # Guide des étudiants (ce fichier)
├── resources/
│   └── source.txt                     # Fichier texte de test pour la section 1.1
├── 1_1_copie_fichier.c                # Chapitre 1.1 : Copie de fichier (open/read/write/close)
├── 1_2_gestion_memoire.cpp            # Chapitre 1.2 : Gestionnaire de mémoire (malloc/memset/free)
├── 2_1_creation_processus.c           # Chapitre 2.1 : Processus (fork/execvp/waitpid)
├── 2_2_threads_prod_cons.c            # Chapitre 2.2 : Producteur–consommateur (pthread/mutex)
├── 3_1_pipe_anonyme.c                 # Chapitre 3.1 : Tube anonyme (pipe FIFO)
├── 3_2_memoire_partagee.c             # Chapitre 3.2 : Mémoire partagée & sémaphore System V
├── 4_1_serveur_tcp_concurrent.c       # Chapitre 4.1 : Serveur TCP concurrent multithreadé
├── 4_2_client_tcp_avance.c            # Chapitre 4.2 : Client TCP robuste avec timeouts
└── 4_3_serveur_udp_avance.c           # Chapitre 4.3 : Serveur UDP sans connexion
```

---

## Guide par chapitre (Compilation, Exécution & Déroulement)

### Chapitre 1 : Fichiers et mémoire

#### 1.1 Copie de fichier (`1_1_copie_fichier.c`) — *Slides 3–4*

* **Objectif :** Copier le contenu d’un fichier source vers un fichier destination avec les appels système `open`, `read`, `write` et `close` (sans passer par `fopen`).
* **Entrées / Sorties :** Chemins des fichiers source et destination en arguments. Retourne `0` en cas de succès, `-1` (ou `1` dans `main`) en cas d'erreur.
* **Compilation :**

  ```bash
  gcc -Wall -Wextra 1_1_copie_fichier.c -o copie_fichier
  ```
* **Exécution :**

  ```bash
  ./copie_fichier resources/source.txt resources/destination.txt
  ```
* **Déroulement :**
  1. Ouvrir le fichier source en lecture seule (`O_RDONLY`) et le fichier destination en écriture/création (`O_WRONLY | O_CREAT | O_TRUNC`).
  2. Lire un bloc de **1 024 octets** dans un tampon via `read()`.
  3. Écrire exactement le nombre d'octets lus via `write()`, et répéter tant que `read()` renvoie une valeur supérieure à `0` (`0` marque la fin du fichier).
  4. Fermer les deux descripteurs de fichier (`close()`), même en cas d'erreur.
* **Exemple (fichier de 2 500 octets) :** `read` lit `1024`, puis `1024`, puis `452` octets, puis renvoie `0` (fin de fichier) → `Copie réussie!`.

---

#### 1.2 Gestion de la mémoire (`1_2_gestion_memoire.cpp`) — *Slides 5–6*

* **Objectif :** Allouer un bloc mémoire initialisé à zéro, le libérer et suivre le total d'octets alloués pour repérer les fuites mémoire.
* **Entrées / Sorties :** Taille demandée en octets ; pointeur et taille du bloc à libérer. Retourne un pointeur vers le bloc (ou lève `std::bad_alloc`).
* **Compilation :**

  ```bash
  g++ -Wall -Wextra 1_2_gestion_memoire.cpp -o gestion_memoire
  ```
* **Exécution :**

  ```bash
  ./gestion_memoire
  ```
* **Déroulement :**
  1. Demander la mémoire sur le tas avec `malloc` ; si le retour est `NULL`, lever `bad_alloc`.
  2. Initialiser le bloc à zéro avec `memset`.
  3. Ajouter la taille au compteur `total_alloue`.
  4. `free` libère le bloc et décrémente le compteur. Le destructeur alerte si `total_alloue > 0` à la fin du programme.
* **Exemple (tableau de 100 entiers de 4 octets) :**
  * `allouer(100 * sizeof(int))` → `Alloué 400 octets. Total: 400`
  * `liberer(tableau, 400)` → `Libéré 400 octets. Total: 0`
  * *Sans appel à `liberer` :* le destructeur affiche `Attention: 400 octets non libérés!`.

---

### Chapitre 2 : Processus et threads

#### 2.1 Création de processus : `fork` et `exec` (`2_1_creation_processus.c`) — *Slides 7–8*

* **Objectif :** Lancer une commande externe dans un processus enfant, puis attendre sa fin depuis le processus parent (le schéma classique d'un shell).
* **Entrées / Sorties :** Nom de la commande et tableau d'arguments terminé par `NULL`. Retourne le code de retour de la commande (`-1` si erreur).
* **Compilation :**

  ```bash
  gcc -Wall -Wextra 2_1_creation_processus.c -o creation_processus
  ```
* **Exécution :**

  ```bash
  ./creation_processus
  ```
* **Déroulement :**
  1. `fork()` duplique le processus : il renvoie `0` dans l’enfant et le PID de l'enfant dans le parent.
  2. **Enfant :** `execvp()` remplace son programme par celui de la commande (`ls -l`).
  3. Si `execvp()` échoue (on n'y arrive que s'il y a une erreur) : `perror` puis `exit(EXIT_FAILURE)`.
  4. **Parent :** `waitpid()` attend la fin de l’enfant et lit son statut de sortie.
* **Exemple :** Exécution de `ls -l` — l'enfant affiche la liste des fichiers, le parent attend et affiche `statut: 0`.

---

#### 2.2 Threads : producteur et consommateur (`2_2_threads_prod_cons.c`) — *Slides 9–10*

* **Objectif :** Faire coopérer deux threads sur un buffer circulaire partagé de 10 cases, sans perte ni corruption de données.
* **Entrées / Sorties :** Buffer partagé de 10 cases, un mutex et deux variables de condition. Produit et consomme les valeurs dans l'ordre sans doublon.
* **Compilation :** *(le drapeau `-pthread` est obligatoire)*

  ```bash
  gcc -Wall -Wextra -pthread 2_2_threads_prod_cons.c -o threads_prod_cons
  ```
* **Exécution :**

  ```bash
  ./threads_prod_cons
  ```
* **Déroulement :**
  1. Verrouiller le mutex (`pthread_mutex_lock`) avant tout accès au buffer.
  2. Si le buffer est plein (producteur) ou vide (consommateur) : appeler `pthread_cond_wait` dans une boucle **`while`** (et non `if`, pour se prémunir contre les réveils intempestifs).
  3. Écrire ou lire à l’index circulaire (`modulo 10`) et ajuster le compteur `compte`.
  4. Signaler l’autre thread (`pthread_cond_signal`), puis déverrouiller le mutex.
* **Note :** Dans le code, le producteur dort **100 ms** et le consommateur **200 ms**. Comme le producteur est plus rapide, le compteur a tendance à monter.

---

### Chapitre 3 : Communication inter-processus (IPC)

#### 3.1 Tube anonyme (`3_1_pipe_anonyme.c`) — *Slides 11–12*

* **Objectif :** Envoyer un message du processus parent vers son enfant par un tube anonyme unidirectionnel (FIFO).
* **Entrées / Sorties :** Message écrit par le parent dans un tube créé avant le `fork()`. Affiché par l'enfant.
* **Compilation :**

  ```bash
  gcc -Wall -Wextra 3_1_pipe_anonyme.c -o pipe_anonyme
  ```
* **Exécution :**

  ```bash
  ./pipe_anonyme
  ```
* **Déroulement :**
  1. `pipe(tube)` crée deux descripteurs : `tube[0]` (lecture) et `tube[1]` (écriture).
  2. `fork()` : l’enfant hérite des deux descripteurs.
  3. Chacun ferme l’extrémité inutilisée (l'enfant ferme l'écriture `tube[1]`, le parent ferme la lecture `tube[0]`) — indispensable pour que le lecteur détecte la fin du flux.
  4. Le parent écrit, l’enfant lit, chacun ferme son extrémité, et le parent attend avec `wait()`.
* **Exemple :** Le parent écrit `"Bonjour du parent!"` (18 caractères + `\0` = **19 octets**), l’enfant le lit et l'affiche, puis le parent affiche `communication terminée`.

---

#### 3.2 Mémoire partagée et sémaphore (`3_2_memoire_partagee.c`) — *Slides 13–14*

* **Objectif :** Échanger des données entre processus via un segment mémoire commun (la méthode IPC la plus rapide), protégé par un sémaphore en exclusion mutuelle.
* **Entrées / Sorties :** Clé IPC `1234`, taille de `1 024` octets et sémaphore initialisé à `1`.
* **Compilation :**

  ```bash
  gcc -Wall -Wextra 3_2_memoire_partagee.c -o memoire_partagee
  ```
* **Exécution :**

  ```bash
  ./memoire_partagee
  ```
* **Déroulement :**
  1. `shmget()` crée le segment et `shmat()` l’attache à l’espace mémoire du processus.
  2. `semget()` et `semctl()` créent le sémaphore et l'initialisent à `1`.
  3. À chaque accès : **`P(sem)`** (attendre / verrouiller), lire ou écrire dans le segment, puis **`V(sem)`** (libérer).
  4. En fin d'exécution : détachement (`shmdt`) et suppression du segment et du sémaphore (`shmctl` / `semctl` avec `IPC_RMID`).
* **Remarque :** Le sémaphore garantit l'exclusion mutuelle, pas une alternance stricte entre producteur et consommateur (l'ordre dépend de l'ordonnancement du système).

---

### Chapitre 4 : Sockets réseau

#### 4.1 Serveur TCP concurrent (`4_1_serveur_tcp_concurrent.c`) — *Slides 15–16*

* **Objectif :** Servir plusieurs clients TCP simultanément en confiant chaque nouvelle connexion à un thread dédié (serveur écho).
* **Entrées / Sorties :** Port d’écoute `8080` et messages des clients. Renvoie l'écho de chaque message et ferme la connexion sur `"QUIT"` ou déconnexion.
* **Compilation :**

  ```bash
  gcc -Wall -Wextra -pthread 4_1_serveur_tcp_concurrent.c -o serveur_tcp
  ```
* **Exécution :** *(laisser tourner dans un premier terminal)*

  ```bash
  ./serveur_tcp
  ```
* **Déroulement :**
  1. `socket()`, `setsockopt(SO_REUSEADDR)`, `bind()`, puis `listen(10)`.
  2. `accept()` bloque jusqu’à l’arrivée d’un client.
  3. `pthread_create()` lance `gerer_client` sur un socket alloué dynamiquement avec `malloc`, puis `pthread_detach()` (évite d'avoir à appeler `pthread_join`) et retour immédiat à `accept()`.
  4. Le thread lit et renvoie l'écho jusqu'à `"QUIT"` ou déconnexion, puis ferme le socket (`close`).

---

#### 4.2 Client TCP robuste (`4_2_client_tcp_avance.c`) — *Slides 17–18*

* **Objectif :** Se connecter à un serveur TCP avec résolution DNS, gestion des timeouts (5 s) et boucle de dialogue requête/réponse.
* **Entrées / Sorties :** Adresse du serveur (nom ou IP) en argument, port `8080` et messages saisis par l'utilisateur.
* **Compilation :**

  ```bash
  gcc -Wall -Wextra 4_2_client_tcp_avance.c -o client_tcp
  ```
* **Exécution :** *(dans un second terminal, pendant que `serveur_tcp` tourne)*

  ```bash
  ./client_tcp localhost
  ```
* **Déroulement :**
  1. Résoudre le nom de domaine (`gethostbyname`) et créer le socket TCP.
  2. Configurer les timeouts d’envoi et de réception (`SO_SNDTIMEO`, `SO_RCVTIMEO`) à **5 secondes**.
  3. Appeler `connect()`.
  4. Envoyer (`send`) et recevoir (`recv`) en boucle ; un délai dépassé (`EAGAIN` / `EWOULDBLOCK`) est signalé comme timeout.
* **Exercice pour les étudiants :** Le pseudo-code du cours prévoit **3 tentatives de connexion** avec une attente croissante de `2 × n` secondes (`2 s`, `4 s`, `6 s`), mais le code C fourni n'effectue qu'une seule tentative. Essayez d'ajouter cette boucle de reconnexion dans `creer_client_tcp()` !

---

#### 4.3 Serveur UDP (`4_3_serveur_udp_avance.c`) — *Slides 19–20*

* **Objectif :** Répondre à des commandes simples (`ECHO`, `TIME`, `QUIT`) par datagrammes, sans connexion préalable.
* **Entrées / Sorties :** Port d’écoute `8080` et datagrammes texte. Répond par l'écho, l'heure du serveur, `"Au revoir!"` ou `"Commande non reconnue"`.
* **Compilation :**

  ```bash
  gcc -Wall -Wextra 4_3_serveur_udp_avance.c -o serveur_udp
  ```
* **Exécution :**

  ```bash
  ./serveur_udp
  ```
* **Test rapide depuis un autre terminal (avec `netcat`) :**

  ```bash
  nc -u localhost 8080
  ```

  *(Tapez ensuite `TIME`, `ECHO salut`, `XYZ`, ou `QUIT`)*
* **Déroulement :**
  1. Créer un socket de type `SOCK_DGRAM` puis `bind()` (ni `listen`, ni `accept` en UDP).
  2. `recvfrom()` reçoit à la fois le message et l’adresse de l'expéditeur (`adresse_client`).
  3. Aiguiller selon le début du message (`ECHO`, `TIME`, `QUIT` ou autre).
  4. `sendto()` renvoie la réponse à l'adresse récupérée, puis retour à `recvfrom()`.

---

## À retenir (Synthèse)

* **Processus :** `fork` + `exec` offrent des espaces mémoire séparés et une isolation forte.
* **Threads :** La mémoire étant partagée, l'usage des mutex et variables de condition est obligatoire.
* **IPC :** Le *pipe* est simple pour les processus parent-enfant ; la mémoire partagée est la plus rapide mais exige un sémaphore.
* **Sockets :** TCP est fiable et avec connexion ; UDP est léger et sans connexion.
* **Règle d'or :** Toute ressource partagée doit être protégée, tout appel système doit être testé (`-1` ou `NULL`), et toute ressource ouverte doit être libérée (`close`, `free`, `IPC_RMID`).
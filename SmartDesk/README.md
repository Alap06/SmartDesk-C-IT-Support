# SmartDesk — Système de gestion du support IT (Helpdesk)

SmartDesk est une application console écrite en **C (C11)** qui simule le fonctionnement d’un service de support informatique (IT Helpdesk) dans une entreprise de taille moyenne.  
Le projet met en pratique les notions fondamentales de la programmation C : **structures**, **pointeurs**, **allocation dynamique**, **listes chaînées**, **files (FIFO)**, **files de priorité**, **pile (LIFO)**, **tri/recherche**, **modularité** et **persistance par fichiers binaires**.

---

## Table des matières

- [Objectif du projet](#objectif-du-projet)
- [Principe de fonctionnement](#principe-de-fonctionnement)
- [Fonctionnalités par rôle](#fonctionnalités-par-rôle)
- [Architecture du projet](#architecture-du-projet)
- [Structures de données utilisées](#structures-de-données-utilisées)
- [Modules et responsabilités](#modules-et-responsabilités)
- [Persistance des données](#persistance-des-données)
- [Outils et technologies](#outils-et-technologies)
- [Compilation](#compilation)
- [Exécution](#exécution)
- [Premier lancement (comptes)](#premier-lancement-comptes)
- [Captures d’écran (console)](#captures-décran-console)
- [Limites connues](#limites-connues)
- [Pistes d’amélioration](#pistes-damélioration)
- [Contexte académique](#contexte-académique)

---

## Objectif du projet

L’objectif est de modéliser un système réel de gestion d’incidents informatiques :

- un **employé** déclare un problème (ticket) ;
- le ticket est **enregistré, priorisé et suivi** ;
- un **technicien** prend en charge, diagnostique et résout l’incident ;
- un **administrateur** supervise les utilisateurs, les équipements, les statistiques et les sauvegardes.

Le projet vise surtout à démontrer une conception modulaire en C et l’utilisation de plusieurs structures de données adaptées à des besoins concrets.

---

## Principe de fonctionnement

### Cycle de vie d’un ticket

1. **Création** : un utilisateur crée un ticket (titre, description, catégorie, priorité).
2. **File d’attente** : le ticket entre dans la file FIFO des demandes entrantes.
3. **Priorisation** : le ticket est aussi inséré dans la file de priorité (Critique > Haute > Moyenne > Basse ; à priorité égale, le plus ancien passe en premier).
4. **Affectation** : un technicien est assigné au ticket.
5. **Traitement** : le technicien met à jour le statut (En attente / Assigné / En cours / Résolu / Fermé), ajoute diagnostic et actions.
6. **Clôture / réouverture** : le ticket peut être résolu/fermé, puis rouvert si nécessaire.
7. **Historique & notifications** : les actions importantes génèrent des notifications et peuvent être tracées.

### Statuts d’un ticket

| Statut | Signification |
|---|---|
| `Open` | Ticket créé, non traité |
| `Pending` | En attente d’informations / d’action |
| `Assigned` | Assigné à un technicien |
| `In Progress` | En cours de traitement |
| `Resolved` | Résolu par le technicien |
| `Closed` | Clôturé |

### Priorités

`Critical` > `High` > `Medium` > `Low`

### Catégories

`Hardware`, `Software`, `Network`, `Security`, `Other`

---

## Fonctionnalités par rôle

### Administrateur
- Gestion des utilisateurs (ajout, liste, modification, suppression, recherche).
- Gestion globale des tickets (création, consultation, recherche, mise à jour, affectation, changement de statut).
- Gestion des techniciens et des équipements.
- Consultation du centre de priorité des incidents.
- Consultation des notifications.
- Statistiques et rapports.
- Historique d’activité.
- Sauvegarde et restauration des données.

### Technicien
- Visualisation des tickets assignés.
- Acceptation / prise en charge.
- Mise à jour du statut.
- Saisie du diagnostic et des actions de réparation.
- Résolution de ticket (avec description de résolution).
- Consultation de ses performances.

### Employé
- Création de ticket.
- Description du problème.
- Choix de la catégorie et de la priorité.
- Suivi de l’état du ticket.
- Ajout de commentaires / réouverture (selon le flux implémenté).

> Remarque : l’application est pilotée par menus console avec contrôle d’accès basé sur le rôle de l’utilisateur connecté.

---

## Architecture du projet

```text
project/
├── README.md
├── .gitignore
└── SmartDesk/
    ├── main.c                 # Point d’entrée, menus, boucle applicative
    ├── auth.c / auth.h         # Authentification (login/mot de passe)
    ├── users.c / users.h       # Gestion des utilisateurs
    ├── tickets.c / tickets.h   # Gestion des tickets (CRUD, tri, recherche)
    ├── technicians.c/.h        # Gestion des techniciens
    ├── equipment.c/.h          # Gestion du parc matériel
    ├── queue.c / queue.h       # File FIFO (demandes entrantes)
    ├── priority_queue.c/.h     # File de priorité (traitement des incidents)
    ├── stack.c / stack.h       # Pile LIFO (historique d’actions / undo)
    ├── notifications.c/.h      # Centre de notifications
    ├── statistics.c/.h         # Statistiques et rapports
    ├── file_manager.c/.h       # Lecture/écriture fichiers, sauvegarde/restauration
    ├── validation.c/.h         # Validation des entrées et conversions
    ├── utils.c / utils.h       # Types, constantes, utilitaires communs
    ├── Makefile                # Compilation
    ├── data/                   # Données runtime (générées)
    ├── reports/                # Rapports générés
    └── backups/                # Sauvegardes
```

---

## Structures de données utilisées

Le choix des structures de données est au cœur du projet :

| Structure | Implémentation | Rôle dans SmartDesk | Intérêt |
|---|---|---|---|
| Tableau dynamique | `malloc` / `realloc` / `free` | Stockage des utilisateurs, tickets, techniciens, équipements | Accès indexé simple, redimensionnement à l’exécution |
| Liste chaînée | `struct ... *next` | Notifications, commentaires, logs d’activité | Insertion/suppression flexible sans décalage mémoire |
| File (FIFO) | `Queue` (liste chaînée + `front/rear`) | File des demandes entrantes | Traite les arrivées dans l’ordre (First In, First Out) |
| File de priorité | `PriorityQueue` (liste chaînée triée) | Ordonnancement des tickets à traiter | Le ticket le plus urgent/ancien passe en premier |
| Pile (LIFO) | `Stack` (liste chaînée + `top`) | Historique des opérations (base pour annulation/undo) | Dernière action enregistrée récupérée en premier |

### Détails importants

- **File FIFO** (`queue.c`) : `enqueue` en fin de file, `dequeue` en tête.
- **File de priorité** (`priority_queue.c`) : insertion ordonnée selon la priorité puis l’ancienneté (ID/ticket plus ancien).
- **Pile** (`stack.c`) : chaque nœud conserve le type d’opération, l’ID du ticket et les anciennes/nouvelles valeurs.
- **Tableaux dynamiques** : permettent de charger un nombre inconnu d’enregistrements depuis les fichiers.

---

## Modules et responsabilités

| Module | Responsabilité principale |
|---|---|
| `main.c` | Initialisation, chargement des données, menus, navigation, orchestration |
| `auth.c/.h` | Vérification des identifiants (nom d’utilisateur / mot de passe) |
| `users.c/.h` | CRUD utilisateurs en mémoire |
| `tickets.c/.h` | Création, mise à jour, recherche, tri et affichage des tickets |
| `technicians.c/.h` | Gestion des techniciens et indicateurs de performance |
| `equipment.c/.h` | Gestion du parc matériel et association aux employés |
| `queue.c/.h` | Implémentation FIFO des demandes entrantes |
| `priority_queue.c/.h` | Implémentation de la file de priorité |
| `stack.c/.h` | Implémentation de la pile d’actions (undo/log) |
| `notifications.c/.h` | Création, consultation, marquage des notifications |
| `statistics.c/.h` | Calculs et affichage des statistiques / rapports |
| `file_manager.c/.h` | Sauvegarde/chargement binaire, backup/restore, gestion des dossiers |
| `validation.c/.h` | Validation des champs (username, mot de passe, intitulés, choix, etc.) |
| `utils.c/.h` | Types partagés (`User`, `Ticket`, enums…), helpers d’affichage/temps/conversion |

---

## Persistance des données

Les données sont sauvegardées dans des fichiers binaires (`.dat`) :

- `users.dat`
- `tickets.dat`
- `technicians.dat`
- `equipment.dat`
- `activity_logs.dat`
- `notifications.dat`

### Emplacement (Windows)

Par défaut, l’application utilise le dossier :

```text
%LOCALAPPDATA%\hermes\data
```

Exemple :

```text
C:\Users\<Utilisateur>\AppData\Local\hermes\data
```

> Les fichiers `.dat` sont des formats binaires internes au programme (non destinés à être édités manuellement).

---

## Outils et technologies

- **Langage** : C (standard C11)
- **Compilateur** : GCC (MinGW-w64 sous Windows, ou GCC/Linux)
- **Build** : `Makefile` (cible `smartdesk`)
- **Débogage** : option `-g` (compatible GDB)
- **Bibliothèques standard C** : `stdio.h`, `stdlib.h`, `string.h`, `time.h`, `ctype.h`, etc.
- **Système** : application console (CLI), portable en grande partie (avec chemins adaptés)
- **Contrôle de version** : Git / GitHub

---

## Compilation

### Option 1 — avec Make (Linux / MSYS2 / MinGW)

```bash
cd SmartDesk
make
```

Cibles utiles :

```bash
make          # compile
make clean    # nettoie les .o et l'exécutable
make run      # compile puis exécute
make debug    # compile avec -DDEBUG
```

### Option 2 — directement avec GCC (Windows PowerShell)

```powershell
cd SmartDesk
gcc -Wall -Wextra -std=c11 -g -I. -o smartdesk.exe main.c auth.c users.c tickets.c technicians.c equipment.c queue.c priority_queue.c stack.c notifications.c statistics.c file_manager.c validation.c utils.c -lm
```

---

## Exécution

### Windows

```powershell
cd SmartDesk
.\smartdesk.exe
```

### Linux / macOS

```bash
cd SmartDesk
./smartdesk
```

Au démarrage, l’application charge les données existantes (si présentes), puis affiche l’écran de connexion.

---

## Premier lancement (comptes)

Au **premier lancement**, aucun fichier utilisateur n’existe encore, donc la connexion échouera tant qu’aucun compte n’a été créé dans la base locale.

### Solution recommandée (test rapide) : créer un compte admin initial

Créez le dossier de données puis un fichier `users.dat` contenant un compte administrateur.  
Exemple PowerShell (Windows) :

```powershell
python -c "
import os, struct
d = os.path.join(os.environ['LOCALAPPDATA'], 'hermes', 'data')
os.makedirs(d, exist_ok=True)
users = [(1,'admin','admin123',3,1),(2,'tech1','tech123',2,1),(3,'emp1','emp123',1,1)]
with open(os.path.join(d,'users.dat'),'wb') as f:
    f.write(struct.pack('<i', len(users)))
    for uid,u,p,r,a in users:
        rec = struct.pack('<i',uid) + u.encode().ljust(50,b'\0') + p.encode().ljust(50,b'\0') + struct.pack('<ii',r,a)
        f.write(rec)
print('Comptes de test créés dans', d)
"
```

Comptes de test créés :

| Rôle | Utilisateur | Mot de passe |
|---|---|---|
| Administrateur | `admin` | `admin123` |
| Technicien | `tech1` | `tech123` |
| Employé | `emp1` | `emp123` |

> Les mots de passe sont stockés en clair dans cette version académique (voir limites).

---

## Captures d’écran (console)

Exemple de flux (console) :

- écran de connexion ;
- tableau de bord (rôle, statistiques rapides) ;
- menus : utilisateurs, tickets, priorité, notifications, statistiques, sauvegarde.

*(Vous pouvez ajouter ici des captures d’écran PNG/GIF dans le dépôt pour illustrer l’exécution.)*

---

## Limites connues

- **Mots de passe en clair** : acceptable pour un projet académique, à ne pas utiliser en production.
- **Format binaire dépendant de la structure** : les fichiers `.dat` dépendent de la taille/organisation des `struct` et de la plateforme/compilateur.
- **Validation et robustesse** perfectibles (certaines entrées et cas limites peuvent être améliorés).
- **Concurrence absente** : application mono-utilisateur, exécution locale.
- **Interface console** : pas d’interface graphique/web.

---

## Pistes d’amélioration

- Hachage des mots de passe (bcrypt/Argon2) et politique de sécurité.
- Stockage en format texte structuré (CSV/JSON) ou base de données (SQLite).
- Journalisation (audit log) plus complète et persistante.
- Tests automatisés (tests unitaires des modules queue/stack/priority queue).
- Internationalisation et meilleure ergonomie console.
- Gestion fine des permissions par action.
- Export de rapports (CSV/PDF).

---

## Contexte académique

Projet réalisé dans un cadre pédagogique (Programmation C) pour pratiquer :

- la décomposition modulaire (`.c/.h`) ;
- la manipulation de pointeurs et de la mémoire dynamique ;
- l’implémentation manuelle de structures de données classiques ;
- la gestion d’un cas d’usage métier réaliste (helpdesk IT) ;
- la persistance des données via fichiers.

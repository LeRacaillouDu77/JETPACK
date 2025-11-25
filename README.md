# Jetpack

Un jeu multijoueur de type Jetpack utilisant la bibliothèque SFML. Ce jeu vous permet de contrôler un personnage volant qui doit collecter des pièces tout en évitant les lasers.

## Table des matières

- [Installation](#installation)
- [Compilation](#compilation)
- [Lancement](#lancement)
- [Comment jouer](#comment-jouer)
- [Architecture du projet](#architecture-du-projet)
- [Documentation](#documentation)
- [Protocole de communication](#protocole-de-communication)

## Installation

### Prérequis

Pour compiler et exécuter ce projet, vous aurez besoin de :
- Un environnement Linux
- GCC avec support de C++17
- SFML 2.5 ou plus récent
- Make

### Installation de SFML

Sur Ubuntu/Debian :
```bash
sudo apt-get install libsfml-dev
```

Sur Fedora :
```bash
sudo dnf install SFML-devel
```

## Compilation

Pour compiler le projet, exécutez simplement :

```bash
make
```

Cela générera deux exécutables :
- `jetpack_server` : Le serveur du jeu
- `jetpack_client` : Le client du jeu

## Lancement

### Lancer le serveur

Pour lancer le serveur :

```bash
./jetpack_server <port> -m <map> [-d]
```

Exemple :
```bash
./jetpack_server 8080 -m Assets/Maps/map.txt
```

Options :
- `<port>` : Le port sur lequel le serveur écoutera
- `-m <map>` : Le chemin vers le fichier de carte
- `-d` (optionnel) : Mode debug pour afficher plus d'informations

### Lancer le client

Pour lancer le client :

```bash
./jetpack_client -p <port> -m <map> [-d]
```

Exemple :
```bash
./jetpack_client -p 8080 -m Assets/Maps/map.txt
```

Options :
- `-p <port>` : Le port du serveur
- `-m <map>` : Le chemin vers le même fichier de carte que le serveur
- `-d` (optionnel) : Mode debug pour afficher plus d'informations

## Comment jouer

1. Lancez le serveur en premier
2. Lancez au moins deux clients (joueurs)
3. Dans l'écran de menu, appuyez sur la barre d'espace pour indiquer que vous êtes prêt
4. Une fois que tous les joueurs sont prêts, le jeu commence
5. Contrôles en jeu :
   - **Barre d'espace** : Activer le jetpack pour voler vers le haut
   - **Relâcher la barre d'espace** : Tomber vers le bas
6. Objectif :
   - Collectez un maximum de pièces
   - Évitez les lasers colorés qui vous feront perdre

## Architecture du projet

Le projet est organisé en plusieurs dossiers principaux :

- **Assets/** : Contient les ressources du jeu (images, sons, cartes)
- **Client/** : Code source du client
- **Server/** : Code source du serveur
- **include/** : Fichiers d'en-tête partagés

## Documentation

Une documentation complète générée avec Doxygen est disponible [ici](file:///home/prevost/delivery_tek2/Jetpack/doc/html/index.html) après génération.

Pour générer la documentation, exécutez :

```bash
doxygen Doxyfile
```

La documentation sera générée dans le dossier `doc/`.

## Protocole de communication

Le jeu utilise un protocole de communication personnalisé basé sur des messages texte pour la communication entre le serveur et les clients. Ce protocole définit comment les informations sont échangées pour synchroniser l'état du jeu entre tous les joueurs.

Pour une documentation détaillée du protocole, consultez le fichier [doc/protocol.md](doc/protocol.md) qui décrit :
- Le format général des messages
- Les messages envoyés du serveur vers le client
- Les messages envoyés du client vers le serveur
- Une séquence typique de communication
- Les particularités techniques du protocole

Cette documentation est particulièrement utile si vous souhaitez comprendre le fonctionnement interne du jeu ou développer votre propre client compatible.

## Auteurs

- Yanis PREVOST
- Anthony COLOMBANI-GAILLEUR

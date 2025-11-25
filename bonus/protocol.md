# PROTOCOLE DE COMMUNICATION JETPACK

Auteur: Équipe Jetpack
Date: 17 Avril 2025

Ce document décrit le protocole de communication utilisé entre le serveur et les clients du jeu Jetpack. Le protocole est entièrement basé sur des échanges de messages en texte ASCII simple.

## FORMAT GÉNÉRAL

Tous les messages du protocole suivent un format texte simple avec la structure suivante :
- Chaque message commence par un identifiant de type (en majuscules) suivi par le contenu du message
- Les paramètres sont séparés par des deux-points ":"
- Chaque message se termine par un caractère de nouvelle ligne "\n"
- Le protocole est sensible à la casse (case sensitive) - les commandes doivent être écrites exactement comme spécifié

## MESSAGES DU SERVEUR VERS LE CLIENT

### 1. ID
Envoyé au client lors de sa connexion pour lui attribuer un identifiant unique.
```
ID:<id_client>\n
```
Exemple : `ID:5\n`

### 2. PLAYER_LEFT
Signale qu'un joueur a quitté la partie.
```
PLAYER_LEFT:<id_joueur>\n
```
Exemple : `PLAYER_LEFT:6\n`

### 3. POS_PLAYER
Envoie la position en Y d'un joueur.
```
POS_PLAYER<id_joueur>:<position_y>\n
```
Exemple : `POS_PLAYER5:350.5\n`

### 4. ELEMENT
Envoi d'informations sur un élément du jeu (pièce, laser, etc.).
```
ELEMENT:<id_element>:<type>:<position_x>:<position_y>:<actif>\n
```
- `type`: caractère représentant le type d'élément
  - 'c': pièce
  - 'e', 'b', 'o', 'p': différents types de lasers
  - 'x', 'y': éléments de connexion des lasers
- `actif`: 1 si l'élément est actif, 0 sinon

Exemple : `ELEMENT:42:c:1500:300:1\n` (pièce active)

### 5. BG_POS
Indique la position actuelle du fond défilant.
```
BG_POS:<position>\n
```
Exemple : `BG_POS:1280\n`

### 6. ALL_READY
Indique que tous les joueurs sont prêts et que la partie va commencer.
```
ALL_READY:TRUE\n
```

### 7. PLAYER_DEAD
Indique qu'un joueur est mort.
```
PLAYER_DEAD:<id_joueur>\n
```
Exemple : `PLAYER_DEAD:5\n`

### 8. PLAYER_COIN
Indique le score d'un joueur après une collecte de pièce.
```
PLAYER_COIN:<id_joueur>:<score>\n
```
Exemple : `PLAYER_COIN:5:10\n`

### 9. GAME_RESET
Indique que le jeu a été réinitialisé.
```
GAME_RESET:TRUE\n
```

## MESSAGES DU CLIENT VERS LE SERVEUR

### 1. INPUT
Envoie l'entrée utilisateur pour contrôler le jetpack.
```
INPUT:<action>\n
```
- `Z`: Activer le jetpack (monter)
- `S`: Désactiver le jetpack (tomber)

Exemple : `INPUT:Z\n` (le joueur monte)

### 2. READY_PLAYER
Indique que le joueur est prêt à jouer.
```
READY_PLAYER:<id_joueur>\n
```
Exemple : `READY_PLAYER:5\n`

### 3. NOT_READY_PLAYER
Indique que le joueur n'est plus prêt à jouer.
```
NOT_READY_PLAYER:<id_joueur>\n
```
Exemple : `NOT_READY_PLAYER:5\n`

## SÉQUENCE DE COMMUNICATION DÉTAILLÉE

La communication entre le client et le serveur se déroule dans l'ordre suivant:

### Phase d'initialisation
1. Connexion client-serveur via socket TCP
2. Serveur envoie `ID: <id>` au client pour l'identifier (notez l'espace après les deux-points)
3. Client attend dans le menu principal
4. Quand le joueur appuie sur la barre d'espace, le client envoie `READY_PLAYER:<id>` au serveur
5. Le serveur attend qu'au moins 2 joueurs soient prêts
6. Quand tous les joueurs nécessaires sont prêts, le serveur envoie `ALL_READY:TRUE` à tous les clients

### Phase de jeu
7. Le jeu commence avec des échanges continus et simultanés:
   - Le serveur envoie périodiquement à tous les clients:
     - Position de chaque joueur (`POS_PLAYER<id>:<y>`)
     - Position des éléments du jeu (`ELEMENT:<id>:<type>:<x>:<y>:<actif>`)
     - Position du fond défilant (`BG_POS:<position>`)
     - Scores des joueurs après collecte de pièces (`PLAYER_COIN:<id>:<score>`)
   - Le client envoie en temps réel ses commandes au serveur:
     - Contrôles du jetpack (`INPUT:Z` pour monter, `INPUT:S` pour tomber)

### Événements spéciaux
8. En cas de collision avec un obstacle, le serveur envoie `PLAYER_DEAD:<id>` pour signaler la mort d'un joueur
9. En cas de déconnexion d'un joueur, le serveur envoie `PLAYER_LEFT:<id>` aux autres clients
10. Lorsqu'une partie se termine, le serveur envoie `GAME_RESET:TRUE` pour réinitialiser l'état du jeu

## PARTICULARITÉS TECHNIQUES

- Le message `ID` utilise un espace après les deux-points (`ID: <id>\n`) contrairement aux autres messages
- Les messages sont transmis en texte ASCII brut (non binaires) via des sockets TCP
- Les identifiants de commandes sont TOUJOURS en MAJUSCULES (case sensitive)
- Les joueurs sont identifiés par leur descripteur de socket
- Pour être considérés comme "prêts", les joueurs doivent appuyer sur la barre d'espace dans le menu
- Un minimum de 2 joueurs est nécessaire pour démarrer une partie
- Chaque message est terminé par un caractère de nouvelle ligne "\n" pour permettre le traitement des messages en continu
- Les valeurs numériques sont transmises sous forme de chaînes de caractères (ex: "5", "350.5")
- L'analyse des messages côté client et serveur doit respecter strictement le format définie

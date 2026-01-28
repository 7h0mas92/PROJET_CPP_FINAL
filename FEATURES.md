# 📋 Documentation Complète - Snake Game

## Résumé Exécutif

Ce projet est un **jeu Snake entièrement fonctionnel** développé en C++17 avec SFML 3. Il est **100% codé** et prêt à jouer.

## 🎮 Comment Jouer

### Lancer le jeu

```bash
./monjeu
```

### Menu Principal

- Affiche le titre "SNAKE GAME" avec les instructions
- Appuyez sur **ENTRÉE** pour commencer une partie

### Pendant le jeu

- **Flèches (↑↓←→)** : Diriger le serpent
- **WASD** : Alternative pour se déplacer
- **ESPACE** : Mettre en pause / Reprendre
- **ÉCHAP** : Quitter le jeu

### Mécaniques

1. Le serpent se déplace continuellement
2. Mangez la **nourriture rouge (🔴)** pour grandir
3. **+10 points** par nourriture mangée
4. Le jeu se termine si vous **vous heurtez vous-même**
5. Le serpent peut **traverser les bords** (wrapping)

### Écran de Fin

- Affiche votre score et le meilleur score
- Appuyez sur **ENTRÉE** pour revenir au menu

## 🏗️ Architecture du Code

### Structure Modulaire

#### `Snake.hpp` / `Snake.cpp`

**Responsabilités:**

- Gestion de la liste des segments (tête + corps)
- Système de direction avec prévention de retournement sur soi
- Mise à jour de la position
- Vérification des collisions avec soi-même
- Rendu graphique (tête verte, corps vert clair)

**Propriétés:**

- `segments`: `std::deque<SnakeSegment>` pour accès O(1) aux deux extrémités
- `dirX, dirY`: Direction actuelle
- `nextDirX, nextDirY`: Direction en attente (buffering d'entrée)
- `moveCounter`: Contrôle de vitesse du serpent

**Méthodes principales:**

- `update()`: Mise à jour du serpent chaque frame
- `draw()`: Rendu avec SFML
- `changeDirection()`: Change la direction (avec validation)
- `reset()`: Réinitialise pour une nouvelle partie

#### `Food.hpp` / `Food.cpp`

**Responsabilités:**

- Génération aléatoire de nourriture
- Vérification qu'elle n'apparaît pas sur le serpent
- Détection de collision avec la tête du serpent

**Propriétés:**

- `x, y`: Position sur la grille
- `gridWidth, gridHeight`: Dimensions du plateau

**Méthodes principales:**

- `spawn()`: Génère une nouvelle position aléatoire
- `draw()`: Rendu en rouge
- `isEatenBy()`: Vérifie collision avec la tête

#### `SnakeGame.hpp` / `SnakeGame.cpp`

**Responsabilités:**

- Boucle de jeu principale
- Gestion des états (Menu, Jeu, Pause, Game Over)
- Gestion des entrées clavier
- Logique de collision et scoring
- Rendu de l'interface

**Propriétés:**

- `window`: Fenêtre SFML
- `snake`: Instance du serpent
- `food`: Instance de la nourriture
- `state`: État actuel du jeu
- `score`: Score actuel
- `highScore`: Meilleur score de la session
- `font`: Font SFML pour l'affichage du texte

**Constantes:**

```cpp
WINDOW_WIDTH = 1280 pixels
WINDOW_HEIGHT = 720 pixels
GRID_WIDTH = 64 cellules
GRID_HEIGHT = 36 cellules
CELL_SIZE = 20 pixels par cellule
```

**Méthodes principales:**

- `run()`: Boucle principale du jeu
- `handleInput()`: Traitement des événements clavier
- `update()`: Logique du jeu (collisions, scoring)
- `draw()`: Rendu complet (grille, entités, texte)
- `loadFont()`: Chargement des fonts système

#### `GameState.hpp`

**Énumération des états:**

```cpp
enum class GameState {
    MENU,         // Menu principal
    PLAYING,      // Jeu en cours
    PAUSED,       // Pause
    GAME_OVER,    // Fin de partie
    QUIT          // Quitter
};
```

#### `main.cpp`

**Point d'entrée simple:**

- Crée une instance de `SnakeGame`
- Appelle `run()` pour démarrer la boucle de jeu

## 🔧 Détails Techniques

### Compilateur et Standards

- **C++17** avec toutes les extensions modernes
- **Compilateur**: g++ ou clang
- **Optimization flags**: `-Wall -Wextra -std=c++17`

### SFML 3.x (Dernière Version)

**Utilisation:**

- `sf::RenderWindow`: Fenêtre de rendu
- `sf::RectangleShape`: Formes pour serpent et nourriture
- `sf::VertexArray`: Grille
- `sf::Text`: Affichage du texte
- `sf::Font`: Gestion des fontes
- `sf::Event`: Gestion des événements
- `sf::Color`: Gestion des couleurs

**Particularités de SFML 3:**

- API révisée avec `openFromFile()` au lieu de `loadFromFile()`
- Constructeurs de `Text` nécessitant une `Font`
- Types d'énumération avec `sf::PrimitiveType::`

### Structures de Données

- **`std::deque<SnakeSegment>`**: Optimisée pour l'ajout/suppression aux deux extrémités
- **RNG**: `std::mt19937` avec `std::uniform_int_distribution`

## 📊 Détails du Gameplay

### Système de Score

- Base: +10 points par nourriture
- Meilleur score: Suivi pendant la session

### Vitesse du Serpent

- Contrôlée par `MOVE_DELAY = 5` frames
- À 60 FPS: ~12 déplacements par seconde

### Difficulté

- Croît naturellement avec la longueur
- Pas de changement de vitesse programmatique

## 🎨 Interface Graphique

### Couleurs

- **Fond**: Noir (RGB 0,0,0)
- **Grille**: Gris foncé (RGB 50,50,50)
- **Tête**: Vert vif (RGB 0,255,0)
- **Corps**: Vert moyen (RGB 0,200,0)
- **Nourriture**: Rouge (RGB 255,0,0)
- **Menu/Score**: Blanc et Jaune

### Résolution

- 1280x720 pixels (16:9)
- Grille 64x36 cellules
- Cellules de 20 pixels

## 💾 Compilation et Linking

### Makefile Automatisé

- **Détection OS**: macOS, Windows (MinGW), Linux
- **Linking statique**: Aucune dépendance externe au runtime
- **Bibliothèques SFML utilisées**:
  - libsfml-graphics
  - libsfml-window
  - libsfml-audio
  - libsfml-system
  - libsfml-network

### Dépendances Transversales

- OpenGL
- Freetype (police)
- FLAC, Vorbis, Ogg (audio)

## 🐛 Gestion des Erreurs

- **Font non trouvée**: Avertissement mais le jeu continue (sans texte)
- **Collision avec soi-même**: Game Over immédiat
- **Fermeture de fenêtre**: Sortie propre

## 📈 Performances

- **FPS**: Limité à 60 (vsync efficace)
- **Mémoire**: Très faible (déque + quelques variables)
- **CPU**: Minimal (pas d'animation gourmande)

## 🔄 Boucle de Jeu

```
while (jeu actif):
    1. Traiter les entrées clavier
    2. Mettre à jour la logique du jeu
    3. Vérifier les collisions
    4. Calculer le score
    5. Rendu complet
    6. Affichage (60 FPS)
```

## 📝 Fichiers Générés à la Compilation

```
monjeu (3.3 MB)     # Exécutable final
src/main.o          # Objets compilés
src/Snake.o
src/Food.o
src/SnakeGame.o
```

## ✅ Checklist de Complétude

- [x] Gameplay Snake complet
- [x] Menu de démarrage
- [x] Pause/Reprise
- [x] Écran Game Over
- [x] Système de score
- [x] Meilleur score
- [x] Grille visuelle
- [x] Contrôles clavier (flèches + WASD)
- [x] Rendu SFML moderne
- [x] Architecture modulaire
- [x] Code commenté
- [x] Makefile cross-platform
- [x] Linking statique SFML

---

**Développement**: Janvier 2026  
**Version**: 1.0 Complète  
**Status**: ✅ Prêt pour jouer

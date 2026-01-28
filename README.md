# 🐍 Snake Game - C++ avec SFML

Un jeu Snake classique et complet développé en **C++17** avec **SFML 3** (dernière version).

## Fonctionnalités

✅ **Gameplay complet du Snake**

- Mouvements fluides et réactifs
- Collision avec soi-même détectée
- Nourriture aléatoire
- Score en temps réel
- Meilleur score persistant dans la session

✅ **Interface utilisateur**

- Menu de démarrage
- Écran de jeu avec grille visuelle
- Pause/reprendre le jeu
- Écran de fin de partie

✅ **Contrôles**

- **Flèches directionnelles** : Déplacer le serpent
- **WASD** : Alternative pour se déplacer
- **ESPACE** : Pause/reprendre
- **ENTRÉE** : Démarrer une partie ou revenir au menu
- **ÉCHAP** : Quitter le jeu

## Installation et Compilation

### Prérequis

- **Compilateur C++17** (g++, clang)
- **SFML 3.x** (statiquement lié)
- **Make**

### Compilation

```bash
cd /Users/hello/Desktop/Decode/Cours_WEB_DEV_2A/C++/sfml_test
make clean
make
```

### Exécution

```bash
./monjeu
```

## Architecture du Projet

```
sfml_test/
├── include/
│   ├── Snake.hpp          # Classe du serpent
│   ├── Food.hpp           # Classe de la nourriture
│   ├── SnakeGame.hpp      # Contrôleur principal du jeu
│   ├── GameState.hpp      # Énumération des états du jeu
│   └── SFML/              # Headers SFML 3.x
├── src/
│   ├── main.cpp           # Point d'entrée
│   ├── Snake.cpp          # Implémentation du serpent
│   ├── Food.cpp           # Implémentation de la nourriture
│   └── SnakeGame.cpp      # Boucle de jeu et gestion
├── lib/                   # Bibliothèques SFML statiques
│   ├── macOS/
│   └── Windows/
└── Makefile               # Configuration de compilation
```

## Détails Techniques

### Technologies utilisées

- **C++17** : Langage moderne avec support des structured bindings
- **SFML 3.x** : Bibliothèque graphique avec API modernisée
- **Statique linking** : Pas de dépendances externes au runtime

### Classe Snake

- Gestion d'une deque de segments
- Système de direction pour éviter les inversions
- Vérification de collisions avec soi-même
- Wrapping des bords (le serpent peut traverser)

### Classe Food

- Génération aléatoire de position
- Vérification que la nourriture n'apparaît pas sur le serpent
- Détection de collision avec la tête

### Classe SnakeGame

- Boucle de jeu principale (60 FPS)
- Gestion des états (Menu, Jeu, Pause, Game Over)
- Système de score et meilleur score
- Rendu avec grille

## Gameplay

1. **Menu** : Appuyez sur ENTRÉE pour commencer
2. **Jeu** : Mangez la nourriture rouge pour grandir
3. **Score** : +10 points par nourriture mangée
4. **Pause** : Appuyez sur ESPACE pour mettre en pause
5. **Fin** : La partie se termine si vous vous heurtez vous-même
6. **Recommencer** : Appuyez sur ENTRÉE sur l'écran de fin

## Optimisations

- **FPS limité à 60** pour une fluidité constante
- **Délai de mouvement** du serpent pour une jouabilité équilibrée
- **Rendu optimisé** avec grille vectorielle
- **Allocation mémoire minimaliste** avec deque

## Fichiers de Configuration

### Makefile

- Détection automatique de l'OS (macOS/Windows/Linux)
- Linking statique de SFML
- Flags de compilation modernes (-Wall -Wextra -std=c++17)

### Variables du jeu (SnakeGame.hpp)

```cpp
static constexpr int WINDOW_WIDTH = 1280;    // Largeur de fenêtre
static constexpr int WINDOW_HEIGHT = 720;    // Hauteur de fenêtre
static constexpr int GRID_WIDTH = 64;        // Cellules horizontales
static constexpr int GRID_HEIGHT = 36;       // Cellules verticales
static constexpr int CELL_SIZE = 20;         // Pixels par cellule
```

## Notes de Développement

- La vitesse du serpent est contrôlée par `MOVE_DELAY` dans Snake.hpp
- Les couleurs peuvent être modifiées dans les fonctions `draw()`
- Font automatiquement chargée depuis les dossiers système
- Gestion complète des événements clavier SFML 3

## Compatibilité

✅ **macOS** (Apple Silicon et Intel)
✅ **Windows** (MinGW)
✅ **Linux** (g++)

## Améliorations Futures

- [ ] Niveaux de difficulté
- [ ] Power-ups
- [ ] Multiplicateurs de score
- [ ] Sauvegarde persistante du meilleur score
- [ ] Sons et musique
- [ ] Statistiques détaillées

## Licence

Libre d'utilisation à des fins éducatives.

---

**Bon jeu ! 🎮**

## Explication du Makefile

### Variables de Configuration

```make
NAME = monjeu

CC = g++
CFLAGS = -Wall -Wextra -std=c++17
INC = -I./include

SRC = src/main.cpp src/Character.cpp src/Game.cpp
OBJ = $(SRC:.cpp=.o)
```

- `NAME`: Le nom de l'exécutable final (`monjeu`)
- `CC`: Le compilateur utilisé (`g++`)
- `CFLAGS`: Les flags de compilation (warnings et standard C++17)
- `INC`: Le chemin vers les fichiers d'en-tête (`./include`)
- `SRC`: La liste des fichiers source à compiler
- `OBJ`: Les fichiers objets générés à partir des fichiers source (transformation automatique de `.cpp` en `.o`)

### Règles de Compilation

```make
all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(CFLAGS) $(INC)

%.o: %.cpp
	$(CC) -c $< -o $@ $(CFLAGS) $(INC)
```

- `all`: La règle par défaut, qui dépend de `$(NAME)`
- `$(NAME)`: Cette règle crée l'exécutable final en liant tous les fichiers objets
- `%.o: %.cpp`: Une règle de pattern qui indique comment compiler chaque fichier `.cpp` en fichier `.o`
  - `$<`: Le nom du fichier source (la dépendance)
  - `$@`: Le nom du fichier cible (le fichier objet)

### Règles de Nettoyage

```make
clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
```

- `clean`: Supprime les fichiers objets
- `fclean`: Supprime les fichiers objets et l'exécutable
- `re`: Effectue un nettoyage complet puis recompile tout

### Règles Spéciales

```make
.PHONY: all clean fclean re
```

- `.PHONY`: Indique que ces règles ne correspondent pas à des fichiers réels, mais à des actions à effectuer

## Comment Utiliser ce Makefile

### Prérequis

- **Linux/macOS**: Make est généralement préinstallé
- **Windows**: Vous devrez installer MSYS2 pour avoir accès à Make et aux outils de compilation
  - Téléchargez et installez MSYS2 depuis [https://www.msys2.org/](https://www.msys2.org/)
  - Ouvrez le terminal MSYS2 et exécutez: `pacman -S mingw-w64-x86_64-gcc make cmake ninja`
  - Ajoutez le chemin MSYS2 à votre PATH système pour utiliser les commandes depuis le terminal Windows

### Commandes

1. Pour compiler le projet: `make` ou `make all`
2. Pour nettoyer les fichiers objets: `make clean`
3. Pour nettoyer tous les fichiers générés: `make fclean`
4. Pour recompiler entièrement le projet: `make re`

## Compilation Multi-Plateforme

Ce Makefile supporte automatiquement macOS, Linux et Windows. Il détecte le système d'exploitation et utilise les bonnes bibliothèques.

### Structure des Bibliothèques

Les bibliothèques statiques SFML doivent être organisées comme suit:

```
lib/
├── macOS/          # Bibliothèques pour macOS (.a)
│   ├── libsfml-system.a
│   ├── libsfml-window.a
│   ├── libsfml-graphics.a
│   ├── libsfml-audio.a
│   ├── libsfml-network.a
│   └── ... (dépendances)
└── Windows/        # Bibliothèques pour Windows (.a avec MinGW)
    ├── libsfml-system.a
    ├── libsfml-window.a
    ├── libsfml-graphics.a
    ├── libsfml-audio.a
    ├── libsfml-network.a
    └── ... (dépendances)

```

### Obtenir les Bibliothèques SFML pour Windows

Les bibliothèques statiques SFML pour Windows sont déjà incluses dans le projet dans le dossier `lib/Windows/`. Si vous devez les obtenir ou les mettre à jour:

1. **Télécharger SFML 3.0.2** depuis [https://www.sfml-dev.org/download.php](https://www.sfml-dev.org/download.php)

2. **Installer les dépendances** (dans MSYS2):

   ```bash
   pacman -S mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja
   ```

3. **Compiler SFML en mode statique**:

   ```bash
   cd /chemin/vers/SFML-3.0.2
   cmake -S . -B build-static \
         -G Ninja \
         -DCMAKE_BUILD_TYPE=Release \
         -DBUILD_SHARED_LIBS=OFF \
         -DSFML_BUILD_EXAMPLES=OFF \
         -DSFML_BUILD_TEST_SUITE=OFF

   cmake --build build-static
   ```

4. **Copier les bibliothèques** dans `lib/Windows/`:

   ```bash
   mkdir -p /chemin/vers/sample-sfml-project/lib/Windows
   cp build-static/lib/*.a /chemin/vers/sample-sfml-project/lib/Windows/
   ```

5. **Vérifier que les bibliothèques sont présentes**:
   ```bash
   ls lib/Windows/
   # Devrait afficher: libsfml-*.a et les dépendances
   ```

### Obtenir les Bibliothèques SFML pour macOS

Les bibliothèques macOS sont déjà dans `lib/macOS/`. Elles ont été compilées avec:

```bash
cmake -S . -B build-static -G Ninja \
      -DCMAKE_BUILD_TYPE=Release \
      -DBUILD_SHARED_LIBS=OFF \
      -DSFML_BUILD_EXAMPLES=OFF \
      -DSFML_BUILD_TEST_SUITE=OFF
cmake --build build-static
```

Si vous devez les recompiler, suivez les mêmes étapes que pour Windows en adaptant les chemins.

## Comprendre le Processus de Compilation

1. Lorsque vous exécutez `make`, la règle `all` est appelée
2. `all` dépend de `$(NAME)` (l'exécutable final)
3. Pour créer `$(NAME)`, make vérifie si tous les fichiers objets `$(OBJ)` existent
4. Pour chaque fichier `.cpp` qui n'a pas de fichier `.o` correspondant ou qui a été modifié, la règle `%.o: %.cpp` est appliquée
5. Une fois tous les fichiers objets créés, ils sont liés ensemble pour former l'exécutable final

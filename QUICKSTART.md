# 🚀 Quick Start - Snake Game

## ⚡ Démarrage Rapide (30 secondes)

### 1. Compiler

```bash
make clean && make
```

### 2. Jouer

```bash
./monjeu
```

### 3. Contrôles

```
ENTRÉE      → Démarrer le jeu
↑ ↓ ← →     → Diriger le serpent
WASD        → Alternative (aussi valide)
ESPACE      → Pause/Reprendre
ÉCHAP       → Quitter
```

---

## 📖 Fichiers Important

| Fichier           | Description              |
| ----------------- | ------------------------ |
| **main.cpp**      | Point d'entrée           |
| **Snake.cpp**     | Logique du serpent       |
| **Food.cpp**      | Logique de la nourriture |
| **SnakeGame.cpp** | Boucle de jeu            |
| **README.md**     | Documentation complète   |
| **FEATURES.md**   | Détails techniques       |
| **CHANGELOG.md**  | Résumé des modifications |

---

## 🎮 Règles du Jeu

1. **Objectif**: Manger la nourriture rouge pour grandir
2. **Score**: +10 points par nourriture
3. **Fin**: Collision avec soi-même
4. **Bonus**: Le serpent passe à travers les bords

---

## 🔧 Dépannage

### "Font not found"

- ✅ Normalement: Le jeu fonctionne sans problème (juste sans texte)
- ❓ Si besoin absolument du texte: Installer Arial Unicode sur macOS

### Le jeu ne compile pas

```bash
# Nettoyage complet
make clean
make re
```

### Le jeu crash au démarrage

- Vérifier que SFML est correctement lié (voir Makefile)

---

## 📊 Infos Système

**Version SFML**: 3.x  
**Standard C++**: C++17  
**Compilateur**: g++ ou clang  
**Taille exécutable**: ~3.3 MB (linking statique)

---

## 💡 Astuces

- **Vitesse**: Le serpent bouge à ~12 cellules/seconde
- **Spawn**: La nourriture n'apparaît jamais sur le serpent
- **Meilleur score**: Reste affiché pendant toute la session

---

**Bon jeu ! 🎮🐍**

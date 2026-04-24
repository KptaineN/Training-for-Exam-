# LIFE - Game of Life en C

Implémentation du **Jeu de la Vie (Conway's Game of Life)** en C.

Le programme :

- lit une grille vide de taille configurable ;
- permet de dessiner l'état initial via une suite de touches envoyées sur l'entrée standard ;
- simule un nombre d'itérations donné ;
- affiche la grille finale dans le terminal.

## Sommaire

- [A propos](#a-propos)
- [Fonctionnalites](#fonctionnalites)
- [Technologies](#technologies)
- [Installation](#installation)
- [Utilisation](#utilisation)
- [Regles du jeu](#regles-du-jeu)
- [Structure du projet](#structure-du-projet)
- [Exemples](#exemples)
- [Limites actuelles](#limites-actuelles)

## A propos

Ce projet est un exercice autour :

- des tableaux 2D en C ;
- de la lecture caractere par caractere avec `read` ;
- de la simulation d'un automate cellulaire.

Le binaire attend trois arguments :

1. la hauteur de la grille ;
2. la largeur de la grille ;
3. le nombre d'iterations.

Ensuite, il lit une sequence de touches (`w`, `a`, `s`, `d`, `x`) depuis stdin pour definir les cellules vivantes au depart.

## Fonctionnalites

- Grille de taille dynamique (hauteur x largeur).
- Deplacement d'un curseur avec :
  - `w` (haut), `a` (gauche), `s` (bas), `d` (droite).
- Activation/desactivation du stylo avec `x`.
- Dessin des cellules vivantes tant que le stylo est actif.
- Simulation du Game of Life sur N iterations.
- Affichage final en ASCII (`0` pour vivante, espace pour morte).

## Technologies

- Langage : C
- Bibliotheques standard : `stdio.h`, `stdlib.h`, `unistd.h`
- Compilation conseillee : `cc` / `gcc` avec warnings

## Installation

Depuis le dossier du projet :

```bash
cc -Wall -Wextra -Werror gameOflife.c -o life
```

## Utilisation

Syntaxe :

```bash
./life <hauteur> <largeur> <iterations>
```

Le programme lit ensuite les commandes de dessin depuis l'entree standard.

Touches disponibles :

- `w` : monter
- `a` : aller a gauche
- `s` : descendre
- `d` : aller a droite
- `x` : basculer le stylo (ON/OFF)

Remarque :

- position initiale du curseur : `(0, 0)`
- stylo initial : OFF

## Regles du jeu

Chaque cellule observe ses 8 voisines.

- Une cellule vivante survit si elle a 2 ou 3 voisines vivantes.
- Une cellule morte devient vivante si elle a exactement 3 voisines vivantes.
- Dans les autres cas, la cellule est morte au tour suivant.

## Structure du projet

```text
.
├── gameOflife.c   # code source principal
├── life           # binaire compile (si present)
└── info.gpt       # notes explicatives
```

## Exemples

Compilation puis execution :

```bash
cc -Wall -Wextra -Werror gameOflife.c -o life
echo "xxdss" | ./life 5 5 3
```

Exemple de sequence de dessin :

- `x` : active le stylo et dessine en (0,0)
- `d` : va a droite et dessine
- `s` : descend et dessine
- etc.

## Limites actuelles

- Affichage uniquement de l'etat final (pas d'animation intermediaire).
- Interaction en flux texte (pas d'interface graphique).
- Format de sortie minimaliste (ASCII).

---

Si tu veux, je peux aussi te faire une version README plus "projet ecole 42" (plus courte, ultra orientee evaluation) ou une version plus complete avec section tests/CI.
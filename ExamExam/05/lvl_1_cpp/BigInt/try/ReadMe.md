Voici ta fiche mémo pour **l’exo bigint**, basée sur le sujet et sur ton code. Le sujet demande une classe de grand entier non signé, stockée en précision arbitraire, avec **addition**, **comparaison**, **digit shift** (`<<`, `>>`) et **affichage sans zéros non significatifs**. 
Ton implémentation stocke le nombre dans une `std::string max_value`, ce qui colle bien à cette idée. 

---

# 1) Mémo ultra-court à mémoriser

## Idée générale

Un `Bigint` ne stocke pas un vrai entier machine comme `int` ou `long`.
Il stocke **les chiffres du nombre dans une string**.
Exemple :

* `42` est stocké comme `"42"`
* `1337` est stocké comme `"1337"`

Donc :

* on peut stocker des nombres **très grands**
* on ne dépend pas de la taille limite d’un type classique
  Le sujet demande exactement ce principe de précision arbitraire. 

## Ce que doit savoir faire la classe

À retenir par cœur :

* **construire** un bigint
* **afficher** un bigint
* **additionner** deux bigint
* **comparer** deux bigint
* **décaler les chiffres** à gauche et à droite
* **incrémenter** (`++`)
* **faire `+=`, `<<=`, `>>=`**

Tout ça est bien présent dans ton `.hpp` et ton `.cpp`. 

---

# 2) Mémo mental pour expliquer l’exo à l’oral

Tu peux dire ça :

> “Le but de l’exercice est de recréer un entier non signé de taille arbitraire.
> Comme un type classique ne peut pas dépasser une certaine limite, on stocke le nombre sous forme de chaîne de caractères.
> Ensuite, on réimplémente les opérations importantes manuellement : addition chiffre par chiffre, comparaison par taille puis lexicographique, et décalage décimal en ajoutant ou retirant des chiffres.”

Ça résume très bien le sujet. 

---

# 3) Comment mémoriser la logique du code

## A. Stockage

Le cœur de la classe :

```cpp
std::string max_value;
```

Donc la règle mentale :

**“Mon bigint = une string de chiffres.”** 

---

## B. Nettoyage

Deux fonctions protègent l’état interne :

* `trim()` enlève les zéros en tête
* `check_digit()` vérifie que la string ne contient que des chiffres
  Si ce n’est pas valide, tu remets `"0"`. 

Mémo :

**trim = enlève les faux zéros**
**check_digit = refuse les caractères invalides**

---

## C. Addition

Tu additionnes **de droite à gauche**, comme à la main :

* tu pars du dernier chiffre
* tu additionnes `digit1 + digit2 + carry`
* tu gardes `sum % 10`
* tu reportes `sum / 10`
* à la fin tu `reverse`

C’est exactement ce que fait ton `operator+`. 

Mémo :

**addition bigint = addition colonne par colonne**

Exemple :
`42 + 21`

* 2 + 1 = 3
* 4 + 2 = 6
  => `63`

---

## D. Comparaison

Pour comparer deux grands nombres positifs :

1. on compare d’abord la **taille**
2. si même taille, on compare la **string**

Exemple :

* `"999"` < `"1000"` car taille 3 < taille 4
* `"5348"` > `"42"` car taille 4 > taille 2

C’est la logique de `compare_str`. 

Mémo :

**plus de chiffres = plus grand nombre**

---

## E. Shift décimal

Ici `<<` et `>>` ne sont pas des bitshifts.
Le sujet demande un **digitshift en base 10**. 

Donc :

* `42 << 3` → `"42"` + `"000"` = `42000`
* `1337 >> 2` → on enlève 2 chiffres à droite = `13`

C’est exactement ce que fait ton code :

* `<<` : `append(k, '0')`
* `>>` : `erase(size - k)` 

Mémo :

**<< ajoute des zéros**
**>> coupe des chiffres à droite**

---

## F. Incrémentation

`++b` :

* ajoute 1
* renvoie l’objet modifié

`b++` :

* garde une copie ancienne
* ajoute 1
* renvoie l’ancienne valeur

Ton code suit bien cette logique. 

Mémo :

**pré-incrément = modifie puis renvoie**
**post-incrément = copie, modifie, renvoie l’ancienne**

---

# 4) Tableau des fonctions de TA classe

| Fonction                         | Rôle                                        | À retenir                                   |
| -------------------------------- | ------------------------------------------- | ------------------------------------------- |
| `Bigint()`                       | met la valeur à `"0"`                       | constructeur par défaut                     |
| `Bigint(unsigned int nb)`        | transforme un entier en string              | permet `Bigint a(42)`                       |
| `Bigint(const std::string &num)` | construit depuis une string                 | utile pour créer depuis un résultat calculé |
| `Bigint(const Bigint &copy)`     | copie un autre objet                        | copy constructor                            |
| `~Bigint()`                      | destructeur                                 | ici rien de spécial                         |
| `get_value() const`              | renvoie la string interne                   | accès lecture                               |
| `trim()`                         | supprime les zéros non significatifs devant | garantit un affichage propre                |
| `check_digit()`                  | vérifie que chaque caractère est un chiffre | protège l’objet                             |
| `operator=`                      | copie la valeur d’un autre bigint           | affectation                                 |
| `operator+=`                     | fait `*this = *this + other`                | réutilise `operator+`                       |
| `operator++()`                   | pré-incrément                               | ajoute 1 puis renvoie                       |
| `operator++(int)`                | post-incrément                              | renvoie l’ancienne valeur                   |
| `operator<<=`                    | décale puis modifie l’objet                 | version en place                            |
| `operator>>=`                    | décale puis modifie l’objet                 | version en place                            |

Ces fonctions apparaissent dans ton header et sont définies dans le `.cpp`. 

---

# 5) Tableau des opérateurs non-membres

| Opérateur / fonction           | Rôle                                | Logique                               |
| ------------------------------ | ----------------------------------- | ------------------------------------- |
| `operator<< (ostream, Bigint)` | affiche la valeur                   | envoie `get_value()` dans le flux     |
| `operator+`                    | additionne deux bigint              | addition manuelle chiffre par chiffre |
| `operator==`                   | égalité                             | compare les strings                   |
| `operator!=`                   | différence                          | inverse de `==`                       |
| `operator<`                    | plus petit                          | passe par la comparaison              |
| `operator<=`                   | plus petit ou égal                  | idem                                  |
| `operator>`                    | plus grand                          | idem                                  |
| `operator>=`                   | plus grand ou égal                  | idem                                  |
| `operator<<(Bigint, int)`      | shift gauche décimal                | ajoute des zéros                      |
| `operator>>(Bigint, int)`      | shift droite décimal                | retire des chiffres                   |
| `operator<<(Bigint, Bigint)`   | shift avec un bigint comme décalage | convertit le bigint en int limité     |
| `operator>>(Bigint, Bigint)`   | idem à droite                       | convertit puis décale                 |

Tout ça est utilisé par ton `main` de test.

---

# 6) Tableau des fonctions/librairies C++ utilisées

| Élément C++                  | Où                          | À quoi ça sert                         |
| ---------------------------- | --------------------------- | -------------------------------------- |
| `std::string`                | stockage principal          | contient les chiffres                  |
| `std::ostream`               | affichage                   | pour `operator<<`                      |
| `std::cout` / `std::endl`    | dans le `main`              | affiche les résultats                  |
| `std::ostringstream`         | constructeur `unsigned int` | convertit le nombre en string          |
| `std::reverse`               | dans `operator+`            | remet le résultat dans le bon sens     |
| `std::isdigit`               | dans `check_digit()`        | vérifie qu’un caractère est un chiffre |
| `find_first_not_of("0")`     | dans `trim()`               | trouve le premier caractère utile      |
| `substr(pos)`                | dans `trim()`               | coupe la string sans les zéros         |
| `append(k, '0')`             | dans `operator<<`           | ajoute `k` zéros                       |
| `erase(size - k)`            | dans `operator>>`           | supprime les `k` derniers chiffres     |
| `size()`                     | partout                     | donne la longueur de la string         |
| `push_back()`                | dans `operator+`            | ajoute un chiffre calculé              |
| `INT_MAX`                    | dans `to_int_limit`         | borne haute pour convertir le shift    |
| `static_cast<int>`           | conversion                  | cast explicite                         |
| `static_cast<unsigned char>` | avec `isdigit`              | évite un comportement indéfini         |

Ces usages sont visibles dans ton implémentation. 

---

# 7) Explication simple de chaque morceau important

## `trim()`

But :

* éviter d’avoir `"00042"`
* garder `"42"`
* si tout est zéro, garder `"0"`

Image mentale :
**on nettoie la façade du nombre**

---

## `check_digit()`

But :

* vérifier que la string contient seulement `0..9`
* sinon la valeur devient `"0"`

Image mentale :
**on refuse les caractères sales**

---

## `operator+`

But :

* refaire l’addition à la main
* un chiffre à la fois
* avec retenue (`carry`)

Image mentale :
**comme au primaire, colonne par colonne**

---

## `compare_str`

But :

* comparer deux nombres stockés en string
* d’abord la longueur
* puis l’ordre alphabétique si même taille

Image mentale :
**un nombre avec plus de chiffres est automatiquement plus grand**

---

## `operator<<`

But :

* multiplier par `10^k` en pratique
* car ajouter un zéro à droite en base 10 revient à ×10

Exemple :

* `42 << 1` = `420`
* `42 << 3` = `42000`

Image mentale :
**shift gauche = je pousse le nombre en ajoutant des zéros**

---

## `operator>>`

But :

* retirer des chiffres à droite
* comme une division décimale tronquée par `10^k`

Exemple :

* `1337 >> 1` = `133`
* `1337 >> 2` = `13`

Image mentale :
**shift droite = je coupe la queue du nombre**

---

# 8) Ce que montre ton `main`

Ton `main` vérifie :

* la création des objets
* la copie
* l’affichage
* l’addition
* `+=`
* `++b` et `b++`
* les shifts gauche/droite
* toutes les comparaisons
  On le voit clairement dans le fichier de test. 

Exemples importants à retenir :

* `a = 42`
* `b = 21`
* `a + b = 63`
* `b << 10` ajoute 10 zéros
* `d <<= 4` transforme `1337` en `13370000`
* `d >>= 2` enlève 2 chiffres à droite
  Le sujet donnait déjà exactement cette idée.

---

# 9) Pièges à mémoriser pour l’éval

## Piège 1 : oublier d’enlever les zéros devant

Si tu laisses `"00042"`, les comparaisons et l’affichage peuvent devenir faux.
C’est pour ça que `trim()` est important. 

## Piège 2 : comparer les strings sans comparer la taille d’abord

Exemple :

* `"100"` et `"99"`
  Si tu compares juste alphabétiquement, tu peux te tromper.
  Il faut d’abord regarder la taille. 

## Piège 3 : oublier la retenue dans l’addition

Le `carry` est indispensable.
Exemple :

* `9 + 8 = 17`
* tu gardes `7`
* tu reportes `1`

## Piège 4 : confondre digitshift et bitshift

Ici :

* on décale des **chiffres**
* pas des bits
  Le sujet insiste là-dessus. 

## Piège 5 : différence entre `++a` et `a++`

Très classique à l’oral.
Il faut savoir l’expliquer vite.

---

# 10) Petit mémo “par cœur” de l’algorithme d’addition

Tu peux apprendre ça tel quel :

> Je récupère les deux strings.
> Je pars de la fin.
> Je lis un chiffre de chaque côté.
> J’ajoute avec la retenue.
> Je mets le chiffre résultat dans la string.
> Je mets à jour la retenue.
> À la fin je reverse la string et je renvoie un nouveau Bigint.

C’est exactement ton `operator+`. 

---

# 11) Petit mémo “par cœur” de la comparaison

> Si une string a plus de chiffres, le nombre est plus grand.
> Si elles ont la même taille, je compare les strings.
> J’utilise ensuite ce résultat pour `>`, `<`, `>=`, `<=`.

C’est la logique de `compare_str` + des opérateurs de comparaison. 

---

# 12) Petit mémo “par cœur” du shift

> `<<` ajoute des zéros à droite.
> `>>` retire des chiffres à droite.
> Si on retire trop, le résultat vaut `0`.

Le sujet le demande, et ton code le fait.

---

# 13) Formulation prête pour l’oral

Tu peux dire :

> “J’ai choisi de stocker mon bigint dans une `std::string`, parce que ça permet de gérer une taille arbitraire.
> Ensuite, j’ai réimplémenté les opérations du sujet : l’addition se fait chiffre par chiffre avec une retenue, la comparaison se fait par taille puis par ordre lexicographique, et les décalages `<<` et `>>` agissent sur les chiffres décimaux, pas sur les bits.”

---

# 14) Deux petites remarques utiles sur ton code

Il y a un détail à connaître pour ne pas te faire surprendre :

* dans le header tu déclares `compare_string`
* dans le `.cpp` tu définis `compare_str`

Donc les noms ne correspondent pas.
Comme `compare_string` n’est pas utilisée dans le test, ça peut passer selon le contexte, mais en propre il faudrait harmoniser le nom. On le voit entre ton `.hpp` et ton `.cpp`. 

Autre détail :

* le sujet écrit `bigint`
* ton code utilise `Bigint`
  Ce n’est pas forcément grave si ton environnement attend `Bigint`, mais il faut le remarquer. Le sujet et ton code ne nomment pas la classe pareil.

---

# 15) Mini fiche finale à relire avant l’éval

## Structure

* `Bigint` contient `std::string max_value`

## Sécurité

* `trim()` enlève les zéros devant
* `check_digit()` valide les caractères

## Opérations

* `+` = addition manuelle avec retenue
* comparaison = taille puis string
* `<<` = ajoute des zéros
* `>>` = retire des chiffres
* `++` = ajoute 1

## À savoir expliquer

* pourquoi utiliser une string
* différence entre bitshift et digitshift
* différence entre pré et post incrément
* pourquoi la comparaison par taille marche

---

Si tu veux, je peux maintenant te faire la **version encore plus pratique en mode fiche de révision 42**, avec :
**“fonction → ce qu’elle fait → comment la retenir → quoi dire à l’oral”**.


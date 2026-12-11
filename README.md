# push_swap doctor

Un checker pour ton `push_swap` de 42, écrit en C.
Il ne dit pas juste OK ou KO : il montre **où** ton programme gaspille des coups, et rejoue le tri dans une fenêtre.

![Un tri de 100 nombres rejoué par push_swap doctor. Les marques roses en bas sont les coups gaspillés.](docs/demo.gif)

⭐ **Si l'outil t'aide, laisse une étoile au repo : ça aide d'autres étudiants de 42 à le trouver.**

## Sommaire

1. [Où mettre l'outil](#1-où-mettre-loutil)
2. [Installation à 42](#2-installation-à-42)
3. [Installation sur ton PC](#3-installation-sur-ton-pc)
4. [Installation sans X11 (ssh, serveur)](#4-installation-sans-x11-ssh-serveur)
5. [Utilisation](#5-utilisation)
6. [Problèmes fréquents](#6-problèmes-fréquents)

---

## 1. Où mettre l'outil

Clone l'outil **à côté** de ton push_swap, jamais dedans : il ne doit pas finir dans le repo que tu rends.

```
~/
├── push_swap/              ← ton projet (le repo que tu rends)
│   └── push_swap           ← ton exécutable, après make
│
└── push_swap_doctor/       ← l'outil
    └── ps_doctor           ← l'exécutable de l'outil, après make
```

Toutes les commandes se lancent **depuis `push_swap_doctor/`**. Ton programme s'appelle donc `../push_swap/push_swap`.

---

## 2. Installation à 42

Pas de sudo, rien à installer. Copie-colle :

```sh
cd ~
git clone https://github.com/6microbe/push_swap_doctor.git
cd push_swap_doctor
make
make -C ../push_swap
```

C'est tout. La dernière ligne de `make` te dit ce que tu as :

| Message | Ça veut dire |
| --- | --- |
| `ps_doctor ready, with the window.` | tout est là |
| `ps_doctor ready, with the window (X11 headers from x11/include).` | tout est là aussi : la machine n'avait pas les fichiers X11, l'outil a pris sa copie (`x11/include`) |
| `ps_doctor ready, WITHOUT the window ...` | pas de fenêtre, voir la [partie 4](#4-installation-sans-x11-ssh-serveur) |

---

## 3. Installation sur ton PC

**Avec sudo**, installe d'abord X11 (une seule fois) :

| Système | Commande |
| --- | --- |
| Ubuntu / Debian | `sudo apt install libx11-dev libxext-dev` |
| Fedora | `sudo dnf install libX11-devel libXext-devel` |

Puis :

```sh
git clone https://github.com/6microbe/push_swap_doctor.git
cd push_swap_doctor
make
```

**Sans sudo**, pas de souci : fais juste `make`, comme à 42.

> macOS n'est pas supporté (la MiniLibX utilisée ici est celle de Linux).

Testé avec gcc 13, gcc 14, clang 18 et les règles de gcc 15 (C23), avec et sans X11.

---

## 4. Installation sans X11 (ssh, serveur)

Si la machine n'a pas du tout X11 (pas d'écran, connexion ssh), `make` compile l'outil **sans la fenêtre** et affiche :

```
ps_doctor ready, WITHOUT the window: no X11 on this machine. Use -n.
```

Même chose sans internet (la MiniLibX ne peut pas être téléchargée) : relance `make` quand tu as du réseau, la fenêtre sera ajoutée.

Tout le reste marche : rapport, coups gaspillés, mode batch. Ajoute juste `-n` à tes commandes (voir plus bas).

> **WSL (Windows)** : la fenêtre s'affiche avec Windows 11 (WSLg). Sinon, utilise `-n`.

---

## 5. Utilisation

### Vérifier un run

```sh
ARG="4 67 3 87 23"; ../push_swap/push_swap $ARG | ./ps_doctor $ARG
```

Tu obtiens :

- **le résultat** : A trié et B vide, ou bien où ça coince
- **le nombre d'opérations** et la note de la correction (3, 5, 100 et 500 nombres)
- **les coups gaspillés** : `ra` puis `rra`, rotations dans le mauvais sens, `ra` + `rb` au lieu de `rr`, `pb` juste avant `pa`...
- **la note que tu aurais** sans ces coups

Puis une fenêtre rejoue le run. Les marques roses sur la barre du bas sont les coups gaspillés.

| Touche | Action |
| --- | --- |
| `espace` | lecture / pause |
| `←` `→` | un pas en arrière / en avant |
| `↑` `↓` | plus vite / moins vite |
| `début` `fin` | aller au début / à la fin |
| `échap` | quitter |

Sans fenêtre, ajoute `-n` :

```sh
ARG="4 67 3 87 23"; ../push_swap/push_swap $ARG | ./ps_doctor -n $ARG
```

### Tester plein de runs, comme à la correction

```sh
./ps_doctor --batch ../push_swap/push_swap 100        # 50 runs de 100 nombres
./ps_doctor --batch ../push_swap/push_swap 500 20     # 20 runs de 500 nombres
./ps_doctor --batch ../push_swap/push_swap 5          # tous les ordres de 5 nombres
```

L'outil signale les runs qui :

- affichent `Error` alors que l'entrée est valide
- crashent (segfault...)
- bloquent plus de 10 s
- laissent des nombres dans B ou finissent pas triés
- écrivent autre chose qu'une opération par ligne

Les nombres sont tirés sur tout l'intervalle des int : un `a - b` qui déborde se voit tout de suite.

### Rejouer le pire run

Le mode batch sauve le pire run dans `ps_worst.txt` :

```sh
ARG="$(cat ps_worst.txt)"; ../push_swap/push_swap $ARG | ./ps_doctor $ARG
```

### Bon à savoir

- **zsh** (le shell par défaut à 42) passe `$ARG` comme un seul argument. Si ton push_swap ne gère pas ça, écris `${=ARG}` à la place de `$ARG`.
- La sortie est lue **comme le checker** : une opération par ligne, rien d'autre. Un espace en trop ou une ligne vide donnent une erreur avec le numéro de la ligne.
- Tes messages de debug sur `stderr` ne gênent pas : seule la sortie standard est lue.
- Plus de temps pour les gros runs : `PS_DOCTOR_TIMEOUT=30 ./ps_doctor --batch ../push_swap/push_swap 500`

---

## 6. Problèmes fréquents

| Tu vois | Fais |
| --- | --- |
| `Error: cannot run ../push_swap/push_swap` | compile ton projet : `make -C ../push_swap` |
| `Error: cannot open a window` | pas d'écran (ssh...) : ajoute `-n` |
| `No window: ps_doctor was built without MiniLibX` | pas de X11 sur la machine : ajoute `-n` |
| `MiniLibX could not be downloaded` | pas d'internet : relance `make` plus tard, ou utilise `-n` |
| une erreur de compilation dans `mlx/` | vieille version de l'outil : `git pull`, `rm -rf mlx obj`, puis `make` |
| `Pipe your push_swap output` | il manque le `\|` dans ta commande |
| `Error: numbers must be distinct ints` | doublon dans tes nombres, ou pas des int |

---

## Pour les curieux

```sh
make test               # 37 tests
VALGRIND=1 make test    # pareil, avec vérification des fuites
```

Le code respecte la Norme de 42 (norminette OK).

---

Une idée, un bug ? Ouvre une [issue](https://github.com/6microbe/push_swap_doctor/issues). Et si push_swap doctor t'a fait gagner des points, une ⭐ fait plaisir.

# push_swap doctor

> Fait par **Microbe** (`6microbe`) pour les étudiants de 42 · projet étudiant, non officiel.

<p>
  <img src="https://img.shields.io/badge/langage-C-blue" alt="C">
  <img src="https://img.shields.io/badge/norminette-OK-brightgreen" alt="norminette OK">
  <img src="https://img.shields.io/badge/sudo-pas%20besoin-brightgreen" alt="sans sudo">
  <img src="https://img.shields.io/badge/tests-37%2F37-brightgreen" alt="37 tests">
</p>

**Un checker pour ton `push_swap` qui ne dit pas juste OK ou KO.** Il te montre **où** ton programme gaspille des coups, te donne la note que tu aurais sans eux, lance des batchs comme à la correction et rejoue ton tri dans une fenêtre.

<p align="center"><img src="docs/demo.gif" width="720" alt="Un tri de 100 nombres rejoué par push_swap doctor. Les marques roses en bas sont les coups gaspillés."></p>

<p align="center">⭐ <b>Si l'outil t'aide, laisse une étoile : ça aide d'autres étudiants de 42 à le trouver.</b></p>

## Démarrer en 30 secondes

```sh
git clone https://github.com/6microbe/push_swap_doctor.git   # à côté de ton push_swap, pas dedans
cd push_swap_doctor && make
ARG="4 67 3 87 23"; ../push_swap/push_swap $ARG | ./ps_doctor $ARG
```

```text
ton_dossier/
├── push_swap/          ← ton projet (le repo que tu rends)
└── push_swap_doctor/   ← l'outil : toutes les commandes se lancent d'ici
```

Il te faut seulement `cc`, `make` et `git`, **sans sudo** : ça marche tel quel sur les postes de 42.

## Ce que tu obtiens

```text
push_swap doctor

Numbers     100
Operations  1092
Result      OK, sorted
Grade       3/5
Wasted      88 moves -> 1004 operations (grade 3/5)

Where you waste moves:
  #97    -2   moves that cancel, go the long way, or could be rr/rrr/ss
  #304   -2   pb then pa right away (or pa then pb)
```

| Vérifié | Comment |
|---|---|
| Le tri | A trié et B vide, sinon la position exacte où ça coince |
| La note | barème de la correction pour 3, 5, 100 et 500 nombres |
| Les coups gaspillés | `ra` puis `rra`, rotation dans le mauvais sens, `ra` + `rb` au lieu de `rr`, `pb` juste avant `pa`… avec le numéro de chaque coup |
| La sortie | lue comme le checker : une opération par ligne, rien d'autre. `stderr` est ignoré |
| Les crashs | `Error` sur une entrée valide, segfault, blocage de plus de 10 s, overflow d'int |

## Utilisation

**Un run, avec la fenêtre :**

```sh
ARG="4 67 3 87 23"; ../push_swap/push_swap $ARG | ./ps_doctor $ARG
```

**Sans fenêtre** (ssh, pas d'écran) : ajoute `-n`.

**Comme à la correction**, plein de runs d'un coup :

```sh
./ps_doctor --batch ../push_swap/push_swap 100        # 50 runs de 100 nombres
./ps_doctor --batch ../push_swap/push_swap 500 20     # 20 runs de 500 nombres
./ps_doctor --batch ../push_swap/push_swap 5          # les 120 ordres possibles de 5 nombres
```

Les nombres sont tirés sur tout l'intervalle des int, donc un `a - b` qui déborde se voit tout de suite.

**Rejouer le pire run** (le batch le sauve dans `ps_worst.txt`) :

```sh
ARG="$(cat ps_worst.txt)"; ../push_swap/push_swap $ARG | ./ps_doctor $ARG
```

**Dans la fenêtre :**

| Touche | Action |
|---|---|
| `espace` | lecture / pause |
| `←` `→` | un pas en arrière / en avant |
| `↑` `↓` | plus vite / moins vite |
| `début` `fin` | aller au début / à la fin |
| `échap` | quitter |

Les marques roses sur la barre du bas sont les coups gaspillés.

> **zsh** (le shell de 42) passe `$ARG` comme un seul argument. Si ton push_swap ne gère pas ça, écris `${=ARG}`.
> Un gros run trop lent ? `PS_DOCTOR_TIMEOUT=30 ./ps_doctor --batch …`

## Selon ta machine

La dernière ligne de `make` te dit ce que tu as :

| Message | Ça veut dire |
|---|---|
| `ps_doctor ready, with the window.` | tout est là |
| `… with the window (X11 headers from x11/include).` | tout est là aussi : il manquait les fichiers X11, l'outil a pris sa propre copie |
| `… WITHOUT the window: no X11 on this machine.` | pas d'écran (ssh, serveur) : tout marche avec `-n` |
| `… WITHOUT the window: MiniLibX could not be downloaded` | pas d'internet : relance `make` plus tard |

Sur ton PC, avec sudo, tu peux installer X11 une fois pour toutes : `sudo apt install libx11-dev libxext-dev` (Ubuntu, Debian) ou `sudo dnf install libX11-devel libXext-devel` (Fedora).

**WSL** : la fenêtre s'affiche sous Windows 11 (WSLg), sinon utilise `-n`. **macOS** n'est pas supporté (la MiniLibX utilisée est celle de Linux).

Testé avec gcc 13, gcc 14, clang 18 et les règles de gcc 15 (C23), avec et sans X11.

## Un problème ?

| Tu vois | Fais |
|---|---|
| `Error: cannot run ../push_swap/push_swap` | compile ton projet : `make -C ../push_swap` |
| `Error: cannot open a window` / `No window: …` | pas d'écran ou pas de X11 : ajoute `-n` |
| une erreur de compilation dans `mlx/` | vieille version de l'outil : `git pull`, `rm -rf mlx obj`, puis `make` |
| `Pipe your push_swap output` | il manque le `\|` dans ta commande |
| `Error: numbers must be distinct ints` | doublon dans tes nombres, ou pas des int |

Toujours bloqué ? Ouvre une [issue](https://github.com/6microbe/push_swap_doctor/issues) avec la commande lancée et ce qui s'affiche.

## Pour les curieux

```sh
make test               # 37 tests
VALGRIND=1 make test    # pareil, avec vérification des fuites
```

Le code respecte la Norme de 42 (norminette OK).

## Crédits

- Fait par Microbe (`6microbe`), étudiant à 42 Paris. Projet étudiant, sans lien officiel avec l'Association 42.
- Fenêtre : [MiniLibX](https://github.com/42Paris/minilibx-linux) de 42 Paris, téléchargée par `make`.
- `x11/include` : en-têtes X11 de X.Org, sous licence MIT (voir [x11/README.md](x11/README.md)).

---

<p align="center">Une idée, un bug ? Ouvre une <a href="https://github.com/6microbe/push_swap_doctor/issues">issue</a>. Et si push_swap doctor t'a fait gagner des points, une ⭐ fait plaisir.</p>

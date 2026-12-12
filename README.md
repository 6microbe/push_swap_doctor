# push_swap doctor

> Fait par **Microbe** (`6microbe`) pour les étudiants de 42 · projet étudiant, non officiel.

<p>
  <img src="https://img.shields.io/badge/langage-C-blue" alt="C">
  <img src="https://img.shields.io/badge/norminette-OK-brightgreen" alt="norminette OK">
  <img src="https://img.shields.io/badge/sudo-pas%20besoin-brightgreen" alt="sans sudo">
  <img src="https://img.shields.io/badge/tests-79%2F79-brightgreen" alt="79 tests">
</p>

**Un checker pour ton `push_swap` qui ne dit pas juste OK ou KO.** Il te montre **où** ton programme gaspille des coups, te dit combien il faut en couper pour 5/5, voit les crashs et les boucles infinies, teste tes erreurs et tes fuites comme à la correction, et rejoue ton tri dans une fenêtre.

<p align="center"><img src="docs/demo.gif" width="720" alt="Un tri de 100 nombres rejoué par push_swap doctor. Les marques roses en bas sont les coups gaspillés."></p>

<p align="center">⭐ <b>Si l'outil t'aide, laisse une étoile : ça aide d'autres étudiants de 42 à le trouver.</b></p>

## Démarrer en 30 secondes

```sh
git clone https://github.com/6microbe/push_swap_doctor.git   # à côté de ton push_swap, pas dedans
cd push_swap_doctor && make
./ps_doctor ../push_swap/push_swap 4 67 3 87 23
```

```text
ton_dossier/
├── push_swap/          ← ton projet (le repo que tu rends)
└── push_swap_doctor/   ← l'outil : toutes les commandes se lancent d'ici
```

Ton projet ne s'appelle pas `push_swap` ? Remplace `../push_swap/push_swap` par son chemin. Le dossier suffit : `./ps_doctor ../ft_pushswap 4 67 3 87 23` lance le `push_swap` qu'il contient.

Il te faut seulement `cc`, `make` et `git`, **sans sudo** : ça marche tel quel sur les postes de 42.

## Ce que tu obtiens

```text
push_swap doctor

Numbers     100
Operations  1084
Moves       pa 384  pb 384  ra 316
Strategy    Adaptive / O(n log n)   (disorder 50.40%)
Result      OK, sorted
Grade       3/5
Target      under 700 operations for 5/5 (385 to cut)
Wasted      68 moves -> 1016 operations (grade 3/5)
Advice      only pb, pa and ra: this looks like radix sort. Radix
            makes about the same count on every input (1084 for 100,
            6784 for 500), so 3/5 and 4/5 at best.
            For 5/5, most students push to B, then bring back each time
            the number that costs the fewest moves, turning A and B
            together with rr and rrr ("cost-based" or "Turk" sort).

Where you waste moves:
  #100   -2     pb then pa right away (or pa then pb)
  #249   -2     pb then pa right away (or pa then pb)
```

| Vérifié | Comment |
|---|---|
| Le tri | A trié et B vide, sinon la position exacte où ça coince |
| La note | barème de la correction pour 3, 5, 100 et 500 nombres, et combien de coups couper pour 5/5 |
| Ton algo | la stratégie choisie (lue avec `--bench`), le compte de chaque opération, et une piste quand c'est l'algo lui-même qu'il faut changer |
| Les coups gaspillés | `ra` puis `rra`, rotation dans le mauvais sens, `ra` + `rb` au lieu de `rr`, `pb` juste avant `pa`… avec le numéro de chaque coup |
| La sortie | lue comme le checker : une opération par ligne, rien d'autre. `stderr` est ignoré |
| Les crashs | `Error` sur une entrée valide, segfault, blocage de plus de 10 s, sortie sans fin, overflow d'int |
| Les erreurs | `--eval` : doublons, pas des int, overflow, aucun argument, liste déjà triée |
| Les fuites | `--eval` : chaque cas relancé sous valgrind |

## Utilisation

**Un run, avec la fenêtre :**

```sh
./ps_doctor ../push_swap/push_swap 4 67 3 87 23
```

`ps_doctor` lance ton push_swap lui-même : un segfault, une boucle infinie ou un `Error` sont repérés et expliqués.

**Sans fenêtre** (ssh, pas d'écran) : ajoute `-n`, où tu veux.

**Choisir l'algo** (nouveau sujet) : `--simple`, `--medium`, `--complex`, `--adaptive` et `--bench` sont passés à ton push_swap, où que tu les mettes. Ça marche aussi avec `--batch` et `--eval`.

```sh
./ps_doctor ../push_swap/push_swap --complex 4 67 3 87 23
```

La ligne `Strategy` donne la stratégie que ton push_swap annonce avec `--bench`. ps_doctor le relance une fois avec `--bench` pour la lire ; le rapport, lui, vient toujours du run normal. Un push_swap sans `--bench` (ancien sujet) n'a juste pas cette ligne.

**Avec un pipe**, comme le checker de 42, ça marche aussi :

```sh
ARG="4 67 3 87 23"; ../push_swap/push_swap $ARG | ./ps_doctor $ARG
```

**Comme à la correction**, plein de runs d'un coup :

```sh
./ps_doctor --batch ../push_swap/push_swap 100        # 50 runs de 100 nombres
./ps_doctor --batch ../push_swap/push_swap 500 20     # 20 runs de 500 nombres
./ps_doctor --batch ../push_swap/push_swap 5          # les 120 ordres possibles de 5 nombres
```

Les nombres sont tirés sur tout l'intervalle des int, donc un `a - b` qui déborde se voit tout de suite.

**Rejouer le pire run** (le batch le sauve dans `ps_worst.txt`) :

```sh
./ps_doctor ../push_swap/push_swap $(cat ps_worst.txt)
```

**Les erreurs et les fuites**, comme à la correction :

```sh
./ps_doctor --eval ../push_swap/push_swap
```

```text
Errors and special inputs
  OK  duplicate: 1 2 1
  KO  over INT_MAX: 1 2147483648
      -> printed nothing: should print Error on stderr
  OK  already sorted: 1 2 3 4 5
  ...
Leaks and memory errors (valgrind)
  KO  duplicate: 1 2 1
      -> leak: definitely lost
      see: valgrind --leak-check=full --show-leak-kinds=all ../push_swap/push_swap 1 2 1
```

Si un cas aléatoire échoue, ses nombres sont sauvés dans `ps_eval_fail.txt`, avec la commande pour le rejouer.

Les fuites ne sont testées que si `valgrind` est installé (il l'est sur les postes de 42).

**Dans la fenêtre :**

| Touche | Action |
|---|---|
| `espace` | lecture / pause |
| `←` `→` | un pas en arrière / en avant |
| `↑` `↓` | plus vite / moins vite |
| `début` `fin` | aller au début / à la fin |
| `échap` | quitter |

Les marques roses sur la barre du bas sont les coups gaspillés.

Jusqu'à 44 nombres, chaque barre affiche son rang (0 = le plus petit). Pour un **radix**, elle affiche aussi le rang en binaire, et le bit regardé par la passe en cours est en jaune : tu vois quels nombres partent dans B à chaque passe.

> **zsh** (le shell de 42) passe `$ARG` comme un seul argument. Avec un pipe, si ton push_swap ne gère pas ça, écris `${=ARG}`. Sans pipe, le problème n'existe pas.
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
| `Error: cannot run ../push_swap/push_swap` | compile ton projet : `make -C ../push_swap`, et vérifie le chemin |
| `Error: no push_swap in ../ft_pushswap` | le dossier est bon, mais push_swap n'est pas compilé : `make -C ../ft_pushswap` |
| `does your push_swap know --complex?` | ton push_swap refuse l'option : elles n'existent que dans le nouveau sujet |
| `Error: cannot open a window` / `No window: …` | pas d'écran ou pas de X11 : ajoute `-n` |
| une erreur de compilation dans `mlx/` | vieille version de l'outil : `git pull`, `rm -rf mlx obj`, puis `make` |
| `Give push_swap to ps_doctor` | il manque le chemin de push_swap, ou le `\|` dans ta commande |
| `Error: "1a" is not an int` / `12 is there twice` | corrige la liste de nombres |
| `Still waiting for push_swap` | ton push_swap boucle : Ctrl+C, puis relance sans pipe |

Toujours bloqué ? Ouvre une [issue](https://github.com/6microbe/push_swap_doctor/issues) avec la commande lancée et ce qui s'affiche.

## Pour les curieux

```sh
make test               # 79 tests
VALGRIND=1 make test    # pareil, avec vérification des fuites
tests/run_all.sh        # tout : norme, ton push_swap, push_swap cassés, vitesse
```

Le code respecte la Norme de 42 (norminette OK).

## Crédits

- Fait par Microbe (`6microbe`), étudiant à 42 Paris. Projet étudiant, sans lien officiel avec l'Association 42.
- Fenêtre : [MiniLibX](https://github.com/42Paris/minilibx-linux) de 42 Paris, téléchargée par `make`.
- `x11/include` : en-têtes X11 de X.Org, sous licence MIT (voir [x11/README.md](x11/README.md)).

---

<p align="center">Une idée, un bug ? Ouvre une <a href="https://github.com/6microbe/push_swap_doctor/issues">issue</a>. Et si push_swap doctor t'a fait gagner des points, une ⭐ fait plaisir.</p>

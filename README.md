# push_swap doctor

> Fait par **Microbe** (`abouchbo`) pour les étudiants de 42 · projet étudiant, non officiel.

<p>
  <img src="https://img.shields.io/badge/norminette-OK-brightgreen" alt="norminette OK">
  <img src="https://img.shields.io/badge/sudo-pas%20besoin-brightgreen" alt="sans sudo">
  <img src="https://img.shields.io/badge/tests-148%2F148-brightgreen" alt="148 tests">
</p>

**Un checker pour ton `push_swap` qui ne dit pas juste OK ou KO.** Il montre où tu gaspilles des coups, combien il faut en couper pour 5/5, repère les crashs et les fuites, et rejoue ton tri dans une fenêtre.

<p align="center"><img src="https://raw.githubusercontent.com/6microbe/push_swap_doctor/assets/demo.gif" width="720" alt="Sept stratégies sur la même liste de 100 nombres, rejouées par push_swap doctor : chunks, fenêtre glissante, Turk (aller et retour), quicksort à 1 et 2 pivots, radix binaire et sélection. Les marques roses en bas sont les coups gaspillés."></p>

## Démarrer

```sh
make -C push_swap                                                     # 1. compile ton projet
git clone --depth 1 https://github.com/6microbe/push_swap_doctor.git  # 2. à côté, sans l'historique
cd push_swap_doctor && make                                           # 3. compile l'outil
./ps_doctor ../push_swap 4 67 3 87 23                                 # 4. lance-le d'ici
```

Lance ces commandes depuis le dossier qui contient ton projet. Remplace `push_swap` par le nom de ton dossier s'il est différent. ps_doctor ne compile pas ton projet : après chaque modif, refais `make -C ../push_swap`. Il faut juste `cc`, `make` et `git`, sans sudo.

## Ce qu'il affiche

```text
Operations  1084
Strategy    Adaptive / O(n log n)   (disorder 50.40%)
Result      OK, sorted
Grade       3/5
Target      under 700 operations for 5/5 (385 to cut)

Where you waste moves:
  #100   -2     pb then pa right away (or pa then pb)
```

## Commandes

```sh
./ps_doctor ../push_swap 4 67 3 87 23             # un run, avec la fenêtre (-n : sans)
./ps_doctor ../push_swap --complex 4 67 3 87 23   # forcer un algo (nouveau sujet)
./ps_doctor --batch ../push_swap 100              # 50 runs, comme à la correction
./ps_doctor --eval ../push_swap                   # erreurs et fuites (valgrind)
```

- `--simple`, `--medium`, `--complex`, `--adaptive` et `--bench` sont passés à ton push_swap.
- Le pire run du batch est sauvé : `./ps_doctor ../push_swap $(cat ps_worst.txt)`.
- Un pipe marche aussi : `../push_swap/push_swap $ARG | ./ps_doctor $ARG`.

**Fenêtre :** `espace` lecture/pause, `←` `→` pas à pas, `↑` `↓` vitesse, `échap` quitter. Rose = coup gaspillé. Pour un radix de 44 nombres au plus, chaque barre montre son rang en binaire, et le bit de la passe en cours est en jaune (pas de passe affichée si ton radix trie aussi B avec `rb`).

**Chunks :** chaque chunk a sa couleur, et le haut de la fenêtre affiche « chunk 3 / 5 » et combien de ses nombres sont déjà dans B. **Fenêtre glissante** (`rang <= dans B + k`) : la largeur k est lue dans tes coups (« 18 to 19 » quand ils ne la donnent pas à coup sûr), et les nombres que la fenêtre laisse passer sont en turquoise.
**Turk** (B gardé trié) : le prochain nombre poussé est en jaune, un moins cher en turquoise, sa place dans B en blanc. Au retour (A gardé trié), pareil pour chaque `pa`. **Sélection** : le plus petit de A est en turquoise, avec le chemin le plus court. **Quicksort** : pendant chaque partition, ce qui part dans l'autre pile est en turquoise ; avec 2 pivots, les 3 zones ont chacune leur couleur, avec la profondeur de récursion. Rien n'est deviné : sinon c'est « not detected », et `--chunks N` impose N tranches égales.

## Un problème ?

| Tu vois | Fais |
|---|---|
| `no push_swap in …` / `cannot run …` | compile ton projet : `make -C ../push_swap` |
| `… does not exist` | donne le vrai nom de ton dossier : `../ft_pushswap` |
| `cannot open a window` | pas d'écran : ajoute `-n` |
| `does your push_swap know --complex?` | ces options n'existent que dans le nouveau sujet |
| `make` finit par `WITHOUT the window` | pas de X11 ou pas d'internet : tout marche avec `-n` |
| `Exit code   1` | ton tri est bon, mais termine `main` par `return (0)` |

Sinon, ouvre une [issue](https://github.com/6microbe/push_swap_doctor/issues).

## Pour les curieux

`make test` (148 tests), `VALGRIND=1 make test`, `tests/run_all.sh` (tout). Norme de 42 respectée. Licence [MIT](LICENSE). Fenêtre : [MiniLibX](https://github.com/42Paris/minilibx-linux), en-têtes X11 de X.Org sous licence MIT ([x11/README.md](x11/README.md)).

<p align="center">⭐ Si push_swap doctor t'a fait gagner des points, une étoile fait plaisir.</p>

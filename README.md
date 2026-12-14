# push_swap doctor

> Fait par **Microbe** (`abouchbo`) pour les étudiants de 42 · projet étudiant, non officiel.

<p><img src="https://img.shields.io/badge/norminette-OK-brightgreen" alt="norminette OK"> <img src="https://img.shields.io/badge/sudo-pas%20besoin-brightgreen" alt="sans sudo"> <img src="https://img.shields.io/badge/tests-253%2F253-brightgreen" alt="253 tests"></p>

**Un checker pour ton `push_swap` qui ne dit pas juste OK ou KO.** Il te donne ta note, combien de coups couper pour la note suivante et où tu les gaspilles. Il repère aussi les crashs et les fuites, et rejoue ton tri dans une fenêtre.

<p align="center"><img src="https://raw.githubusercontent.com/6microbe/push_swap_doctor/assets/report.png" width="720" alt="Le rapport de ps_doctor sur 100 nombres : Grade good, Target under 700 operations for excellent (385 to cut), et la liste des coups gaspillés, dont pb then pa au coup 100. Dessous, la fenêtre arrêtée sur ce coup : wasted move here."></p>

## Démarrer
```sh
make -C push_swap                                                     # 1. compile ton projet
git clone --depth 1 https://github.com/6microbe/push_swap_doctor.git  # 2. à côté, sans l'historique
cd push_swap_doctor && make                                           # 3. compile l'outil
./ps_doctor ../push_swap 4 67 3 87 23                                 # 4. lance-le d'ici
```

Lance ces commandes depuis le dossier qui contient ton projet. Remplace `push_swap` par le nom de ton dossier s'il est différent. ps_doctor ne compile pas ton projet : après chaque modif, refais `make -C ../push_swap`. Il faut juste `cc`, `make` et `git`, sans sudo.

## Ce qu'il affiche
| Stratégie reconnue | Classe | Ce que la fenêtre montre |
|---|---|---|
| Chunks (block, bucket, range) | O(n√n) | chaque chunk dans sa couleur, celui en cours |
| Fenêtre glissante | O(n√n) | la largeur de la fenêtre, lue dans tes coups |
| Turk | O(n²) au pire | si chaque `pb` ou `pa` était le moins cher |
| Insertion | O(n²) | où chaque nombre entre dans B |
| Sélection | O(n²) | le plus petit de A, par le plus court chemin |
| Bubble | O(n²) | les 2 nombres comparés, les tours pour rien |
| Quicksort (1 ou 2 pivots) | O(n log n) en moyenne | chaque partition, ses zones et la profondeur |
| Merge sort | O(n log n) | chaque fusion de 2 runs triés |
| Radix binaire | O(n log n) | le bit regardé à chaque passe |
| Radix MSD | O(n log n) | les coupes sur les bits des rangs |

Ta stratégie est reconnue à partir de tes coups seulement. Les couleurs, `Phases` (où partent tes coups), `Benchmarks` (repères chiffrés) et les 7 stratégies en vidéo : [docs/STRATEGIES.md](docs/STRATEGIES.md).

## Commandes
```sh
./ps_doctor ../push_swap 4 67 3 87 23             # un run, avec la fenêtre (-n : sans)
./ps_doctor ../push_swap --complex 4 67 3 87 23   # forcer un algo (nouveau sujet)
./ps_doctor --batch ../push_swap 100              # 50 runs, comme à la correction
./ps_doctor --eval ../push_swap                   # erreurs et fuites (valgrind)
```

- `--simple`, `--medium`, `--complex`, `--adaptive` et `--bench` sont passés à ton push_swap. Le pire run du batch est sauvé : `./ps_doctor ../push_swap $(cat ps_worst.txt)`. Un pipe marche aussi : `ARG="4 67 3 87 23"; ../push_swap/push_swap $ARG | ./ps_doctor $ARG`.
- **Note :** barème du sujet (excellent sous 700 / 5500 coups, good sous 1500 / 8000, pass sous 2000 / 12000, pour 100 / 500 nombres). Si ton push_swap refuse `--bench` (ancien sujet), c'est l'ancien barème sur 5. `--old-scale` le force.
- **Fenêtre :** `espace` lecture/pause, `←` `→` pas à pas, `↑` `↓` vitesse, `échap` quitter. Rose = coup gaspillé.

## Un problème ?
| Tu vois | Fais |
|---|---|
| `no push_swap in …` / `cannot run …` | compile ton projet : `make -C ../push_swap` |
| `… does not exist` | donne le vrai nom de ton dossier : `../ft_pushswap` |
| `cannot open a window` | pas d'écran : ajoute `-n` |
| `does your push_swap know --complex?` | ces options n'existent que dans le nouveau sujet |
| `make` finit par `WITHOUT the window` | pas de X11 ou pas d'internet : tout marche avec `-n` |
| `Exit code   1` | ton tri est bon, mais termine `main` par `return (0)` |
| autre chose | ouvre une [issue](https://github.com/6microbe/push_swap_doctor/issues) |

## Pour les curieux
`make test` (253 tests), `VALGRIND=1 make test`, `tests/run_all.sh` (tout). Norme de 42 respectée. Licence [MIT](LICENSE). Fenêtre : [MiniLibX](https://github.com/42Paris/minilibx-linux), en-têtes X11 de X.Org sous licence MIT ([x11/README.md](x11/README.md)). ⭐ Si push_swap doctor t'a fait gagner des points, une étoile fait plaisir.

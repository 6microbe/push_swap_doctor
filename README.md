# push_swap doctor

> Fait par **Microbe** (`abouchbo`) pour les étudiants de 42 · projet étudiant, non officiel.

<p>
  <img src="https://img.shields.io/badge/norminette-OK-brightgreen" alt="norminette OK">
  <img src="https://img.shields.io/badge/sudo-pas%20besoin-brightgreen" alt="sans sudo">
  <img src="https://img.shields.io/badge/tests-223%2F223-brightgreen" alt="223 tests">
</p>

**Un checker pour ton `push_swap` qui ne dit pas juste OK ou KO.** Il montre où tu gaspilles des coups, combien il faut en couper pour 5/5, repère les crashs et les fuites, et rejoue ton tri dans une fenêtre.

<p align="center"><img src="https://raw.githubusercontent.com/6microbe/push_swap_doctor/assets/demo_short.gif" width="720" alt="15 secondes de push_swap doctor sur la même liste de 100 nombres : chunks (la tranche en cours), Turk (chaque pb est-il le moins cher ?) et radix, avec un coup gaspillé : pb puis pa aussitôt."></p>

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

- **Insertion** (O(n²)) : chaque `pb` prend le haut de A et B tourne jusqu'à sa place (en blanc) ; les tours de B trop longs sont comptés.
- **Bubble** (O(n²)) : `sa` + `ra` dans A seule ; les 2 nombres comparés sont en blanc, les tours complets de A sans échange sont comptés.
- **Block / bucket / range sort** (O(n√n)) : ce sont des chunks, affichés comme tels avec ces noms.
- **Merge sort** (O(n log n)) : chaque fusion de 2 runs triés, les 2 têtes comparées en blanc ; les blocs remontés par le long chemin sont comptés.
- **Radix MSD** (O(n log n)) : un quicksort dont les coupes tombent sur les bits des rangs (64, puis 32 et 96…).
- **Heap sort** et **arbre binaire indexé** : impossibles à reconnaître, ils ne laissent aucune trace dans les coups (un heap sort joue ceux d'une sélection).

**Où partent tes coups** (chunks, fenêtre glissante, Turk, insertion, sélection) : la ligne `Phases` compte les coups pour pousser vers B, revenir vers A et tourner A à la fin, par type, par exemple `return to A  433  60% = 100 pa + 333 rotations of B`.
**« not detected »** dit toujours pourquoi, et si c'est une erreur de ta part (`nothing to judge, this is not a mistake`).
**Repères** (à 100 et 500 nombres) : après la stratégie, la ligne `Benchmarks` donne des chiffres, sans code : ce que fait une version simple de ta stratégie, et de mieux. Par exemple `5-8 chunks 745-765, sliding window ~580, Turk 555-570`.
D'où ils viennent : les faux push_swap de `tests/fake_push_swap.c`, 30 runs chacun sur les mêmes entrées, moyenne arrondie à 5. Pour les chunks : les nombres de chunks (de 3 à 20) à moins de 3 % du meilleur. Pour le Turk : de « B gardé trié à l'aller » à « retour au moins cher ». `tests/bench_refs.sh` les remesure, et `FULL=1 tests/run_all.sh` vérifie qu'ils n'ont pas bougé. Sur 16 vrais push_swap, ils sont du même ordre : les Turk font 566 à 601 coups à 100 nombres, les fenêtres glissantes 579 à 589.

Les 7 stratégies sur la même liste, en une minute :

<p align="center"><img src="https://raw.githubusercontent.com/6microbe/push_swap_doctor/assets/demo.gif" width="720" alt="Sept stratégies sur la même liste de 100 nombres, rejouées par push_swap doctor : chunks, fenêtre glissante, Turk (aller et retour), quicksort à 1 et 2 pivots, radix binaire et sélection. Les marques roses en bas sont les coups gaspillés."></p>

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

`make test` (223 tests), `VALGRIND=1 make test`, `tests/run_all.sh` (tout). Norme de 42 respectée. Licence [MIT](LICENSE). Fenêtre : [MiniLibX](https://github.com/42Paris/minilibx-linux), en-têtes X11 de X.Org sous licence MIT ([x11/README.md](x11/README.md)).

<p align="center">⭐ Si push_swap doctor t'a fait gagner des points, une étoile fait plaisir.</p>

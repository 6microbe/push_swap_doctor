# push_swap doctor

Un checker pour ton `push_swap` de 42, écrit en C. Il ne dit pas juste OK ou KO : il montre **où** ton programme gaspille des coups, et te laisse regarder le tri dans une fenêtre MiniLibX.

![viewer](docs/screenshot.png)

## Compiler

```sh
make        # clone minilibx-linux dans mlx/ la première fois
```

Il faut Linux avec X11 (`libx11-dev libxext-dev libbsd-dev`), comme sur les machines de 42.

## Vérifier un run

```sh
ARG="4 67 3 87 23"; ./push_swap $ARG | ./ps_doctor $ARG
```

Tu obtiens :

- si A est trié et B vide (et sinon, où ça coince)
- le nombre d'opérations et la note habituelle (3, 5, 100 et 500 nombres)
- **les coups gaspillés** : `ra` puis `rra`, des rotations prises dans le mauvais sens, `ra` + `rb` qui pourraient être `rr`, `pb` juste avant `pa`, des coups sur une pile vide
- la note que tu aurais sans eux

Ensuite une fenêtre rejoue le run. Les marques roses sur la timeline sont les coups gaspillés.

| Touche | Action |
| --- | --- |
| `espace` | lecture / pause |
| `←` `→` | un pas en arrière / en avant |
| `↑` `↓` | plus vite / moins vite |
| `début` `fin` | aller au début / à la fin |
| `échap` | quitter |

La sortie est lue comme le checker : une opération par ligne, rien d'autre. Un espace en trop, une ligne vide ou un `\r` donnent une erreur avec le numéro de la ligne.

Ajoute `-n` pour ne pas ouvrir la fenêtre (`./ps_doctor -n $ARG`).

Code de sortie : `0` trié, `1` pas trié ou sortie invalide, `2` nombres invalides.

## Tester plein de runs, comme à la correction

```sh
./ps_doctor --batch ./push_swap 100        # 50 runs au hasard de 100 nombres (par défaut)
./ps_doctor --batch ./push_swap 500 20     # 20 runs de 500 nombres
./ps_doctor --batch ./push_swap 5          # tous les ordres de 5 nombres (120 runs)
```

Il lance ton programme sur chaque entrée et signale les runs qui affichent `Error`, qui crashent, qui bloquent (10 s), qui laissent des nombres dans B ou qui finissent pas triés. Tu as la répartition des notes, les pires runs avec leurs arguments, et le pire est sauvé dans `ps_worst.txt` pour que tu puisses le regarder :

```sh
ARG="$(cat ps_worst.txt)"; ./push_swap $ARG | ./ps_doctor $ARG
```

- Les nombres sont tirés sur tout l'intervalle des int : un `a - b` qui déborde se voit tout de suite.
- Seule la sortie standard est lue comme des opérations : tu peux garder des messages de debug sur la sortie d'erreur.
- Pour changer la limite de temps : `PS_DOCTOR_TIMEOUT=30 ./ps_doctor --batch ./push_swap 500`.

## Tests

```sh
make test               # 37 tests
VALGRIND=1 make test    # pareil, avec vérification des fuites
```

Le code respecte la Norme de 42 (norminette OK).

# push_swap doctor

Un checker pour ton `push_swap` de 42, écrit en C. Il ne dit pas juste OK ou KO : il montre **où** ton programme gaspille des coups, et te laisse regarder le tri dans une fenêtre MiniLibX.

![viewer](docs/screenshot.png)

## Où mettre quoi

Clone l'outil **à côté** de ton push_swap, jamais dedans : il ne doit pas finir dans le repo que tu rends.

```
~/
├── push_swap/              ← ton projet (le repo que tu rends)
│   ├── Makefile
│   ├── src/ ...
│   └── push_swap           ← ton exécutable, après make
│
└── push_swap_doctor/       ← l'outil
    ├── ps_doctor           ← l'exécutable de l'outil, après make
    └── ps_worst.txt        ← créé par le mode batch (le pire run)
```

Toutes les commandes ci-dessous se lancent **depuis `push_swap_doctor/`**. Ton programme s'appelle donc `../push_swap/push_swap`.

## Installer (une seule fois)

```sh
cd ~
git clone https://github.com/6microbe/push_swap_doctor.git
cd push_swap_doctor
make
```

`make` télécharge la MiniLibX tout seul la première fois. Pas besoin de sudo, ni d'installer X11 :

- si la machine a les fichiers de développement X11 (`libx11-dev`, `libX11-devel`), ils sont utilisés ;
- sinon (beaucoup de machines de 42), `make` prend la copie des headers X11 fournie dans `x11/include` et utilise les bibliothèques X11 déjà installées. Tu verras :
  ```
  Note: no X11 headers on this machine, built the window with x11/include.
  ```
- et si la machine n'a pas du tout X11 (serveur, ssh), l'outil est compilé sans fenêtre : utilise `-n`.

Pense aussi à compiler ton push_swap : `make -C ../push_swap`.

## Utiliser

### 1. Vérifier un run et voir où tu perds des coups

```sh
ARG="4 67 3 87 23"; ../push_swap/push_swap $ARG | ./ps_doctor $ARG
```

Tu obtiens :

- si A est trié et B vide (et sinon, où ça coince)
- le nombre d'opérations et la note de la correction (3, 5, 100 et 500 nombres)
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

Ajoute `-n` pour avoir seulement le rapport, sans fenêtre :

```sh
ARG="4 67 3 87 23"; ../push_swap/push_swap $ARG | ./ps_doctor -n $ARG
```

### 2. Tester plein de runs, comme à la correction

```sh
./ps_doctor --batch ../push_swap/push_swap 100        # 50 runs de 100 nombres
./ps_doctor --batch ../push_swap/push_swap 500 20     # 20 runs de 500 nombres
./ps_doctor --batch ../push_swap/push_swap 5          # tous les ordres de 5 nombres (120 runs)
```

L'outil lance ton programme sur chaque entrée et signale les runs qui :

- affichent `Error` sur une entrée valide
- crashent (segfault...)
- bloquent plus de 10 s
- laissent des nombres dans B ou finissent pas triés
- écrivent autre chose qu'une opération par ligne

Tu as la répartition des notes et les pires runs. Les nombres sont tirés sur tout l'intervalle des int : un `a - b` qui déborde se voit tout de suite.

### 3. Rejouer le pire run

Le mode batch sauve le pire run dans `ps_worst.txt`. Pour le regarder dans la fenêtre :

```sh
ARG="$(cat ps_worst.txt)"; ../push_swap/push_swap $ARG | ./ps_doctor $ARG
```

## Bon à savoir

- **zsh** (le shell par défaut à 42) ne coupe pas `$ARG` en plusieurs arguments : ton push_swap reçoit `"4 67 3 87 23"` en un seul argument. Si ton push_swap ne gère pas ça, écris `${=ARG}` au lieu de `$ARG`, ou lance `bash` avant.
- La sortie est lue comme le checker : une opération par ligne, rien d'autre. Un espace en trop, une ligne vide ou un `\r` donnent une erreur avec le numéro de la ligne.
- Tes messages de debug sur la sortie d'erreur (`stderr`) ne gênent pas : seule la sortie standard est lue.
- Pour laisser plus de temps aux runs : `PS_DOCTOR_TIMEOUT=30 ./ps_doctor --batch ../push_swap/push_swap 500`.

## Problèmes fréquents

| Message | Solution |
| --- | --- |
| `Error: cannot run ../push_swap/push_swap` | compile ton projet : `make -C ../push_swap` |
| `Error: cannot open a window` | pas d'écran (ssh...) : ajoute `-n` |
| `No window: ps_doctor was built without MiniLibX` | pas de X11 du tout sur la machine : ajoute `-n` |
| `configure [error] : Can't find a suitable X11 include directory` | ancienne version de l'outil : `git pull` puis `make` |
| `Pipe your push_swap output` | il manque le `\|` : `../push_swap/push_swap $ARG \| ./ps_doctor $ARG` |
| `Error: numbers must be distinct ints` | tes nombres ont un doublon ou ne sont pas des int |

## Tests

```sh
make test               # 37 tests
VALGRIND=1 make test    # pareil, avec vérification des fuites
```

Le code respecte la Norme de 42 (norminette OK).

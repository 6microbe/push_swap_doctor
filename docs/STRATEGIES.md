# Les stratégies, en détail

[← retour au README](../README.md)

ps_doctor reconnaît ta stratégie à partir de tes coups seulement. Rien n'est deviné : quand ce n'est pas sûr, il écrit « not detected ». `--chunks N` impose N tranches égales.

Les 7 stratégies sur la même liste, en une minute :

<p align="center"><img src="https://raw.githubusercontent.com/6microbe/push_swap_doctor/assets/demo.gif" width="720" alt="Sept stratégies sur la même liste de 100 nombres, rejouées par push_swap doctor : chunks, fenêtre glissante, Turk (aller et retour), quicksort à 1 et 2 pivots, radix binaire et sélection. Les marques roses en bas sont les coups gaspillés."></p>

## Ce que montre la fenêtre

- **Chunks** : chaque chunk a sa couleur. Le haut de la fenêtre affiche « chunk 3 / 5 » et combien de ses nombres sont déjà dans B.
- **Block / bucket / range sort** (O(n√n)) : ce sont des chunks, affichés comme tels avec ces noms.
- **Fenêtre glissante** (`rang <= dans B + k`) : la largeur k est lue dans tes coups (« 18 to 19 » quand ils ne la donnent pas à coup sûr). Les nombres que la fenêtre laisse passer sont en turquoise.
- **Turk** (B gardé trié) : le prochain nombre poussé est en jaune, un moins cher en turquoise, sa place dans B en blanc. Au retour (A gardé trié), pareil pour chaque `pa`.
- **Insertion** (O(n²)) : chaque `pb` prend le haut de A, et B tourne jusqu'à sa place (en blanc). Les tours de B trop longs sont comptés.
- **Sélection** : le plus petit de A est en turquoise, avec le chemin le plus court.
- **Bubble** (O(n²)) : `sa` + `ra` dans A seule. Les 2 nombres comparés sont en blanc. Les tours complets de A sans échange sont comptés.
- **Quicksort** : pendant chaque partition, ce qui part dans l'autre pile est en turquoise. Avec 2 pivots, les 3 zones ont chacune leur couleur, avec la profondeur de récursion.
- **Merge sort** (O(n log n)) : chaque fusion de 2 runs triés, avec les 2 têtes comparées en blanc. Les blocs remontés par le long chemin sont comptés.
- **Radix binaire** : pour 44 nombres au plus, chaque barre montre son rang en binaire, et le bit de la passe en cours est en jaune. Aucune passe n'est affichée si ton radix trie aussi B avec `rb`.
- **Radix MSD** (O(n log n)) : un quicksort dont les coupes tombent sur les bits des rangs (64, puis 32 et 96…).
- **Heap sort** et **arbre binaire indexé** : impossibles à reconnaître. Ils ne laissent aucune trace dans les coups (un heap sort joue ceux d'une sélection).

## Où partent tes coups : `Phases`

Pour les chunks, la fenêtre glissante, le Turk, l'insertion et la sélection, la ligne `Phases` compte les coups pour pousser vers B, revenir vers A et tourner A à la fin, par type. Par exemple :

```text
            return to A         433  60% = 100 pa + 333 rotations of B
```

## « not detected »

Cette ligne dit toujours pourquoi, et si c'est une erreur de ta part. Par exemple : `nothing to judge, this is not a mistake`.

## Repères : `Benchmarks`

À 100 et 500 nombres, après la stratégie, la ligne `Benchmarks` donne des chiffres, sans code : ce que fait une version simple de ta stratégie, et ce qui fait mieux. Par exemple :

```text
            5-8 chunks 745-765, sliding window ~580, Turk 555-570
```

D'où viennent ces chiffres :
- les faux push_swap de `tests/fake_push_swap.c`, 30 runs chacun sur les mêmes entrées, moyenne arrondie à 5 ;
- pour les chunks : les nombres de chunks (de 3 à 20) à moins de 3 % du meilleur ;
- pour le Turk : de « B gardé trié à l'aller » à « retour au moins cher ».

`tests/bench_refs.sh` les remesure, et `FULL=1 tests/run_all.sh` vérifie qu'ils n'ont pas bougé. Sur 16 vrais push_swap, ils sont du même ordre : les Turk font 566 à 601 coups à 100 nombres, les fenêtres glissantes 579 à 589.

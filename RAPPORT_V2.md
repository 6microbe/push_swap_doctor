# Rapport v2 : push_swap_doctor

Date : 12/12/2026. Base : commit `4f26c2e`, plus les corrections de ce checkup (pas encore commitées).
Il n'y avait pas de RAPPORT_V1.md : le rapport v1 n'existait que dans la conversation. Je l'ai repris tel quel.

## 1. Verdict : 7,5/10 (v1 : 6,5/10)

Les 12 bugs de la v1 sont corrigés. L'outil aide maintenant aussi l'étudiant bloqué. En revanche, le conseil d'algo reste général, et la fenêtre n'a jamais été testée par moi.

Preuve : `tests/run_all.sh` (nouveau) donne **95 passed, 0 failed, 0 skipped**, avec `FULL=1`, donc valgrind compris.

## 2. Suivi des corrections de la v1

| # | Bug v1 | Test refait | Statut |
|---|---|---|---|
| 1 | Segfault invisible | Lancement : `KO: crashed (segmentation fault)` + piste valgrind/ASan. En pipe, le crash reste invisible, mais un indice pointe maintenant vers le mode lancement. | ✅ (⚠️ en pipe : impossible à voir) |
| 2 | Boucle infinie : attente sans fin | Lancement : `no end after 2 s`, en 2,0 s. Pipe : message « Still waiting… » après le délai. | ✅ |
| 3 | Sortie infinie : mémoire sans limite | Pipe : arrêt à 64 Mo en 2,9 s, 68 Mo de mémoire. Lancement : 3,0 s, 74 Mo. | ✅ |
| 4 | `Error` sur stderr : mauvais diagnostic | `KO: printed Error on a valid input` + piste | ✅ |
| 5 | Dossier au lieu du binaire | Batch : `is a folder`. Lancement : `cannot run …`. | ✅ (messages différents selon le mode) |
| 6 | `-n` après les nombres, `--help`, `""` | Tous compris. `"1a" is not an int`, `no numbers given` | ✅ |
| 7 | Octet NUL ignoré | `line 2 is not a push_swap operation: "\0ra"` (pipe et lancement) | ✅ |
| 8 | `ps_worst.txt` non écrit, sans rien dire | `Could not write ps_worst.txt here` | ✅ |
| 9 | Coups gaspillés absents du batch | Colonne `76 wasted` | ✅ |
| 10 | Conseil « Wasted » sur un KO | Rien après un KO | ✅ |
| 11 | Colonnes décalées (`-46661652moves`) | `-1000000 moves` (1 million de coups gaspillés) | ✅ |
| 12 | Couleurs dans un fichier | 0 code ANSI en pipe, 10 dans un terminal, 0 avec `NO_COLOR` | ✅ |
| A1 | Mode lancement | Testé sur 9 push_swap cassés | ✅ |
| A2 | Tests d'erreurs comme à la correction (`--eval`) | Ton push_swap : 34/34 OK en 4,8 s. Les faux bugs sont tous détectés. | ✅ |
| A3 | Conseil d'algo | Radix reconnu. Cible « under 700 (385 to cut) » | ✅ (conseil général) |
| A4 | Fuites (valgrind) | Une fuite sans argument est trouvée | ✅ |
| A5 | Petites corrections | Voir les points 5 à 12 | ✅ |

## 3. Nouveaux bugs trouvés

| Gravité | Repro | Cause | Statut |
|---|---|---|---|
| Moyen | `--eval` : un cas aléatoire en KO affichait `<numbers>`. L'étudiant ne pouvait pas le rejouer. | Les nombres générés n'étaient gardés nulle part. | Corrigé |
| Mineur 🆕 | Lancement + push_swap qui n'écrit rien : on lui disait de lancer… la commande qu'il venait de taper. | Le message ne savait pas s'il venait d'un pipe ou d'un lancement. Régression de la v1.5. | Corrigé |
| Mineur | Pipe + KO avec des coups : aucun indice qu'un crash a pu tout couper. | Le shell cache le crash du premier programme d'un pipe. | Corrigé (indice) |
| Mineur | `VALGRIND=1 make test` restait bloqué plus de 1 h 23. | Valgrind sur Fedora attendait le réseau (debuginfod). | Corrigé (`4f26c2e`) |
| Mineur | Un dossier donne deux messages différents (lancement / batch). | Deux chemins de code séparés | Pas corrigé |

## 4. Ce que j'ai consolidé (une modif = un objectif)

1. **`--eval` rejouable** : `src/eval/eval_save.c`. Le premier cas généré en KO est sauvé dans `ps_eval_fail.txt`, avec la commande `./ps_doctor <push_swap> $(cat ps_eval_fail.txt)`.
   - Testé : la commande rejoue bien le crash.
   - Testé : dossier en lecture seule, échec suivant, fuite sans argument.
2. **Messages selon le mode** : champ `piped` dans le rapport, 3 messages distincts. Les 4 cas ont été testés à la main.
3. **Tests** :
   - `make test` passe de 61 à **63** tests (indice du pipe, nombres sauvés).
   - Nouveau bug `crash100` dans le faux push_swap : mon premier test dépendait du hasard : je l'ai vu échouer une fois. Il passe maintenant 5 fois sur 5.
4. **`tests/run_all.sh`** (nouveau) : toute la batterie, à relancer à chaque version.
   - norminette, relink, `make test` ;
   - ton push_swap comparé à un checker Python indépendant (`tests/ref_checker.py`) ;
   - entrées limites, 10 push_swap cassés, chemins et droits, couleurs, vitesse, valgrind.

**Preuve, après la dernière modif** :
- `make re` sans warning ;
- norminette OK ;
- 63/63 tests ;
- `run_all.sh` avec `FULL=1` : 95/95 ;
- compilation sans X11 OK.

**Chiffres mesurés**

| Mesure | Résultat |
|---|---|
| Vitesse | 1000 nombres en 0,01 s, 5000 en 0,11 s, 2 millions de coups en 0,22 s |
| Comparaisons avec le checker indépendant | 3, 5, 100 et 500 nombres (aléatoires, triés, à l'envers), 1 nombre, INT_MIN/MAX, `"3 2 1"`, 20 tailles au hasard : tout est identique |
| Entrées acceptées | `+5`, `-0`, `00012`, INT_MIN et INT_MAX |
| Entrées refusées | doublon, `0 -0`, INT_MAX+1, INT_MIN-1, `1a`, `-`, `--2`, `" "`, `""` |

## 5. La cible est-elle contente ?

**Étudiant 1 : son tri marche, mais il fait 900 coups sur 100 nombres. 7/10 (pas de note en v1)**
- En une commande (`--batch`, 50 runs en 0,06 s), il a sa vraie note, son pire run et la cible : « under 700, N to cut ».
- Si c'est du radix, l'outil le reconnaît et explique pourquoi il plafonne à 3/5.
- **Il décroche là** : le conseil est le même pour tout le monde (« Turk / cost-based »). L'outil ne dit pas quelle partie de son algo coûte cher (envoi vers B ou retour vers A).
- **Il le recommanderait** si l'outil chiffrait le coût de chaque phase.

**Étudiant 2 : bloqué sur un KO, un segfault ou un algo qu'il ne comprend pas. 7/10 (pas de note en v1)**
- Segfault, boucle, `Error`, sortie infinie : diagnostic en 10 s au plus (le délai par défaut), avec une piste.
- `--eval` lui montre ce que le correcteur va tester, et ça se rejoue maintenant.
- **Il décroche là** : le KO dit l'état final (« 1 number still in B ») mais pas pourquoi. Pourtant `pb 5 / pa 4` est affiché sans être expliqué. Pour aller plus loin, il ne lui reste que la fenêtre.
- Il lit aussi un outil en anglais, alors que le README est en français.

## 6. Top 5 des prochaines actions (impact / effort)

1. **Toi : tester le cas réel** (fenêtre, poste de 42, zsh). Impact fort, effort faible. Je n'ai jamais vu la fenêtre.
2. **Expliquer le KO** : « 5 pb mais 4 pa : il manque un pa », ou la position du premier nombre mal placé. Impact fort, effort faible.
3. **Coût par phase** dans le rapport (vers B / retour vers A) pour l'étudiant 1. Impact fort, effort moyen.
4. **CI GitHub Actions** qui lance `make test` à chaque push. Impact moyen, effort faible.
5. **Un seul message pour un dossier**, quel que soit le mode. Impact faible, effort faible.

## 7. Ce qui marche bien (à garder)

- **Juste** : 0 écart avec un checker indépendant, sur toutes les tailles testées.
- **Robuste** : 10 push_swap cassés, aucun ne bloque ni ne fait planter l'outil.
- **Rapide** : 2 millions de coups en 0,22 s.
- **Propre** : norminette OK, 0 fuite sous valgrind (63 tests + 5 cas en plus).
- **Proche de la correction** : `--eval` reprend ce que le correcteur teste.

## Pas testé (info manquante)

- La fenêtre MiniLibX : pas d'écran ici.
- Un poste de 42, macOS, zsh, clang ; sanitizers (libasan absent).
- Le barème exact de ta fiche de correction : j'ai supposé 700/900/1100/1300/1500 et 5500/7000/8500/10000/11500.
- Ton push_swap donne 577 sur un tirage de 100 nombres et 1084 sur un autre (radix ?). C'est mesuré, mais c'est ton projet, pas l'outil.

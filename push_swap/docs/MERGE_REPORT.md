# Push Swap — registre de fusion

Fusion des archives `TIC-TAC-main (2).zip` (A, parsing/app) et `PS.zip` (B, tris). Les archives originales sont inchangées. Le dépôt fusionné reprend l'arborescence générale A, les sources B pour les tris, les opérations et la Libft, et les interfaces harmonisées. Ce document supplante les indications contradictoires des anciens plans pour l'état du merge, sans réécrire ces plans.

## Décisions validées et appliquées

| N° | Choix | Application |
|---|---|---|
| 1 | A | `t_flag` et `t_mode` distincts ; options et statistiques en `t_mode`. |
| 2 | A | `t_chunk` et `t_move` ajoutés à `ps_struct.h`. |
| 3 | A | Signatures des 11 opérations avec `t_stats *`. |
| 4 | A | Benchmark B, `bench_report(t_stats *, t_mode)`. |
| 5 | A | Six sources du parsing A conservées ; prototypes A. |
| 6 | A | Cycle de vie A : init, parsing, préparation, exécution, nettoyage ; `app_error` centralisé. |
| 7 | B | Dispatcher B adapté en `void dispatcher(t_app *)` ; modes forcés respectés, désordre pré-calculé. |
| 8 | B | Adaptive : seuils stricts 0,20 et 0,50 ; pas de quatrième tri Small. |
| 9 | A | `double compute_disorder(const t_stack *)`, comptage des inversions par double parcours, résultat entre 0 et 1. |
| 10 | A | `rank_normalize` par double parcours des valeurs, sans allocation supplémentaire. |
| 11 | A | Création/libération/normalisation communes dans les tests. |
| 12 | A | Libft B, dont `ft_abs` et `ft_max`. |
| 13 | A | Sous-dossiers simple, medium et complex de B ; anciens squelettes de tri redondants retirés. |
| 14 | A | Makefile : liste explicite de 34 sources, chemins d'inclusion corrigés, tests séparés. |
| 15 | A | Swap : `tail` actualisé si deux éléments. |
| 16 | A | Aucun affichage ni comptage d'une instruction totalement sans effet ; opérations combinées possibles sur une seule pile. |
| 17 | A | Compteurs et total de `t_stats` en `int`. |
| 18 | A | Affichage des compteurs déplacé dans `bench_operations.c`. |
| 19 | A | Medium réparti entre les deux fichiers B ; réutilisation de `rotate_max`. |
| 20 | A | Turk conservé pour Complex ; complexité non certifiée. |
| 21 | B | Taille du chunk = ceil(sqrt(n)), calcul entier. |
| 22 | A | `stack_is_sorted(const t_stack *)` compare les valeurs. |
| 23 | A | `stats.used_mode` renseigné avant sortie anticipée si pile triée. |
| 24 | A | Finalisation de la fusion sans audit approfondi. |

## Détails d'intégration

- `main` appelle `app_init`, `parse_arguments`, `app_prepare`, `app_run`, `app_cleanup`. En cas d'échec du parsing ou de la préparation, `app_error` nettoie et affiche `Error` sur stderr.
- `app_run` appelle le dispatcher puis le benchmark si demandé. Les statistiques sont initialisées par `ft_bzero` dans `app_init` (le `bench_init` de B reste disponible).
- `ps_sort.h` et `ps_ops.h` incluent directement `ps_struct.h` pour éviter leur dépendance circulaire à `push_swap.h`.
- Les trois anciens programmes de test sont dans `tests/`. Adaptation de `main_old.c` aux nouvelles signatures (statistiques NULL pour ses tests de manipulation), et de `main_sort.c` et `test_medium.c` aux fonctions communes. `test_medium.c` n'émet pas les opérations pendant ses tests.
- Ajout de `tests/test_merge.py` : test autonome, sans dépendance Python externe, qui rejoue les instructions et vérifie aussi le désordre, la stratégie et les onze compteurs du benchmark.
- Les fichiers de documentation et squelettes existants non concernés sont conservés, même vides. Les binaires et objets issus de la compilation sont exclus de l'archive finale. Les nouveaux fichiers C n'ont pas d'identité étudiante inventée dans leur en-tête.

## Reproduire les tests

Depuis le dossier `push_swap/` :

```sh
make
python3 tests/test_merge.py
make test-sorts
./tests/test_ops
./tests/test_medium
./tests/test_sorts
make fclean
```

Exemple d'exécution : `./push_swap --adaptive --bench 3 1 4 2`.

### Résultats effectivement observés

- Compilation du programme et des trois exécutables de test avec `-Wall -Wextra -Werror` : réussie.
- 201 cas par mode (153 permutations exhaustives de tailles 1 à 5 et 48 permutations pseudo-aléatoires de tailles 10, 30, 100, 500 ; graine 42). 804/804 ; les instructions rejouées trient A et laissent B vide ; vérification des statistiques incluse.
- 28/28 cas d'arguments : 14 invalides, 12 valides supplémentaires (4 modes), 2 cas sans argument ou mode par défaut.
- Test historique des opérations : 11/11 OK affichés.
- Test historique Medium : 50/50 OK affichés.
- Comparatif historique des tris : 15/15 OK affichés (3 tris sur 5 tailles).
- Les 908 vérifications comptées sont des cas de test, pas 908 entrées distinctes ; certains cas se recouvrent.

## Limites et reste à faire

- Norminette et Valgrind non disponibles dans l'environnement de fusion ; aucune certification de conformité ou d'absence de fuite mémoire. Des en-têtes et du formatage devront notamment être revus.
- Aucune validation du sujet officiel, des fonctions autorisées, des seuils de performance ou de la complexité asymptotique. Les libellés historiques du benchmark (« O(n√n) », « O(n log n) ») ne sont pas une preuve : la conformité de Chunk et Turk reste à examiner. La préparation (normalisation et désordre) est quadratique.
- Pas d'implémentation du checker bonus : les squelettes existants restent en place. README et autres tests vides déjà présents restent à compléter.
- Fusion de sources à partir de deux ZIP, sans historique Git ni commit réalisé. Relire le diff sur une branche dédiée avant intégration au dépôt commun.

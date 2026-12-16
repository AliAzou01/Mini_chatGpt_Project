#  Mini ChatGPT — un générateur de texte en C, construit à partir de zéro

![Langage](https://img.shields.io/badge/langage-C99-blue)
![Build](https://img.shields.io/badge/build-Makefile-informational)
![Dépendances](https://img.shields.io/badge/d%C3%A9pendances-aucune-success)
![Corpus](https://img.shields.io/badge/corpus-~850k%20mots-orange)

> **Comment un modèle de langage apprend-il à « écrire » ?**
> Ce projet y répond en revenant aux fondations : une **chaîne de Markov** entraînée sur
> près de **850 000 mots de littérature française** (Hugo, Stendhal, Molière, Gide, Loti…),
> écrite **entièrement en C, sans aucune bibliothèque externe**. Chaque structure de données
> (table de hachage, matrice creuse, tri, recherche) est codée à la main.

Les grands modèles de langage comme ChatGPT prédisent **le mot suivant** à partir du contexte.
Mini ChatGPT fait la même chose dans sa forme la plus simple : il apprend, sur un corpus,
quels mots se suivent, puis **génère un texte nouveau** en parcourant ces transitions
au hasard. C'est le modèle de langage *bigramme*, l'ancêtre direct des LLM actuels.

---

##  Points forts

| | |
|---|---|
|  **100 % C99, zéro dépendance** | Seulement la bibliothèque standard (`stdio`, `stdlib`, `string`, `dirent`, `math`). |
|  **Table de hachage maison** | Hachage polynomial (base 31), résolution des collisions par chaînage, 50 000 alvéoles. |
|  **Matrice de transition creuse** | Une liste chaînée par état : seules les transitions observées sont stockées, ce qui évite une matrice dense de 10⁵ × 10⁵ (≈ 40 Go en `double`). |
|  **Algorithmes classiques implémentés à la main** | Quicksort, tri par insertion, recherche dichotomique en O(log n). |
|  **Corpus littéraire réel** | ~850 000 mots, **~102 000 mots distincts** appris en une passe. |
|  **Code documenté par contrats** | Chaque fonction publique a des pré/post-conditions (`@requires` / `@ensures`). |
|  **Tests unitaires** | Une suite de tests par module (hachage, Markov, sauvegarde), avec `assert`. |

---

##  Comment ça marche

```mermaid
flowchart LR
    A[ dataset/*.txt] -->|itérateur de mots| B[Normalisation<br/>minuscules, découpage]
    B -->|mot → identifiant unique| C[(Table de hachage)]
    C -->|1 état par mot distinct| D[Chaîne de Markov<br/>espace d'états trié]
    A -->|2e passe : couples de mots consécutifs| E[Matrice creuse<br/>poids des transitions]
    D --> E
    E -->|marche aléatoire| F[ Texte généré<br/>dataset/fichier_genere.txt]
```

1. **Lecture du corpus**, avec `iterer_repertoire` : le dossier `dataset/` est parcouru, et chaque fichier est lu mot à mot par un **itérateur** (`it_mots_t`) qui découpe sur les espaces, passe en minuscules et repère les fins de phrase (`.`, `?`, `!`).
2. **Vocabulaire**, avec `ajouter_hash_table` : chaque nouveau mot reçoit un **identifiant entier unique** et est stocké dans la table de hachage. Les doublons sont ignorés.
3. **Espace d'états**, avec `creer_chaine_markov` : chaque mot distinct devient un état de la chaîne. Le tableau d'états est **trié** pour permettre une recherche dichotomique.
4. **Apprentissage**, avec `augmenterPoidsMarkov` : seconde passe sur le corpus. Pour chaque couple de mots consécutifs, le poids de la transition correspondante est incrémenté dans la **matrice creuse**.
5. **Normalisation**, avec `convertirPoidsToProba` : les poids peuvent être convertis en **probabilités** (chaque ligne somme à 1).
6. **Génération**, avec `getNext` : en partant d'un mot initial, le programme choisit à chaque étape un successeur parmi les voisins observés, jusqu'à 100 mots. Le texte s'affiche à l'écran et est écrit dans `dataset/fichier_genere.txt`.

### Le cœur du modèle : une matrice creuse

```
espace_etats (trié)      matrice_transition->rows[i]   (liste chaînée)
┌──────┐
│  12  │ ───────────▶ [12→39 | 3] ─▶ [12→23 | 1] ─▶ [12→12 | 1]
├──────┤
│  23  │ ───────────▶ [23→39 | 1]
├──────┤
│  39  │ ───────────▶ ∅
└──────┘
```

Après normalisation, `P(12 → 39) = 3/5`, `P(12 → 23) = 1/5` et `P(23 → 39) = 1`.
C'est exactement le scénario vérifié par `tests/test_markov.c`.

---

##  Structure du projet

```
Mini_chatGpt_Project/
├── main.c                 # Programme principal : apprentissage puis génération
├── Makefile               # Compilation et lancement des tests
├── src/
│   ├── hachage.[ch]       # Table de hachage (hachage polynomial, chaînage)
│   ├── markov.[ch]        # Chaîne de Markov, matrice creuse, quicksort, dichotomie
│   ├── repertoire.[ch]    # Parcours du corpus, itérateur de mots, apprentissage
│   └── sauvegarde.[ch]    # Écriture du texte généré sur disque
├── tests/
│   ├── test_hachage.c     # 11 tests : hash, ajout, recherche, suppression…
│   ├── test_markov.c      # 9 tests : tri, dichotomie, poids, probabilités, getNext…
│   └── test_sauvegarde.c  # 3 tests : création, ouverture, écriture de fichier
└── dataset/               # Corpus d'entraînement (textes .txt)
```

### API principale

| Module | Fonctions clés |
|---|---|
| `hachage` | `creer_hash_table`, `hash`, `ajouter_hash_table`, `rechercher_hash_table_id`, `rechercher_mot`, `supprimer_hash_table`, `detruire_hash_table` |
| `markov` | `creer_markov`, `ajouterEtat`, `augmenterPoids`, `convertirPoidsToProba`, `getProbabilite`, `getNext`, `trouverIndexEtat`, `quicksort` |
| `repertoire` | `init_iterateur`, `mot_suivant`, `iterer_repertoire`, `creer_chaine_markov`, `augmenterPoidsMarkov` |
| `sauvegarde` | `cree_fichier`, `ouvre_fichier`, `ecrire_dans_fichier` |

---

##  Le corpus

| Fichier | Œuvre | Mots |
|---|---|---:|
| `lesmiserables.txt` | Victor Hugo, *Les Misérables* | ~512 000 |
| `contes.txt` | *Contes français* (Mérimée et autres) | ~127 000 |
| `stendhal.txt` | Stendhal | ~85 000 |
| `pierre_loti.txt` | Pierre Loti, *Vers Ispahan* | ~71 000 |
| `gide.txt` | André Gide | ~23 500 |
| `lebourgeoisgentilhomme.txt` | Molière, *Le Bourgeois gentilhomme* | ~19 800 |
| `orthographe1990.txt` | Rapport sur les rectifications de l'orthographe (1990) | ~11 600 |
| `surleboutdesdoigts.txt`, `test.txt`, … | Petits textes de test | < 100 |

Pour entraîner le modèle sur d'autres textes, il suffit de déposer des fichiers `.txt` dans `dataset/`.

---

##  Démarrage rapide

### Prérequis

- Linux, macOS ou WSL
- `gcc` (ou `clang`) et `make`

### Compiler et lancer

`main.c` inclut directement les fichiers sources des modules, donc **une seule commande suffit** :

```bash
gcc -O2 -std=gnu99 main.c -o mini_chatgpt -lm
./mini_chatgpt
```

> Avec GCC 14 ou plus récent, ajoutez `-fpermissive` : ces versions transforment en erreurs
> certains avertissements (déclarations implicites, conversions de pointeurs) que les compilateurs
> plus anciens toléraient.

Le programme :
1. lit tous les textes de `dataset/` ;
2. construit le vocabulaire et la chaîne de Markov ;
3. génère un texte de 100 mots, l'affiche et l'enregistre dans `dataset/fichier_genere.txt`.

### Lancer les tests

Chaque fichier de test inclut le module qu'il teste, donc il se compile seul :

```bash
gcc -std=gnu99 -fpermissive tests/test_hachage.c -o t_hachage -lm && ./t_hachage
gcc -std=gnu99 -fpermissive tests/test_markov.c  -o t_markov  -lm && ./t_markov
cd tests && gcc -std=gnu99 -fpermissive test_sauvegarde.c -o t_sauvegarde && ./t_sauvegarde
```

---

##  Exemple de sortie

Extrait d'un texte généré après apprentissage sur tout le corpus :

```text
bonjour dirai ne livres cents deux l'inquieter point s'adressa ne mais à rires petits
mille à pli ce nourrir de profondeurs immenses des redoutable geste cravate, sans demain
biere d'une musicale notation une s'apercoit, l'on bien pouvoir et maussades plus …
```

Les fragments sont tirés du vocabulaire de Hugo, Stendhal ou Loti, et les enchaînements locaux
reprennent des tournures réellement présentes dans le corpus.

>  **Note :** l'apprentissage enregistre actuellement les transitions dans le sens
> *(mot courant → mot précédent)*. Le texte est donc généré **à rebours** :
> « *dirai ne livres cents deux* » se lit « *deux cents livres, ne dirai…* ». Remettre les
> arguments de `augmenterPoids` dans l'ordre suffit à produire le texte à l'endroit
> (voir les pistes d'amélioration).

---

##  Limites connues et pistes d'amélioration

Le projet est une base pédagogique solide. Voici les prochaines étapes naturelles :

- [ ] **Sens des transitions** : dans `augmenterPoidsMarkovAux`, appeler `augmenterPoids(chaine, id(mot_precedent), id(mot_present))` pour générer le texte dans l'ordre de lecture.
- [ ] **Tirage pondéré** : `getNext` choisit aujourd'hui un voisin de manière uniforme. Utiliser les probabilités calculées par `convertirPoidsToProba` rendrait le texte plus naturel.
- [ ] **Contexte plus long** : passer d'un modèle bigramme à un modèle **n-gramme** (2 ou 3 mots de contexte) pour des phrases plus cohérentes.
- [ ] **Robustesse mémoire** : allouer `strlen(...) + 1` octets lors de la concaténation des chemins dans `repertoire.c`, libérer les buffers temporaires et fermer les fichiers ouverts. Le programme s'interrompt actuellement lors de la libération finale de la mémoire, après avoir généré le texte.
- [ ] **En-tête `sauvegarde.h`** : le commentaire ouvert à la première ligne masque la garde d'inclusion et empêche la compilation. Il faut le refermer.
- [ ] **Cibles de test du `Makefile`** : chaque test inclut déjà le `.c` de son module, donc lier en plus le `.o` crée des symboles en double. Il faut compiler le test seul.
- [ ] **Recherche mot ← identifiant** : `rechercher_mot` parcourt toute la table (O(n)). Un tableau inverse `id → mot` la rendrait en O(1).
- [ ] **Corpus d'entrée / sortie séparés** : le texte généré est écrit dans `dataset/`, donc relu comme corpus au lancement suivant. Il vaudrait mieux l'écrire dans un dossier `output/`.
- [ ] **Paramètres en ligne de commande** : dossier du corpus, mot de départ, longueur du texte, graine aléatoire.
- [ ] **Support UTF-8 complet** pour les caractères accentués (une piste est déjà esquissée en commentaire dans `repertoire.c`).

---

## 🎓 Ce que ce projet démontre

- **Programmation système en C** : gestion manuelle de la mémoire, pointeurs, structures chaînées, E/S fichiers bas niveau (`fopen`, `fileno`, `write`) et parcours de répertoires (`dirent`).
- **Structures de données et algorithmique** : table de hachage, matrice creuse, tri, recherche dichotomique, avec attention à la complexité.
- **Fondements du NLP** : tokenisation, construction de vocabulaire, modèle de langage probabiliste, génération par échantillonnage.
- **Génie logiciel** : découpage en modules, documentation par contrats, tests unitaires, `Makefile`.

---

##  Auteur

**Ali Azou** · [@AliAzou01](https://github.com/AliAzou01)
